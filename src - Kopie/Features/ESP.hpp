#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Game/Entity.hpp"
#include "../Memory/ProcessMemory.hpp"
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>

namespace features {

struct ESPConfig final {
    bool showBox = false;
    bool showDist = false;
    bool showSnapline = false;
    bool showHealthBar = false;

    bool showName = false;
    bool showTeammates = false;
    float boxColor[4] = { 1.0f, 0.2f, 0.2f, 1.0f };
};

class ESP final {
public:
    void Update(
        const memory::ProcessMemory& mem,
        uintptr_t moduleBase,
        const std::vector<game::EntityData>& entities
    ) noexcept {
        viewMatrix_ = mem.Read<core::Matrix4x4>(moduleBase + offsets::dwViewMatrix);
        screenW_ = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        screenH_ = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        localOrigin_ = game::ReadLocalOrigin(mem, moduleBase);
        localTeam_ = mem.Read<uint8_t>(
            mem.Read<uintptr_t>(moduleBase + offsets::dwLocalPlayerPawn) + offsets::m_iTeamNum
        );
        entities_ = &entities;
    }

    void Draw() const noexcept {
        if (entities_ == nullptr) return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        const ImU32 boxCol = IM_COL32(
            static_cast<uint8_t>(config_.boxColor[0] * 255.0f),
            static_cast<uint8_t>(config_.boxColor[1] * 255.0f),
            static_cast<uint8_t>(config_.boxColor[2] * 255.0f),
            static_cast<uint8_t>(config_.boxColor[3] * 255.0f)
        );

        for (const auto& e : *entities_) {
            if (!e.IsValid() || !e.IsAlive()) continue;
            if (!config_.showTeammates && e.team == localTeam_) continue;

            const core::Vector3 headPos = {
                e.origin.x, e.origin.y, e.origin.z + core::constants::kHeadOffset
            };

            core::Vector2 headScr, feetScr;
            if (!core::WorldToScreen(headPos, headScr, viewMatrix_, screenW_, screenH_))
                continue;
            if (!core::WorldToScreen(e.origin, feetScr, viewMatrix_, screenW_, screenH_))
                continue;

            const float height = std::abs(headScr.y - feetScr.y);
            const float width = height * core::constants::kEspBoxRatio;
            const float midX = headScr.x;
            const ImVec2 tl(midX - width * 0.5f, headScr.y);
            const ImVec2 br(midX + width * 0.5f, feetScr.y);

            if (config_.showBox) {
                dl->AddRectFilled(tl, br, IM_COL32(0, 0, 0, 60));
                dl->AddRect(tl, br, boxCol, 0.0f, 0, 1.5f);
            }

            if (config_.showSnapline) {
                dl->AddLine(
                    ImVec2(screenW_ * 0.5f, screenH_),
                    ImVec2(midX, feetScr.y),
                    boxCol, 1.0f
                );
            }

            if (config_.showHealthBar && tl.x > 5.0f) {
                const float barX = tl.x - 5.0f;
                const float barH = height;
                const float fillH = (barH * e.health) / 100.0f;

                dl->AddRectFilled(
                    ImVec2(barX - 2, tl.y),
                    ImVec2(barX + 2, tl.y + barH),
                    IM_COL32(0, 0, 0, 180)
                );

                const uint8_t r = static_cast<uint8_t>(255 - (e.health * 2.55f));
                const uint8_t g = static_cast<uint8_t>(e.health * 2.55f);
                dl->AddRectFilled(
                    ImVec2(barX - 1, tl.y + barH - fillH),
                    ImVec2(barX + 1, tl.y + barH),
                    IM_COL32(r, g, 0, 255)
                );
            }

            if (config_.showName && e.name[0]) {
                const float textX = midX;
                const float textY = headScr.y - 16.0f;
                const ImVec2 textPos(
                    textX - ImGui::CalcTextSize(e.name).x * 0.5f,
                    textY
                );
                dl->AddText(
                    ImVec2(textPos.x + 1, textPos.y + 1),
                    IM_COL32(0, 0, 0, 200), e.name
                );
                dl->AddText(textPos, IM_COL32(255, 255, 255, 220), e.name);
            }

            if (config_.showDist) {
                const float distUnits = (e.origin - localOrigin_).Length();
                const float distMeters = distUnits * core::constants::kUnitsToMeters;
                char buf[32];
                snprintf(buf, sizeof(buf), "%.0fm", distMeters);

                const float textX = midX;
                const float textY = feetScr.y + 4.0f;
                const ImVec2 textPos(
                    textX - ImGui::CalcTextSize(buf).x * 0.5f,
                    textY
                );

                dl->AddText(
                    ImVec2(textPos.x + 1, textPos.y + 1),
                    IM_COL32(0, 0, 0, 200), buf
                );
                dl->AddText(textPos, IM_COL32(255, 255, 255, 220), buf);
            }
        }
    }

    ESPConfig& Config() noexcept { return config_; }
    [[nodiscard]] const ESPConfig& Config() const noexcept { return config_; }

private:
    ESPConfig config_;
    core::Matrix4x4 viewMatrix_;
    core::Vector3 localOrigin_;
    uint8_t localTeam_ = 0;
    float screenW_ = 0.0f;
    float screenH_ = 0.0f;
    const std::vector<game::EntityData>* entities_ = nullptr;
};


} // namespace features
