// language: C++, file: aimbot.cpp
#include "aimbot.h"
#include "esp.h"
#include "mem.h"
#include <imgui.h>
#include <cmath>

namespace aimbot {
bool Enabled = false;
bool ShowFov = true;
float Fov = 120.0f;
float Smooth = 0.35f;
float MaxDist = 200.0f;

static HANDLE g_proc = nullptr;
static uintptr_t g_base = 0;

void Init(HANDLE proc, uintptr_t il2cppBase) {
    g_proc = proc;
    g_base = il2cppBase;
}

void Tick() {
    if (!Enabled) return;
    if (GetAsyncKeyState(VK_RBUTTON) & 0x8000) {
        const auto& enemies = esp::Enemies();
        ImVec2 screen = ImGui::GetIO().DisplaySize;
        ImVec2 center(screen.x / 2, screen.y / 2);

        const Enemy* best = nullptr;
        float bestD = Fov * Fov;

        for (const auto& e : enemies) {
            if (e.dist > MaxDist) continue;
            float sx = screen.x / 2 + e.x * 100.0f;
            float sy = screen.y / 2 - e.y * 100.0f;
            float dx = sx - center.x;
            float dy = sy - center.y;
            float d = dx*dx + dy*dy;
            if (d < bestD) { bestD = d; best = &e; }
        }

        if (best) {
            float tx = screen.x / 2 + best->x * 100.0f;
            float ty = screen.y / 2 - best->y * 100.0f;
            float dx = (tx - center.x) * Smooth;
            float dy = (ty - center.y) * Smooth;
            INPUT in{};
            in.type = INPUT_MOUSE;
            in.mi.dx = (LONG)dx;
            in.mi.dy = (LONG)dy;
            in.mi.dwFlags = MOUSEEVENTF_MOVE;
            SendInput(1, &in, sizeof(in));
        }
    }
}
}
