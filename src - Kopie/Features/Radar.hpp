#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Game/Entity.hpp"
#include "../Memory/ProcessMemory.hpp"
#include <vector>
#include <cmath>

namespace features {

class Radar final {
public:
    void Update(
        const memory::ProcessMemory& mem,
        uintptr_t moduleBase,
        const std::vector<game::EntityData>& entities,
        uint8_t localTeam
    ) noexcept {
        localOrigin_ = game::ReadLocalOrigin(mem, moduleBase);
        entities_ = &entities;
        localTeam_ = localTeam;
    }

    void Draw() const noexcept {
        if (!enabled_ || !entities_) return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));

        const float cx = kMargin + size_ * 0.5f;
        const float cy = sh - kMargin - size_ * 0.5f;
        const float half = size_ * 0.5f;

        dl->AddCircleFilled(ImVec2(cx, cy), half, IM_COL32(0, 0, 0, 160), 64);
        dl->AddCircle(ImVec2(cx, cy), half, IM_COL32(255, 255, 255, 60), 64, 1.0f);
        dl->AddCircle(ImVec2(cx, cy), half * 0.5f, IM_COL32(255, 255, 255, 30), 64, 1.0f);
        dl->AddLine(ImVec2(cx - half, cy), ImVec2(cx + half, cy), IM_COL32(255, 255, 255, 20), 1.0f);
        dl->AddLine(ImVec2(cx, cy - half), ImVec2(cx, cy + half), IM_COL32(255, 255, 255, 20), 1.0f);

        dl->AddCircleFilled(ImVec2(cx, cy), 4.0f, IM_COL32(0, 200, 255, 255));

        const float scale = half / range_;

        for (const auto& e : *entities_) {
            if (!e.IsValid()) continue;

            const float dx = e.origin.x - localOrigin_.x;
            const float dy = e.origin.y - localOrigin_.y;

            float rx = cx + dy * scale;
            float ry = cy - dx * scale;
            const float dist = std::sqrt((rx - cx) * (rx - cx) + (ry - cy) * (ry - cy));

            if (dist > half - 3.0f) continue;

            // Enemies = red, teammates = blue (fixed, not adjustable)
            const ImU32 col = (e.team == localTeam_)
                ? IM_COL32(50, 100, 255, 220)
                : IM_COL32(255, 50, 50, 220);
            dl->AddCircleFilled(ImVec2(rx, ry), 3.5f, col);
        }
    }

    bool& Enabled() noexcept { return enabled_; }

private:
    bool enabled_ = false;
    float size_ = 180.0f;
    float range_ = 3000.0f;
    uint8_t localTeam_ = 0;
    core::Vector3 localOrigin_;
    const std::vector<game::EntityData>* entities_ = nullptr;

    static constexpr float kMargin = 20.0f;
};

} // namespace features
