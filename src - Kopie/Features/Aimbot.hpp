#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Game/Entity.hpp"
#include "../Game/Offsets.hpp"
#include "../Memory/ProcessMemory.hpp"
#include <cmath>

namespace features {

enum class AimBone : int { Head = 0, Body = 1, Feet = 2 };

struct AimbotConfig final {
    bool enabled = false;
    bool showFov = false;

    float fovRadius = core::constants::kDefaultFov;
    float smoothing = core::constants::kDefaultSmoothing;
    AimBone aimBone = AimBone::Body;
    int aimKey = 0x02;
};

class Aimbot final {
public:
    void Update(
        const memory::ProcessMemory& mem,
        uintptr_t moduleBase,
        const std::vector<game::EntityData>& entities
    ) noexcept {
        targetPawn_ = 0;
        targetScreen_ = {};

        if (!config_.enabled) return;

        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        const core::Vector2 center(sw * 0.5f, sh * 0.5f);
        viewMatrix_ = mem.Read<core::Matrix4x4>(moduleBase + offsets::dwViewMatrix);

        const uint8_t localTeam = mem.Read<uint8_t>(
            mem.Read<uintptr_t>(moduleBase + offsets::dwLocalPlayerPawn) + offsets::m_iTeamNum
        );

        float bestDist = config_.fovRadius;

        for (const auto& e : entities) {
            if (!e.IsValid()) continue;
            if (e.team == localTeam) continue;

            const float headOff = e.IsCrouching()
                ? core::constants::kHeadOffset * 0.6f
                : core::constants::kHeadOffset;
            const core::Vector3 headWorld = {
                e.origin.x, e.origin.y,
                e.origin.z + headOff
            };
            const core::Vector3 feetWorld = e.origin;

            core::Vector2 headScr, feetScr;
            if (!core::WorldToScreen(headWorld, headScr, viewMatrix_, sw, sh)) continue;
            if (!core::WorldToScreen(feetWorld, feetScr, viewMatrix_, sw, sh)) continue;

            core::Vector2 aimPoint;
            switch (config_.aimBone) {
            case AimBone::Head: {
                core::Vector2 boneScr;
                if (GetBoneHead(mem, e, boneScr))
                    aimPoint = boneScr;
                else
                    aimPoint = { headScr.x, headScr.y + (feetScr.y - headScr.y) * 0.07f };
                break;
            }
            case AimBone::Feet:
                aimPoint = { feetScr.x, feetScr.y - (feetScr.y - headScr.y) * 0.15f };
                break;
            default:
                aimPoint = { (headScr.x + feetScr.x) * 0.5f, (headScr.y + feetScr.y) * 0.5f };
                break;
            }

            const float dist = (aimPoint - center).Length();
            if (dist < bestDist) {
                bestDist = dist;
                targetPawn_ = e.pawn;
                targetScreen_ = aimPoint;
            }
        }
    }

    void Apply(const memory::ProcessMemory& mem, uintptr_t moduleBase) noexcept {
        if (!config_.enabled || targetPawn_ == 0) return;
        if (!(GetAsyncKeyState(config_.aimKey) & 0x8000)) return;

        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        core::Vector2 delta = targetScreen_ - core::Vector2(sw * 0.5f, sh * 0.5f);

        const float dist = delta.Length();
        if (dist < 2.5f) return;

        if (config_.smoothing > 1.0f) {
            delta /= config_.smoothing;
        }

        constexpr float kMaxMove = 120.0f;
        const float d = delta.Length();
        if (d > kMaxMove)
            delta *= kMaxMove / d;

        accumX_ += delta.x;
        accumY_ += delta.y;
        const LONG dx = static_cast<LONG>(accumX_);
        const LONG dy = static_cast<LONG>(accumY_);
        accumX_ -= static_cast<float>(dx);
        accumY_ -= static_cast<float>(dy);

        if (dx == 0 && dy == 0) return;

        INPUT i{};
        i.type = INPUT_MOUSE;
        i.mi.dwFlags = MOUSEEVENTF_MOVE;
        i.mi.dx = dx;
        i.mi.dy = dy;
        SendInput(1, &i, sizeof(i));
    }

    void DrawOverlay() const noexcept {
        if (!config_.showFov) return;
        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        const ImVec2 c(sw * 0.5f, sh * 0.5f);
        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (dl) dl->AddCircle(c, config_.fovRadius, IM_COL32(255, 255, 255, 255), 64, 1.0f);
    }

    AimbotConfig& Config() noexcept { return config_; }

private:
    bool GetBoneHead(const memory::ProcessMemory& mem, const game::EntityData& e,
                     core::Vector2& out) const noexcept {
        if (!e.gameSceneNode) return false;
        const uintptr_t boneArray = mem.Read<uintptr_t>(
            e.gameSceneNode + offsets::m_modelState + offsets::m_boneArrayOffset
        );
        if (!boneArray) return false;
        const core::Vector3 headPos = mem.Read<core::Vector3>(boneArray + 7 * 32);
        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        return core::WorldToScreen(headPos, out, viewMatrix_, sw, sh);
    }

    AimbotConfig config_;
    core::Matrix4x4 viewMatrix_;
    uintptr_t targetPawn_ = 0;
    core::Vector2 targetScreen_;
    float accumX_ = 0.0f;
    float accumY_ = 0.0f;
};

} // namespace features
