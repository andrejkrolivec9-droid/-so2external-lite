// language: C++, file: esp.cpp
#include "esp.h"
#include "mem.h"
#include <imgui.h>
#include <cmath>
#include <cstdio>
#include <fstream>

namespace esp {
bool Enabled = true;
bool ShowBoxes = true;
bool ShowHealth = true;
bool ShowDistance = true;

static HANDLE g_proc = nullptr;
static uintptr_t g_base = 0;
static uintptr_t g_playerList = 0;
static uintptr_t g_localPlayer = 0;
static uintptr_t g_viewMatrix = 0;
static std::vector<Enemy> g_enemies;

static uintptr_t Resolve(const char* name) {
    std::ifstream f("patterns.txt");
    if (!f) return 0;
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        char n[64]{}, pat[256]{}; int il=0, doff=0;
        if (sscanf_s(line.c_str(), "%63s %255s %d %d", n, (unsigned)sizeof(n), pat, (unsigned)sizeof(pat), &il, &doff) != 4)
            continue;
        if (strcmp(n, name) != 0) continue;
        uintptr_t hit = mem::PatternScan(g_proc, g_base, 0x4000000, pat);
        if (!hit) return 0;
        return mem::ResolveRip(g_proc, hit, il, doff);
    }
    return 0;
}

bool Init(HANDLE proc, uintptr_t il2cppBase) {
    g_proc = proc;
    g_base = il2cppBase;
    g_playerList = Resolve("player_list");
    g_localPlayer = Resolve("local_player");
    g_viewMatrix = Resolve("view_matrix");
    return g_playerList && g_localPlayer;
}

void Update() {
    g_enemies.clear();
    if (!Enabled || !g_playerList || !g_localPlayer) return;

    uint32_t count = 0;
    if (!mem::Read(g_proc, g_playerList + 0x8, &count, sizeof(count))) return;
    if (count > 64) return;

    for (uint32_t i = 0; i < count; ++i) {
        uintptr_t player = 0;
        if (!mem::Read(g_proc, g_playerList + 0x10 + i * 8, &player, sizeof(player))) continue;
        if (!player || player == g_localPlayer) continue;

        Enemy e{};
        if (!mem::Read(g_proc, player + 0x50, &e.x, sizeof(e.x))) continue;
        if (!mem::Read(g_proc, player + 0x54, &e.y, sizeof(e.y))) continue;
        if (!mem::Read(g_proc, player + 0x58, &e.z, sizeof(e.z))) continue;
        if (!mem::Read(g_proc, player + 0x64, &e.hp, sizeof(e.hp))) continue;
        g_enemies.push_back(e);
    }
}

void Draw() {
    if (!Enabled) return;
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    ImVec2 screen = ImGui::GetIO().DisplaySize;

    for (const auto& e : g_enemies) {
        float sx = screen.x / 2 + e.x * 100.0f;
        float sy = screen.y / 2 - e.y * 100.0f;
        float boxH = (300.0f / (e.dist + 1.0f)) * 2.0f;
        float boxW = boxH * 0.45f;

        if (ShowBoxes) {
            draw->AddRect(ImVec2(sx - boxW, sy - boxH), ImVec2(sx + boxW, sy + boxH),
                          IM_COL32(255, 0, 0, 255), 0, 0, 1.5f);
        }
        if (ShowHealth) {
            float barW = 3.0f;
            float hpFrac = e.hp / 100.0f;
            draw->AddRectFilled(ImVec2(sx - boxW - barW - 2, sy - boxH),
                                ImVec2(sx - boxW - 2, sy + boxH),
                                IM_COL32(0, 0, 0, 180));
            draw->AddRectFilled(ImVec2(sx - boxW - barW - 2, sy + boxH - (2 * boxH * hpFrac)),
                                ImVec2(sx - boxW - 2, sy + boxH),
                                IM_COL32(0, 255, 0, 220));
        }
        if (ShowDistance) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0fm", e.dist);
            draw->AddText(ImVec2(sx - boxW, sy + boxH + 2), IM_COL32(255, 255, 255, 255), buf);
        }
    }
}

const std::vector<Enemy>& Enemies() { return g_enemies; }
}
