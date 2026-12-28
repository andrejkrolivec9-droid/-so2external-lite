// language: C++, file: esp.h
#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>

struct Enemy {
    float x, y, z;
    float hp;
    float dist;
};

namespace esp {
    bool Init(HANDLE proc, uintptr_t il2cppBase);
    void Update();
    void Draw();
    const std::vector<Enemy>& Enemies();
    extern bool Enabled;
    extern bool ShowBoxes;
    extern bool ShowHealth;
    extern bool ShowDistance;
}
