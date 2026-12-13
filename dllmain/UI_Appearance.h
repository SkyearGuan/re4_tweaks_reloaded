#pragma once
// 菜单外观相关的三件渲染辅助：文字不透明度、文字阴影、面板毛玻璃。
//
// 全部放在头文件里（inline），是因为 .vcxproj + .vcxproj.filters 里那两个
// ClCompile 列表一旦手改出错，报错位置会离真正原因很远，收益不值这个风险。
// 这些函数只被 EndSceneHook.cpp / cfgMenu.cpp / D3D9hook.cpp 调用。

#include <d3d9.h>
#include <vector>
#include <cstring>
#include <cmath>
#include "imgui.h"

namespace ui_appear
{

// ── 基础顶点：屏幕空间 + 漫反射色 + 一组 UV ──
struct TLVertex
{
	float x, y, z, rhw;
	DWORD color;
	float u, v;
};
const DWORD TLVertexFVF = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1;

// ── 设备状态快照 ──
// 只关心三样：渲染目标、视口、其余全部渲染状态。
// ImGui 自己在 RenderDrawData 里会再存一份并还原，我们这份是为了保证
// 「我们动完手之后，游戏/ImGui 看到的状态和动手前一致」。
class StateGuard
{
public:
	explicit StateGuard(IDirect3DDevice9* dev) : m_dev(dev)
	{
		m_dev->GetRenderTarget(0, &m_rt);
		m_dev->GetViewport(&m_vp);
		if (SUCCEEDED(m_dev->CreateStateBlock(D3DSBT_ALL, &m_sb)))
			m_sb->Capture();
	}
	~StateGuard()
	{
		if (m_sb)
		{
			m_sb->Apply();
			m_sb->Release();
		}
		if (m_rt)
		{
			m_dev->SetRenderTarget(0, m_rt);
			m_rt->Release();
		}
		m_dev->SetViewport(&m_vp);
	}

	StateGuard(const StateGuard&) = delete;
	StateGuard& operator=(const StateGuard&) = delete;

private:
	IDirect3DDevice9* m_dev;
	IDirect3DStateBlock9* m_sb = nullptr;
	IDirect3DSurface9* m_rt = nullptr;
	D3DVIEWPORT9 m_vp{};
};

// ════════════════════════════════════════════════════════════════════
//  毛玻璃
// ════════════════════════════════════════════════════════════════════
// 做法：把整帧画面缩小抓一张，然后在这张小图上做多趟「5 抽样相加」的模糊
// （横竖交替），最后放大回去。加法混合 + TFACTOR=0.2 就是一次权重恰好为 1
// 的盒式模糊，不需要写 shader，也不依赖 D3DX。
//
// 缩到 1/8 会有两个毛病：放大 8 倍之后糊得住的地方少，还是能看出背景的低
// 分辨率块；而想糊得更重只能加抽样，抽样一多加法混合的 8 位取整误差就明显
// 变暗。所以缩到 1/4（1080p 下 480x270，放大 4 倍），再跑八趟（横竖各四趟）
// 5 抽样：等效模糊半径约 8 个缩略图 texel ≈ 32px。八趟的填充量仍是百万像素
// 级别，集显上照样是零头。
//
// 另一个坑：源 RT 带 MSAA 时，D3D9 的 StretchRect 只认 D3DTEXF_NONE，也就是
// 直接点采样抽一个像素代表 4x4 的块——画面一动就是一片闪烁的锯齿。所以碰到
// MSAA 先把整帧解析到一张全分辨率临时贴图（点采样，像素一一对应），再线性
// 缩到缩略图；多花一次全屏拷贝，换来安静的背景。
struct BlurState
{
	IDirect3DTexture9* texA = nullptr;   // 抓帧目标 & 最终结果
	IDirect3DTexture9* texB = nullptr;   // 中间结果
	IDirect3DTexture9* texFull = nullptr;// MSAA 解析用的全分辨率临时贴图
	int fullW = 0;
	int fullH = 0;
	D3DFORMAT fmt = D3DFMT_UNKNOWN;
	int texW = 0;
	int texH = 0;
	bool valid = false;                  // 本帧纹理里是否有可用内容
	bool failed = false;                 // 真失败过就别再每帧重试了
};

inline BlurState& Blur() { static BlurState s; return s; }

inline void Blur_Release()
{
	if (Blur().texA) { Blur().texA->Release(); Blur().texA = nullptr; }
	if (Blur().texB) { Blur().texB->Release(); Blur().texB = nullptr; }
	if (Blur().texFull) { Blur().texFull->Release(); Blur().texFull = nullptr; }
	Blur().fullW = 0;
	Blur().fullH = 0;
	Blur().texW = 0;
	Blur().texH = 0;
	Blur().valid = false;
}

// 设备丢失 / Reset 必须在 Reset 之前调用，否则 D3DPOOL_DEFAULT 的资源会泄漏并阻止 Reset
inline void Blur_OnDeviceLost()
{
	Blur_Release();
	Blur().failed = false;   // Reset 之后值得再试一次
}

inline void DrawBlurQuad(IDirect3DDevice9* dev, float w, float h, float du, float dv)
{
	// TRIANGLELIST 的顶点是按顺序三个一组取用的，所以「两个三角形」必须给 6 个顶点。
	// 只写 4 个的话第二组会退化成 (v3,v0,v1)，右下那半个四边形永远画不到，
	// 屏幕上就是「从左上到右下斜着切一刀、另一半是黑的」——正是之前那个毛病。
	TLVertex v[6];
	const float z = 0.0f, rhw = 1.0f;
	const DWORD white = 0xFFFFFFFF;
	const float u0 = du, u1 = du + 1.0f, vv0 = dv, vv1 = dv + 1.0f;

	auto put = [&](int i, float x, float y, float u, float vv)
	{
		v[i].x = x; v[i].y = y; v[i].z = z; v[i].rhw = rhw;
		v[i].color = white; v[i].u = u; v[i].v = vv;
	};

	put(0, -0.5f, -0.5f, u0, vv0);              // 左上
	put(1, w - 0.5f, -0.5f, u1, vv0);           // 右上
	put(2, w - 0.5f, h - 0.5f, u1, vv1);        // 右下
	put(3, -0.5f, -0.5f, u0, vv0);              // 左上
	put(4, w - 0.5f, h - 0.5f, u1, vv1);        // 右下
	put(5, -0.5f, h - 0.5f, u0, vv1);           // 左下

	dev->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 2, v, sizeof(TLVertex));
}

