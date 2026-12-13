#pragma once
#define WIN32_LEAN_AND_MEAN
#define _USE_MATH_DEFINES

#include <iomanip>
#include <injector\injector.hpp>
#include <injector\calling.hpp>
#include <injector\hooking.hpp>
#include <injector\assembly.hpp>
#include <injector\utility.hpp>
#include <Patterns.h>
#include <MemoryMgr.h>
#include <log.h>
#include <filesystem>
#include <string>

using namespace Memory::VP;

extern bool TweaksDevMode; // CommandLine.cpp, enabled in DEBUG build & with -dev command-line param

// 汉化版：官方发布版编译时是关闭这个开关的。开启后会在游戏启动时自动弹出
// 调试控制台（屏幕顶部那条 "Console Output - F2 to Show/Hide"），并多出一个 Debug 面板。
// 为了和官方 1.9.1 发布版行为完全一致，这里保持关闭。
// #define VERBOSE