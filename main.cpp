// language: C++, file: main.cpp
// So2External Lite — ESP + Aimbot, MuMu 12, auto-detect process by memory
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <imgui.h>
#include <cstdio>
#include "mem.h"
#include "overlay.h"
#include "esp.h"
#include "aimbot.h"

#pragma comment(lib, "psapi.lib")

static DWORD FindGameProcess() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe{ sizeof(pe) };
    DWORD bestPid = 0;
    SIZE_T bestMem = 0;

    if (Process32FirstW(snap, &pe)) {
        do {
            if (wcsstr(pe.szExeFile, L"MuMu") == nullptr) continue;
            HANDLE h = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe.th32ProcessID);
            if (!h) continue;
            PROCESS_MEMORY_COUNTERS pmc{};
            if (GetProcessMemoryInfo(h, &pmc, sizeof(pmc))) {
                if (pmc.WorkingSetSize > bestMem) {
                    bestMem = pmc.WorkingSetSize;
                    bestPid = pe.th32ProcessID;
                }
            }
            CloseHandle(h);
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return bestPid;
}

int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    DWORD pid = FindGameProcess();
    if (!pid) {
        MessageBoxW(nullptr, L"MuMu game process not found. Start MuMu 12 + So2 first.", L"So2External", MB_ICONERROR);
        return 1;
    }

    HANDLE proc = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, pid);
    if (!proc) {
        MessageBoxW(nullptr, L"OpenProcess failed. Run as administrator.", L"So2External", MB_ICONERROR);
        return 1;
    }

    uintptr_t base = mem::GetModuleBase(pid, L"libil2cpp.so");
    if (!base) base = mem::GetModuleBase(pid, L"libunity.so");
    if (!base) base = mem::GetModuleBase(pid, L"libmain.so");
    if (!base) {
        MessageBoxW(nullptr, L"libil2cpp.so not found in MuMu process. Try Attach in x64dbg to see module names.", L"So2External", MB_ICONERROR);
        return 1;
    }

    HWND target = FindWindowW(nullptr, L"MuMu Player");
    if (!target) target = FindWindowW(nullptr, nullptr);
    if (!target) {
        MessageBoxW(nullptr, L"MuMu window not found.", L"So2External", MB_ICONERROR);
        return 1;
    }

    if (!overlay::Init(target)) {
        MessageBoxW(nullptr, L"Overlay init failed.", L"So2External", MB_ICONERROR);
        return 1;
    }

    esp::Init(proc, base);
    aimbot::Init(proc, base);

    bool running = true;
    while (running) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        overlay::BeginFrame();

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("So2External")) {
                ImGui::MenuItem("ESP", nullptr, &esp::Enabled);
                ImGui::MenuItem("Aimbot", nullptr, &aimbot::Enabled);
                ImGui::Separator();
                if (ImGui::MenuItem("Exit")) running = false;
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        if (esp::Enabled) {
            esp::Update();
            esp::Draw();
            if (ImGui::Begin("ESP Settings")) {
                ImGui::Checkbox("Boxes", &esp::ShowBoxes);
                ImGui::Checkbox("Health", &esp::ShowHealth);
                ImGui::Checkbox("Distance", &esp::ShowDistance);
            }
            ImGui::End();
        }

        if (aimbot::Enabled) {
            aimbot::Tick();
            if (ImGui::Begin("Aimbot Settings")) {
                ImGui::Checkbox("Show FOV", &aimbot::ShowFov);
                ImGui::SliderFloat("FOV", &aimbot::Fov, 20.0f, 400.0f);
                ImGui::SliderFloat("Smooth", &aimbot::Smooth, 0.05f, 1.0f);
                ImGui::SliderFloat("MaxDist", &aimbot::MaxDist, 10.0f, 500.0f);
            }
            ImGui::End();
        }

        overlay::EndFrame();
        Sleep(1);
    }

    overlay::Shutdown();
    CloseHandle(proc);
    return 0;
}