// 一趟分离式模糊：src 采样 5 次，加法混到 dst 里
inline void BlurPass(IDirect3DDevice9* dev, IDirect3DTexture9* src, IDirect3DTexture9* dst, int w, int h, float du, float dv)
{
	IDirect3DSurface9* dstSurf = nullptr;
	if (FAILED(dst->GetSurfaceLevel(0, &dstSurf)))
		return;

	dev->SetRenderTarget(0, dstSurf);
	D3DVIEWPORT9 vp = { 0, 0, (DWORD)w, (DWORD)h, 0.0f, 1.0f };
	dev->SetViewport(&vp);
	dev->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f, 0);

	dev->SetVertexShader(nullptr);
	dev->SetPixelShader(nullptr);
	dev->SetFVF(TLVertexFVF);
	dev->SetTexture(0, src);

	dev->SetRenderState(D3DRS_ZENABLE, FALSE);
	dev->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	dev->SetRenderState(D3DRS_LIGHTING, FALSE);
	dev->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
	dev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	dev->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);   // 加法：5 个 20% 叠成 100%
	// 0x33 = 51/255 ≈ 0.2，正好是 5 抽样的权重
	dev->SetRenderState(D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB(0x33, 0x33, 0x33, 0x33));

	dev->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	dev->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	dev->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	dev->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

	// 颜色 = 纹理 * 系数；alpha 直接给 1，后面合成时不看它
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
	dev->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	dev->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TFACTOR);
	dev->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	dev->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	const int taps = 2;   // -2..2 共 5 抽样
	for (int i = -taps; i <= taps; ++i)
		DrawBlurQuad(dev, (float)w, (float)h, du * (float)i, dv * (float)i);

	dstSurf->Release();
}

