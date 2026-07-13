#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Memory/ProcessMemory.hpp"
#include "../Game/Offsets.hpp"
#include <cmath>

namespace features {

class BombESP final {
public:
    void Update(const memory::ProcessMemory& mem,
                uintptr_t moduleBase) noexcept {
        visible_ = false;
        const uintptr_t entityList = mem.Read<uintptr_t>(moduleBase + offsets::dwEntityList);
        if (!entityList) return;

        for (int i = 1; i < core::constants::kMaxEntities; ++i) {
            const uintptr_t listEntry = mem.Read<uintptr_t>(
                entityList + (8 * ((i & 0x7FFF) >> 9)) + 16
            );
            if (!listEntry) continue;

            const uintptr_t ent = mem.Read<uintptr_t>(
                listEntry + 112 * (i & 0x1FF)
            );
            if (ent < 0x1000000 || (ent >> 48) != 0) continue;

            const auto c4Blow = mem.Read<float>(ent + offsets::m_flC4Blow);
            if (c4Blow <= 0.0f) continue;

            bombPawn_ = ent;
            visible_ = true;

            // Read world position via game scene node
            const uintptr_t sceneNode = mem.Read<uintptr_t>(ent + offsets::m_pGameSceneNode);
            if (sceneNode) {
                worldPos_ = mem.Read<core::Vector3>(sceneNode + offsets::m_vecAbsOrigin);
            }
            break;
        }
    }

    void Draw(const core::Matrix4x4& viewMatrix, float sw, float sh) noexcept {
        if (!enabled_ || !visible_) return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        core::Vector2 scr;
        if (!core::WorldToScreen(worldPos_, scr, viewMatrix, sw, sh)) return;

        dl->AddCircleFilled(ImVec2(scr.x, scr.y), 14.0f, IM_COL32(255, 40, 40, 220), 32);
        dl->AddCircle(ImVec2(scr.x, scr.y), 14.0f, IM_COL32(255, 255, 255, 180), 32, 1.5f);

        // Timer text
        const float time = mem_->Read<float>(bombPawn_ + offsets::m_flC4Blow);
        char buf[32];
        snprintf(buf, sizeof(buf), "%.1fs", time);
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        dl->AddText(ImVec2(scr.x - ts.x * 0.5f, scr.y - 14.0f - ts.y - 2.0f),
                    IM_COL32(255, 255, 255, 220), buf);
    }

    void SetMem(const memory::ProcessMemory& mem) noexcept { mem_ = &mem; }
    bool& Enabled() noexcept { return enabled_; }
    [[nodiscard]] bool IsEnabled() const noexcept { return enabled_; }

private:
    bool enabled_ = false;
    uintptr_t bombPawn_ = 0;
    core::Vector3 worldPos_;
    bool visible_ = false;
    const memory::ProcessMemory* mem_ = nullptr;
};

} // namespace features
