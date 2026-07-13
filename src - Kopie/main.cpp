#include <windows.h>
#include <d3d11.h>
#include <dwmapi.h>
#include <vector>
#include <thread>
#include <chrono>

#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#include "Core/Logger.hpp"
#include "Core/Config.hpp"
#include "Game/Entity.hpp"
#include "Game/Offsets.hpp"
#include "Features/Aimbot.hpp"
#include "Features/ESP.hpp"

#include "Features/Radar.hpp"
#include "Features/Bones.hpp"
#include "Features/Crosshair.hpp"
#include "GUI/Style.hpp"
#include "GUI/Menu.hpp"
#include "Rendering/Overlay.hpp"
#include "Rendering/Renderer.hpp"


extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {

rendering::D3D11Renderer* g_renderer = nullptr;

LRESULT WINAPI WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam))
        return true;

    switch (msg) {
    case WM_SIZE:
        if (g_renderer && wParam != SIZE_MINIMIZED)
            g_renderer->Resize(static_cast<uint32_t>(LOWORD(lParam)),
                                static_cast<uint32_t>(HIWORD(lParam)));
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xFFF0) == SC_KEYMENU)
            return 0;
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void DrawWatermark(ImDrawList* dl) noexcept {
    const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
    const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));

    const float fps = ImGui::GetIO().Framerate;
    char buf[128];
    snprintf(buf, sizeof(buf), "DOMA SERVICE FREE CHEAT | FPS: %.0f | dsc.gg/domaservice", fps);

    const ImVec2 textSize = ImGui::CalcTextSize(buf);
    const float pad = 8.0f;
    const float x = sw - textSize.x - pad * 2.0f;
    const float y = 10.0f;

    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + textSize.x + pad * 2.0f, y + textSize.y + pad * 2.0f),
                      IM_COL32(0, 0, 0, 160), 4.0f);
    dl->AddText(ImVec2(x + pad, y + pad), IM_COL32(255, 255, 255, 220), buf);
}

} // anonymous namespace

int main() {
    memory::ProcessMemory mem;
    rendering::OverlayWindow overlay;
    rendering::D3D11Renderer renderer;
    features::Aimbot aimbot;
    features::ESP esp;

    features::Radar radar;
    features::Bones bones;
    features::Crosshair crosshair;

    gui::Menu menu;
    core::AppConfig appCfg;
    bool showWatermark = false;

    if (!mem.Attach("cs2.exe")) {
        core::Logger::Error("Failed to attach to cs2.exe");
        return 1;
    }

    const uintptr_t moduleBase = mem.GetModuleBase("client.dll");
    if (!moduleBase) {
        core::Logger::Error("Failed to locate client.dll");
        return 1;
    }
    core::Logger::Info("client.dll at 0x" + std::to_string(moduleBase));

    if (!overlay.Create(GetModuleHandleW(nullptr)))
        return 1;

    g_renderer = &renderer;

    if (!renderer.Initialize(overlay.Handle()))
        return 1;

    SetWindowLongPtrW(overlay.Handle(), GWLP_WNDPROC,
                      reinterpret_cast<LONG_PTR>(WndProc));

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    SetupTes6tesStyle();

    if (!ImGui_ImplWin32_Init(overlay.Handle())) {
        core::Logger::Error("ImGui_ImplWin32_Init failed");
        return 1;
    }
    if (!ImGui_ImplDX11_Init(renderer.GetDevice(), renderer.GetContext())) {
        core::Logger::Error("ImGui_ImplDX11_Init failed");
        return 1;
    }

    // Load config (1 profile)
    if (core::LoadConfig(core::GetConfigPath(0), appCfg)) {
        core::Logger::Info("Config loaded");
    }
    gui::Menu::ApplyConfig(aimbot, esp, radar, bones, crosshair,
                           showWatermark, appCfg, menu.SkeletonColor());

    core::Logger::Info("Press INSERT to toggle menu");

    bool done = false;
    bool prevInsert = false;
    while (!done) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done) break;

        const bool insertDown = GetAsyncKeyState(VK_INSERT) & 0x8000;
        if (insertDown && !prevInsert)
            overlay.Toggle();
        prevInsert = insertDown;

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        const auto entities = game::ScanEntities(mem, moduleBase);
        const uintptr_t localPawn = mem.Read<uintptr_t>(moduleBase + offsets::dwLocalPlayerPawn);

        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        const auto viewMatrix = mem.Read<core::Matrix4x4>(moduleBase + offsets::dwViewMatrix);

        // Aimbot
        aimbot.Update(mem, moduleBase, entities);
        aimbot.DrawOverlay();
        aimbot.Apply(mem, moduleBase);

        // ESP
        esp.Update(mem, moduleBase, entities);
        esp.Draw();

        // Other ESP features
        const uint8_t localTeam = mem.Read<uint8_t>(localPawn + offsets::m_iTeamNum);

        bones.Update(mem, moduleBase, entities, viewMatrix, sw, sh, localTeam);
        bones.Draw(entities, menu.SkeletonColor());

        // Radar
        radar.Update(mem, moduleBase, entities, localTeam);
        radar.Draw();

        // Crosshair
        crosshair.Draw();

        // Watermark
        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (dl) {
            if (showWatermark)
                DrawWatermark(dl);
        }

        if (overlay.Visible())
            menu.Render(aimbot, esp, radar, bones, crosshair,
                       showWatermark, appCfg, done);

        ImGui::Render();
        renderer.BeginFrame();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        renderer.EndFrame();
    }

    // Save config on exit
    gui::Menu::SyncConfig(aimbot, esp, radar, bones, crosshair,
                          showWatermark, appCfg, menu.SkeletonColor());
    core::SaveConfig(core::GetConfigPath(0), appCfg);

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    renderer.Cleanup();
    overlay.Destroy();
    mem.Disconnect();

    return 0;
}