// 每帧调用一次：抓帧 + 模糊。bEnable 为假时直接返回（不动任何资源）。
inline void Blur_Update(IDirect3DDevice9* dev, bool bEnable)
{
	Blur().valid = false;
	if (!dev || !bEnable || Blur().failed)
		return;

	IDirect3DSurface9* rt = nullptr;
	if (FAILED(dev->GetRenderTarget(0, &rt)) || !rt)
		return;

	D3DSURFACE_DESC desc{};
	rt->GetDesc(&desc);

	// 1/4：1080p 下 480x270，放大 4 倍。比 1/8 细一大截，放大之后看不出块
	int w = (int)desc.Width / 4;
	int h = (int)desc.Height / 4;
	if (w < 16) w = 16;
	if (h < 16) h = 16;

	if (!Blur().texA || Blur().texW != w || Blur().texH != h || Blur().fmt != desc.Format)
	{
		Blur_Release();
		Blur().fmt = desc.Format;
		Blur().texW = w;
		Blur().texH = h;

		HRESULT hrA = dev->CreateTexture(w, h, 1, D3DUSAGE_RENDERTARGET, desc.Format, D3DPOOL_DEFAULT, &Blur().texA, nullptr);
		HRESULT hrB = dev->CreateTexture(w, h, 1, D3DUSAGE_RENDERTARGET, desc.Format, D3DPOOL_DEFAULT, &Blur().texB, nullptr);
		if (FAILED(hrA) || FAILED(hrB))
		{
			Blur_Release();
			Blur().failed = true;
			rt->Release();
			return;
		}
	}

	IDirect3DSurface9* surfA = nullptr;
	if (FAILED(Blur().texA->GetSurfaceLevel(0, &surfA)))
	{
		rt->Release();
		return;
	}

	// 缩小抓帧。分两条路：
	//  · 非 MSAA：直接线性缩，采样时自带一点平均，最省事；
	//  · MSAA：StretchRect 只接受 D3DTEXF_NONE，直接从多重采样面点采样缩到 1/4
	//    等于每 4x4 块只取一个样本，画面一动就是闪烁的锯齿。所以先点采样解析到
	//    一张全分辨率临时贴图（像素一一对应，没有锯齿），再线性缩到缩略图。
	D3DTEXTUREFILTERTYPE filter = (desc.MultiSampleType == D3DMULTISAMPLE_NONE) ? D3DTEXF_LINEAR : D3DTEXF_NONE;
	HRESULT hr = E_FAIL;

	if (filter == D3DTEXF_LINEAR)
	{
		hr = dev->StretchRect(rt, nullptr, surfA, nullptr, D3DTEXF_LINEAR);
	}
	else
	{
		if (!Blur().texFull || Blur().fullW != (int)desc.Width || Blur().fullH != (int)desc.Height)
		{
			if (Blur().texFull) { Blur().texFull->Release(); Blur().texFull = nullptr; }
			if (SUCCEEDED(dev->CreateTexture(desc.Width, desc.Height, 1, D3DUSAGE_RENDERTARGET, desc.Format, D3DPOOL_DEFAULT, &Blur().texFull, nullptr)))
			{
				Blur().fullW = (int)desc.Width;
				Blur().fullH = (int)desc.Height;
			}
		}

		IDirect3DSurface9* surfFull = nullptr;
		if (Blur().texFull && SUCCEEDED(Blur().texFull->GetSurfaceLevel(0, &surfFull)))
		{
			if (SUCCEEDED(dev->StretchRect(rt, nullptr, surfFull, nullptr, D3DTEXF_NONE)))
				hr = dev->StretchRect(surfFull, nullptr, surfA, nullptr, D3DTEXF_LINEAR);
			surfFull->Release();
		}
		// 全分辨率贴图建不出来时退回点采样，至少还有模糊，只是会抖
		if (FAILED(hr))
			hr = dev->StretchRect(rt, nullptr, surfA, nullptr, D3DTEXF_NONE);
	}
	surfA->Release();
	rt->Release();

	if (FAILED(hr))
	{
		Blur().failed = true;
		return;
	}

	{
		StateGuard guard(dev);
		// 十二趟：横→竖 各六遍，每趟 5 抽样、权重 0.2，累加正好是 1，
		// 亮度基本不丢。等效半径比原来（四遍）大了约 1.7 倍，约 14 个缩略图 texel
		// ≈ 55px（1080p）：背景不透明度压到最低时，剩下的那点画面也不会再有
		// 能看清的锯齿和跳动。
		for (int nPass = 0; nPass < 6; ++nPass)
		{
			BlurPass(dev, Blur().texA, Blur().texB, w, h, 1.0f / (float)w, 0.0f);
			BlurPass(dev, Blur().texB, Blur().texA, w, h, 0.0f, 1.0f / (float)h);
		}
		dev->SetTexture(0, nullptr);
	}

	Blur().valid = true;
}

inline ImTextureID Blur_Texture()
{
	return Blur().valid ? (ImTextureID)Blur().texA : nullptr;
}

