#pragma once
#include <windows.h>
#include "../Core/Types.hpp"
#include "../Game/Offsets.hpp"
#include "../Memory/ProcessMemory.hpp"

namespace features {

class Bunnyhop final {
public:
    void Run(const memory::ProcessMemory& mem,
             uintptr_t localPawn) noexcept {
        if (!enabled_) return;

        const bool holding = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
        if (!holding) {
            wasOnGround_ = false;
            return;
        }

        const int32_t flags = mem.Read<int32_t>(localPawn + offsets::m_fFlags);
        const bool onGround = (flags & 1) != 0;

        if (onGround && !wasOnGround_) {
            INPUT ip[2] = {};
            const WORD scan = static_cast<WORD>(MapVirtualKeyW(VK_SPACE, MAPVK_VK_TO_VSC));
            ip[0].type = INPUT_KEYBOARD;
            ip[0].ki.wScan = scan;
            ip[0].ki.dwFlags = KEYEVENTF_SCANCODE;
            ip[1].type = INPUT_KEYBOARD;
            ip[1].ki.wScan = scan;
            ip[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
            SendInput(2, ip, sizeof(INPUT));
        }

        wasOnGround_ = onGround;
    }

    bool& Enabled() noexcept { return enabled_; }

private:
    bool enabled_ = false;
    bool wasOnGround_ = false;
};

} // namespace features
