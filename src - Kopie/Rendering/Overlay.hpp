#pragma once
#include <windows.h>
#include <dwmapi.h>
#include "../Core/Logger.hpp"

namespace rendering {

class OverlayWindow final {
public:
    OverlayWindow() = default;
    ~OverlayWindow() noexcept { Destroy(); }

    OverlayWindow(const OverlayWindow&) = delete;
    OverlayWindow& operator=(const OverlayWindow&) = delete;

    [[nodiscard]] bool Create(HINSTANCE instance) noexcept {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_CLASSDC;
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = instance;
        wc.lpszClassName = kClassName;

        if (!RegisterClassExW(&wc)) {
            core::Logger::Error("Failed to register window class");
            return false;
        }
        registered_ = true;

        screenW_ = GetSystemMetrics(SM_CXSCREEN);
        screenH_ = GetSystemMetrics(SM_CYSCREEN);

        hwnd_ = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT,
            kClassName, nullptr, WS_POPUP,
            0, 0, screenW_, screenH_,
            nullptr, nullptr, instance, nullptr
        );

        if (!hwnd_) {
            core::Logger::Error("CreateWindowExW failed");
            return false;
        }

        SetLayeredWindowAttributes(hwnd_, RGB(0, 0, 0), 255, LWA_ALPHA);

        MARGINS m{ -1, -1, -1, -1 };
        DwmExtendFrameIntoClientArea(hwnd_, &m);

        ShowWindow(hwnd_, SW_SHOW);
        UpdateWindow(hwnd_);

        core::Logger::Info("Overlay created");
        return true;
    }

    void Destroy() noexcept {
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        if (registered_) {
            UnregisterClassW(kClassName, GetModuleHandleW(nullptr));
            registered_ = false;
        }
    }

    void SetPassthrough(bool enable) noexcept {
        SetWindowLongPtrW(hwnd_, GWL_EXSTYLE,
            enable ? WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT
                   : WS_EX_TOPMOST | WS_EX_LAYERED);
    }

    void SetVisible(bool visible) noexcept {
        visible_ = visible;
        SetPassthrough(!visible);
    }

    void Toggle() noexcept { SetVisible(!visible_); }

    [[nodiscard]] HWND Handle() const noexcept { return hwnd_; }
    [[nodiscard]] bool Visible() const noexcept { return visible_; }
    [[nodiscard]] int Width() const noexcept { return screenW_; }
    [[nodiscard]] int Height() const noexcept { return screenH_; }

private:
    HWND hwnd_ = nullptr;
    bool registered_ = false;
    bool visible_ = true;
    int screenW_ = 0;
    int screenH_ = 0;

    static constexpr wchar_t kClassName[] = L"AimbotOverlay";
};

} // namespace rendering