// ════════════════════════════════════════════════════════════════════
//  文字 / 方块的区分
// ════════════════════════════════════════════════════════════════════
// ImGui 里「纯色图形」（方框、分隔线、凹槽、圆形滑块……）和「文字」用的是
// 同一张纹理（字体图集）和同一个绘制命令，光看 TextureId 根本分不开。
// 唯一靠得住的区别在 UV：纯色图形的四个顶点全部指向图集里那个 1x1 的
// 白像素（TexUvWhitePixel），而字的每个顶点 UV 都落在图集的不同位置。
// 所以按「三角形」判断：三个顶点只要有一个落在白像素上，就是方块，跳过。
inline bool UV_IsWhitePixel(const ImVec2& uv, const ImVec2& uvWhite)
{
	return fabsf(uv.x - uvWhite.x) < 1e-6f && fabsf(uv.y - uvWhite.y) < 1e-6f;
}

// ════════════════════════════════════════════════════════════════════
//  文字透明度
// ════════════════════════════════════════════════════════════════════
// 不去改每个 Text/AddText 的调用点，而是等 ImGui::Render() 之后直接按
// 顶点改 alpha：只动「字」那一批三角形，方框、分隔线、包角一律不动。
inline void Text_ApplyAlpha(ImDrawData* dd, float mul)
{
	if (!dd || mul >= 0.999f)
		return;

	const ImTextureID fontTex = ImGui::GetIO().Fonts->TexID;
	const ImVec2 uvWhite = ImGui::GetIO().Fonts->TexUvWhitePixel;
	static std::vector<unsigned char> marks;

	for (int n = 0; n < dd->CmdListsCount; ++n)
	{
		ImDrawList* list = dd->CmdLists[n];
		const int vtxCount = list->VtxBuffer.Size;
		marks.assign((size_t)vtxCount, 0);

		for (int c = 0; c < list->CmdBuffer.Size; ++c)
		{
			const ImDrawCmd& cmd = list->CmdBuffer[c];
			if (cmd.TextureId != fontTex || cmd.UserCallback != nullptr || cmd.ElemCount < 3)
				continue;

			const ImDrawIdx* idx = list->IdxBuffer.Data + cmd.IdxOffset;
			for (unsigned int i = 0; i + 2 < cmd.ElemCount; i += 3)
			{
				unsigned int vi[3];
				bool bSolid = false;
				for (int k = 0; k < 3; ++k)
				{
					vi[k] = cmd.VtxOffset + idx[i + k];
					if (vi[k] >= (unsigned int)vtxCount || UV_IsWhitePixel(list->VtxBuffer[vi[k]].uv, uvWhite))
						bSolid = true;
				}
				if (bSolid)
					continue;

				for (int k = 0; k < 3; ++k)
				{
					if (marks[vi[k]])
						continue;
					marks[vi[k]] = 1;

					ImDrawVert& v = list->VtxBuffer[vi[k]];
					const unsigned int a = (v.col >> IM_COL32_A_SHIFT) & 0xFF;
					unsigned int na = (unsigned int)(a * mul + 0.5f);
					if (na > 255) na = 255;
					v.col = (v.col & ~IM_COL32_A_MASK) | (na << IM_COL32_A_SHIFT);
				}
			}
		}
	}
}

// ════════════════════════════════════════════════════════════════════
//  文字阴影
// ════════════════════════════════════════════════════════════════════
// 把「字」那一批三角形复制一份、整体挪 (offset, offset)、染成黑色，
// 然后在原来那条绘制命令前面插一条新命令把它画出去。
// 不能干脆在 RenderDrawData 之前整体画一层——那样阴影会被面板底色盖住；
// 也不能整条命令复制——命令里混着方框，方框也会跟着长出阴影。
//
// 「不参与阴影」的矩形：左侧栏的标题、语言标签和十二个标签页文字本身已经
// 描两遍做伪粗，再叠三层阴影会在深色底上糊成一片深斑（之前左侧那团阴影就是
// 这么来的）。cfgMenu 每帧把左侧栏的位置填进来，命中这里面的命令直接跳过。
inline ImVec4& Shadow_ExcludeRect()
{
	static ImVec4 r(-1.0f, -1.0f, -1.0f, -1.0f);
	return r;
}

// 阴影允许落笔的范围。文字贴着面板右/下边缘时，往右下偏移的阴影会溢出到面板
// 之外，看着就像「面板边缘多了一圈阴影」，开了描边更明显。cfgMenu 每帧把面板
// 矩形填进来，这里把阴影命令的裁剪框夹进这个范围。
inline ImVec4& Shadow_ClipRect()
{
	static ImVec4 r(-1.0f, -1.0f, -1.0f, -1.0f);
	return r;
}

