// language: C++, file: aimbot.h
#pragma once
#include <windows.h>

namespace aimbot {
    void Init(HANDLE proc, uintptr_t il2cppBase);
    void Tick();
    extern bool Enabled;
    extern bool ShowFov;
    extern float Fov;
    extern float Smooth;
    extern float MaxDist;
}