// 面板圆角半径（cfgMenu 每帧填）。阴影的裁剪框只能是个方框，方框的四角和
// 圆角面板的四角对不上，圆角拉大时角上就会露出被方框「切」出来的黑印。
// 所以除了裁剪框，还要按圆角做一次逐点判断，落在圆角外面的三角形直接扔掉。
inline float& Shadow_RoundRadius()
{
	static float f = 0.0f;
	return f;
}

inline bool Shadow_PointOutsideRounded(float px, float py, const ImVec4& r, float fRound)
{
	if (px < r.x || py < r.y || px > r.z || py > r.w)
		return true;
	if (fRound <= 0.5f)
		return false;

	// 圆角矩形的等价判定：先夹到「去掉四个角的内接矩形」，再看离它多远
	float cx = px, cy = py;
	if (cx < r.x + fRound) cx = r.x + fRound;
	if (cx > r.z - fRound) cx = r.z - fRound;
	if (cy < r.y + fRound) cy = r.y + fRound;
	if (cy > r.w - fRound) cy = r.w - fRound;

	const float dx = px - cx;
	const float dy = py - cy;
	return (dx * dx + dy * dy) > fRound * fRound;
}

// 四个角的小方块区域。圆角面板的四角在视觉上是最「薄」的地方：底色本来就
// 缺一块，只有一圈细描边兜着，任何贴边的黑影子落在那里都特别扎眼，
// 描边越细（0.5/1.5/2.5 这些 0.5 倍数）越明显。所以干脆让四角完全不落阴影，
// 中间部分照旧。fRound 就是面板圆角半径，角区大小跟圆角一致。
inline bool Shadow_InCornerZone(float px, float py, const ImVec4& r, float fRound)
{
	if (fRound <= 0.5f)
		return false;

	const bool bLeft = px < r.x + fRound;
	const bool bRight = px > r.z - fRound;
	const bool bTop = py < r.y + fRound;
	const bool bBottom = py > r.w - fRound;
	return (bLeft || bRight) && (bTop || bBottom);
}

inline void Text_InsertShadow(ImDrawData* dd, float offset, float strength)
{
	if (!dd || dd->CmdListsCount <= 0)
		return;

	const ImTextureID fontTex = ImGui::GetIO().Fonts->TexID;
	const ImVec2 uvWhite = ImGui::GetIO().Fonts->TexUvWhitePixel;
	const ImVec4 exclude = Shadow_ExcludeRect();
	static std::vector<ImDrawVert> tri;   // 三个一组

	for (int n = 0; n < dd->CmdListsCount; ++n)
	{
		ImDrawList* list = dd->CmdLists[n];

		// 倒着遍历：插入命令只会影响它后面的下标
		for (int c = list->CmdBuffer.Size - 1; c >= 0; --c)
		{
			const ImDrawCmd cmd = list->CmdBuffer[c];
			if (cmd.TextureId != fontTex || cmd.UserCallback != nullptr || cmd.ElemCount < 3)
				continue;

			// 整条命令都落在左侧栏里 → 不给它阴影
			if (exclude.z > exclude.x &&
				cmd.ClipRect.x >= exclude.x && cmd.ClipRect.z <= exclude.z &&
				cmd.ClipRect.y >= exclude.y && cmd.ClipRect.w <= exclude.w)
				continue;

			const int vtxCount = list->VtxBuffer.Size;
			const ImDrawIdx* idx = list->IdxBuffer.Data + cmd.IdxOffset;
			tri.clear();
			tri.reserve(cmd.ElemCount);

			for (unsigned int i = 0; i + 2 < cmd.ElemCount; i += 3)
			{
				const unsigned int ia = cmd.VtxOffset + idx[i + 0];
				const unsigned int ib = cmd.VtxOffset + idx[i + 1];
				const unsigned int ic = cmd.VtxOffset + idx[i + 2];
				if (ia >= (unsigned int)vtxCount || ib >= (unsigned int)vtxCount || ic >= (unsigned int)vtxCount)
					continue;

				const ImDrawVert& va = list->VtxBuffer[ia];
				const ImDrawVert& vb = list->VtxBuffer[ib];
				const ImDrawVert& vc = list->VtxBuffer[ic];
				if (UV_IsWhitePixel(va.uv, uvWhite) || UV_IsWhitePixel(vb.uv, uvWhite) || UV_IsWhitePixel(vc.uv, uvWhite))
					continue;   // 方块 / 线条，不给阴影

				tri.push_back(va);
				tri.push_back(vb);
				tri.push_back(vc);
			}

			if (tri.empty())
				continue;

			// 三层叠出来的投影：外两层更远、更淡，看上去就是晕开的，
			// 而不是硬邦邦地贴在字边上。三层共用一个绘制命令。
			static const float aLayerDist[3] = { 1.00f, 1.85f, 2.70f };
			static const float aLayerAlpha[3] = { 1.00f, 0.62f, 0.34f };
			int nLayers = 3;

			// 16 位索引下 65535 是硬上限。装不下就少叠一层，再装不下就整批放弃，
			// 宁可没阴影也不能画花。
			while (nLayers > 1 && (size_t)vtxCount + tri.size() * (size_t)nLayers >= 65535)
				nLayers--;
			if ((size_t)vtxCount + tri.size() * (size_t)nLayers >= 65535)
				continue;

			const size_t totalVerts = tri.size() * (size_t)nLayers;

			ImDrawCmd shadowCmd;
			shadowCmd.ClipRect = cmd.ClipRect;

			// 夹进「面板内」：不这么做，贴着右边/下边的文字阴影会画到面板外面去
			const ImVec4 clip = Shadow_ClipRect();
			if (clip.z > clip.x && clip.w > clip.y)
			{
				if (shadowCmd.ClipRect.x < clip.x) shadowCmd.ClipRect.x = clip.x;
				if (shadowCmd.ClipRect.y < clip.y) shadowCmd.ClipRect.y = clip.y;
				if (shadowCmd.ClipRect.z > clip.z) shadowCmd.ClipRect.z = clip.z;
				if (shadowCmd.ClipRect.w > clip.w) shadowCmd.ClipRect.w = clip.w;
			}
			if (shadowCmd.ClipRect.z <= shadowCmd.ClipRect.x || shadowCmd.ClipRect.w <= shadowCmd.ClipRect.y)
				continue;

			shadowCmd.TextureId = cmd.TextureId;
			shadowCmd.UserCallback = nullptr;
			shadowCmd.UserCallbackData = nullptr;
			shadowCmd.VtxOffset = (unsigned int)vtxCount;
			shadowCmd.IdxOffset = (unsigned int)list->IdxBuffer.Size;

			// 先攒到临时缓冲：圆角判断会扔掉一批三角形，实际顶点数要按真实结果算，
			// 不能拿「理论最大值」去写 ElemCount。
			static std::vector<ImDrawVert> out;
			out.clear();
			out.reserve(totalVerts);

			const float fRound = Shadow_RoundRadius();
			for (int nLayer = 0; nLayer < nLayers; ++nLayer)
			{
				const float fDist = offset * aLayerDist[nLayer];
				const float fAlpha = strength * aLayerAlpha[nLayer];

				for (size_t i = 0; i + 2 < tri.size(); i += 3)
				{
					// 圆角外面直接不要：矩形裁剪框的四角会把圆角外的阴影切出黑印
					if (Shadow_PointOutsideRounded(tri[i + 0].pos.x + fDist, tri[i + 0].pos.y + fDist, clip, fRound) ||
						Shadow_PointOutsideRounded(tri[i + 1].pos.x + fDist, tri[i + 1].pos.y + fDist, clip, fRound) ||
						Shadow_PointOutsideRounded(tri[i + 2].pos.x + fDist, tri[i + 2].pos.y + fDist, clip, fRound))
						continue;

					// 四角整块不落阴影：细描边兜不住的黑影就是从这里钻出来的
					if (Shadow_InCornerZone(tri[i + 0].pos.x + fDist, tri[i + 0].pos.y + fDist, clip, fRound) ||
						Shadow_InCornerZone(tri[i + 1].pos.x + fDist, tri[i + 1].pos.y + fDist, clip, fRound) ||
						Shadow_InCornerZone(tri[i + 2].pos.x + fDist, tri[i + 2].pos.y + fDist, clip, fRound))
						continue;

					for (int k = 0; k < 3; ++k)
					{
						const ImDrawVert& src = tri[i + k];
						ImDrawVert s = src;
						s.pos.x += fDist;
						s.pos.y += fDist;

						const unsigned int a = (src.col >> IM_COL32_A_SHIFT) & 0xFF;
						unsigned int na = (unsigned int)(a * fAlpha + 0.5f);
						if (na > 255) na = 255;
						s.col = IM_COL32(0, 0, 0, (int)na);

						out.push_back(s);
					}
				}
			}

			if (out.empty())
				continue;

			const size_t realVerts = out.size();
			shadowCmd.ElemCount = (unsigned int)realVerts;

			list->VtxBuffer.reserve(vtxCount + (int)realVerts);
			list->IdxBuffer.reserve(list->IdxBuffer.Size + (int)realVerts);
			list->VtxBuffer.resize(vtxCount + (int)realVerts);
			memcpy(&list->VtxBuffer[vtxCount], out.data(), realVerts * sizeof(ImDrawVert));

			for (size_t i = 0; i < realVerts; ++i)
				list->IdxBuffer.push_back((ImDrawIdx)i);

			list->CmdBuffer.insert(list->CmdBuffer.Data + c, shadowCmd);

			// 后端按 TotalVtxCount/TotalIdxCount 分配动态缓冲，追加了就得同步，
			// 否则写越界
			dd->TotalVtxCount += (int)realVerts;
			dd->TotalIdxCount += (int)realVerts;
		}
	}
}

// ════════════════════════════════════════════════════════════════════
//  主题配色
// ════════════════════════════════════════════════════════════════════
// 只给几个手调过的预设，不做取色器：一个主色，按固定规则推出整套
// 按钮/悬停/按下/滑条/勾选/标签页的颜色，保证任何预设都不会出现
// 「字看不清」或者「悬停态和选中态分不出来」。
// 0 号是原版，直接还原成 EndSceneHook 里写死的那一套，一个像素都不变。
struct MenuThemePreset
{
	const char* name;   // 色块上的提示文字（专有名词，不进翻译表）
	ImVec4 base;        // 主色
};

inline const MenuThemePreset* MenuThemes(int* pCount)
{
	static const MenuThemePreset presets[] = {
		{ "Crimson", ImVec4(0.51f, 0.00f, 0.14f, 1.0f) },  // 原版深玫瑰
		{ "Azure",   ImVec4(0.16f, 0.38f, 0.72f, 1.0f) },
		{ "Teal",    ImVec4(0.08f, 0.52f, 0.48f, 1.0f) },
		{ "Emerald", ImVec4(0.14f, 0.52f, 0.28f, 1.0f) },
		{ "Violet",  ImVec4(0.44f, 0.26f, 0.72f, 1.0f) },
		{ "Amber",   ImVec4(0.74f, 0.42f, 0.10f, 1.0f) },
		{ "Slate",   ImVec4(0.46f, 0.50f, 0.56f, 1.0f) },
	};
	if (pCount) *pCount = (int)(sizeof(presets) / sizeof(presets[0]));
	return presets;
}

// 第 8 个「色块」是用户自己调的颜色，不占预设数组的位置
constexpr int kMenuThemeCustom = 7;

inline ImVec4& MenuTheme_CustomColor()
{
	static ImVec4 c(0.51f, 0.00f, 0.14f, 1.0f);
	return c;
}

// 某个主题的主色：0..6 取预设，7 取自定义颜色
inline ImVec4 MenuTheme_Base(int nTheme)
{
	int nPresets = 0;
	const MenuThemePreset* presets = MenuThemes(&nPresets);
	if (nTheme >= 0 && nTheme < nPresets)
		return presets[nTheme].base;
	return MenuTheme_CustomColor();
}

inline ImVec4 MenuTheme_Lighten(ImVec4 c, float t)
{
	return ImVec4(c.x + (1.0f - c.x) * t, c.y + (1.0f - c.y) * t, c.z + (1.0f - c.z) * t, c.w);
}

inline ImVec4 MenuTheme_Darken(ImVec4 c, float t)
{
	return ImVec4(c.x * (1.0f - t), c.y * (1.0f - t), c.z * (1.0f - t), c.w);
}

// 会被主题改写的颜色；0 号主题靠第一帧的快照原样还原
inline const ImGuiCol* MenuTheme_Cols(int* pCount)
{
	static const ImGuiCol cols[] = {
		ImGuiCol_Button, ImGuiCol_ButtonHovered, ImGuiCol_ButtonActive,
		ImGuiCol_Header, ImGuiCol_HeaderHovered, ImGuiCol_HeaderActive,
		ImGuiCol_Tab, ImGuiCol_TabHovered, ImGuiCol_TabActive,
		ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive,
		ImGuiCol_CheckMark, ImGuiCol_SliderGrab, ImGuiCol_SliderGrabActive,
		ImGuiCol_ScrollbarGrab, ImGuiCol_ScrollbarGrabHovered, ImGuiCol_ScrollbarGrabActive,
		ImGuiCol_TitleBg, ImGuiCol_TitleBgActive, ImGuiCol_TextSelectedBg,
	};
	if (pCount) *pCount = (int)(sizeof(cols) / sizeof(cols[0]));
	return cols;
}

// 每帧调一次就行，20 次写颜色，开销可以忽略；好处是别的窗口改了样式也不怕。
inline void MenuTheme_Apply(int nTheme)
{
	int nCount = 0;
	const ImGuiCol* cols = MenuTheme_Cols(&nCount);
	static ImVec4 saved[32];
	static bool bSaved = false;

	ImVec4* colors = ImGui::GetStyle().Colors;
	if (!bSaved)
	{
		for (int i = 0; i < nCount; ++i) saved[i] = cols[i] < ImGuiCol_COUNT ? colors[cols[i]] : ImVec4(0, 0, 0, 0);
		bSaved = true;
	}

	int nPresets = 0;
	MenuThemes(&nPresets);
	if (nTheme <= 0 || (nTheme >= nPresets && nTheme != kMenuThemeCustom))
	{
		for (int i = 0; i < nCount; ++i) colors[cols[i]] = saved[i];
		return;
	}

	const ImVec4 b = MenuTheme_Base(nTheme);
	auto set = [&](ImGuiCol idx, ImVec4 c) { colors[idx] = c; };

	set(ImGuiCol_Button, b);
	set(ImGuiCol_ButtonHovered, MenuTheme_Lighten(b, 0.20f));
	set(ImGuiCol_ButtonActive, MenuTheme_Darken(b, 0.22f));
	set(ImGuiCol_Header, MenuTheme_Darken(b, 0.10f));
	set(ImGuiCol_HeaderHovered, MenuTheme_Lighten(b, 0.12f));
	set(ImGuiCol_HeaderActive, b);
	set(ImGuiCol_Tab, MenuTheme_Darken(b, 0.10f));
	set(ImGuiCol_TabHovered, MenuTheme_Lighten(b, 0.10f));
	set(ImGuiCol_TabActive, b);
	set(ImGuiCol_FrameBgHovered, MenuTheme_Darken(b, 0.20f));
	set(ImGuiCol_FrameBgActive, MenuTheme_Darken(b, 0.30f));
	set(ImGuiCol_CheckMark, MenuTheme_Lighten(b, 0.55f));
	set(ImGuiCol_SliderGrab, b);
	set(ImGuiCol_SliderGrabActive, MenuTheme_Lighten(b, 0.30f));
	set(ImGuiCol_ScrollbarGrab, b);
	set(ImGuiCol_ScrollbarGrabHovered, MenuTheme_Lighten(b, 0.30f));
	set(ImGuiCol_ScrollbarGrabActive, MenuTheme_Lighten(b, 0.12f));
	set(ImGuiCol_TitleBg, MenuTheme_Darken(b, 0.15f));
	set(ImGuiCol_TitleBgActive, b);
	ImVec4 sel = b;
	sel.w = 0.43f;
	set(ImGuiCol_TextSelectedBg, sel);
}

// 描边用色：跟主题同色，略微压暗一点免得比按钮还亮
inline ImVec4 MenuTheme_Accent(int nTheme)
{
	if (nTheme <= 0)
	{
		int nCount = 0;
		const ImGuiCol* cols = MenuTheme_Cols(&nCount);
		ImVec4 c = (cols && nCount > 0) ? ImGui::GetStyle().Colors[cols[0]] : ImVec4(0.51f, 0.0f, 0.14f, 1.0f);
		c.w = 1.0f;
		return c;
	}
	ImVec4 c = MenuTheme_Darken(MenuTheme_Base(nTheme), 0.05f);
	c.w = 1.0f;
	return c;
}

// 左侧栏图标色：比强调色亮一截，小图标才看得清
inline ImVec4 MenuTheme_Icon(int nTheme)
{
	ImVec4 c = MenuTheme_Accent(nTheme);
	if (nTheme <= 0)
		return ImColor(230, 15, 95);   // 原版的亮玫瑰
	return MenuTheme_Lighten(c, 0.55f);
}

// 分割横线色：原版是一条很暗的深玫瑰，跟强调色同调
inline ImVec4 MenuTheme_Line(int nTheme)
{
	ImVec4 c = MenuTheme_Accent(nTheme);
	if (nTheme <= 0)
		return ImColor(150, 10, 40);
	return c;
}

} // namespace ui_appear