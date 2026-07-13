#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Game/Entity.hpp"
#include "../Game/Offsets.hpp"
#include "../Memory/ProcessMemory.hpp"
#include <array>
#include <vector>
#include <utility>

namespace features {

struct BoneJointData {
    core::Vector3 pos;
    uint8_t pad[20];
};

struct BoneScreenData {
    core::Vector2 screen;
    bool visible = false;
};

inline constexpr int kBoneCount = 23;

inline constexpr int kBonePelvis  = 1;
inline constexpr int kBoneSpine1  = 2;
inline constexpr int kBoneSpine2  = 4;
inline constexpr int kBoneChest   = 12;
inline constexpr int kBoneNeck    = 6;
inline constexpr int kBoneHead    = 7;
inline constexpr int kBoneShL     = 9;
inline constexpr int kBoneElbL    = 10;
inline constexpr int kBoneHandL   = 11;
inline constexpr int kBoneShR     = 13;
inline constexpr int kBoneElbR    = 14;
inline constexpr int kBoneHandR   = 15;
inline constexpr int kBoneHiL     = 17;
inline constexpr int kBoneKnL     = 18;
inline constexpr int kBoneFtL     = 19;
inline constexpr int kBoneHiR     = 20;
inline constexpr int kBoneKnR     = 21;
inline constexpr int kBoneFtR     = 22;

inline constexpr std::pair<int, int> kSkeletonLinks[] = {
    { kBonePelvis, kBoneSpine1 },
    { kBoneSpine1, kBoneSpine2 },
    { kBoneSpine2, kBoneChest },
    { kBoneChest,  kBoneNeck },
    { kBoneNeck,   kBoneHead },
    { kBoneNeck,   kBoneShL },
    { kBoneShL,    kBoneElbL },
    { kBoneElbL,   kBoneHandL },
    { kBoneNeck,   kBoneShR },
    { kBoneShR,    kBoneElbR },
    { kBoneElbR,   kBoneHandR },
    { kBonePelvis, kBoneHiL },
    { kBoneHiL,    kBoneKnL },
    { kBoneKnL,    kBoneFtL },
    { kBonePelvis, kBoneHiR },
    { kBoneHiR,    kBoneKnR },
    { kBoneKnR,    kBoneFtR },
};

inline constexpr int kSkeletonLinkCount =
    sizeof(kSkeletonLinks) / sizeof(kSkeletonLinks[0]);

class Bones final {
public:
    struct EntityBones {
        std::array<BoneScreenData, kBoneCount> bones{};
        core::Vector3 headWorldPos{};
        bool hasData = false;
    };

    void Update(
        const memory::ProcessMemory& mem,
        uintptr_t moduleBase,
        const std::vector<game::EntityData>& entities,
        const core::Matrix4x4& viewMatrix,
        float screenW, float screenH,
        uint8_t localTeam = 0
    ) noexcept {
        localTeam_ = localTeam;
        entityBones_.clear();
        entityBones_.reserve(entities.size());

        for (const auto& e : entities) {
            EntityBones eb;

            if (e.gameSceneNode) {
                const uintptr_t boneArray = mem.Read<uintptr_t>(
                    e.gameSceneNode + offsets::m_modelState + offsets::m_boneArrayOffset
                );

                if (boneArray) {
                    for (int b = 0; b < kBoneCount; ++b) {
                        const uintptr_t addr = boneArray + b * sizeof(BoneJointData);
                        const BoneJointData jd = mem.Read<BoneJointData>(addr);
                        if (b == kBoneHead)
                            eb.headWorldPos = jd.pos;
                        eb.bones[b].visible = core::WorldToScreen(
                            jd.pos, eb.bones[b].screen, viewMatrix, screenW, screenH
                        );
                    }
                    eb.hasData = true;
                }
            }

            entityBones_.push_back(eb);
        }
    }

    void Draw(const std::vector<game::EntityData>& entities,
              float skeletonColor[4]) const noexcept {
        if (!enabled_)
            return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        const ImU32 col = IM_COL32(
            static_cast<uint8_t>(skeletonColor[0] * 255.0f),
            static_cast<uint8_t>(skeletonColor[1] * 255.0f),
            static_cast<uint8_t>(skeletonColor[2] * 255.0f),
            static_cast<uint8_t>(skeletonColor[3] * 255.0f)
        );

        for (size_t i = 0; i < entityBones_.size() && i < entities.size(); ++i) {
            if (!entityBones_[i].hasData) continue;
            if (!showTeammates_ && entities[i].team == localTeam_) continue;
            const auto& eb = entityBones_[i];

            // Skeleton lines
            for (int l = 0; l < kSkeletonLinkCount; ++l) {
                const auto& link = kSkeletonLinks[l];
                const auto& b1 = eb.bones[link.first];
                const auto& b2 = eb.bones[link.second];
                if (b1.visible && b2.visible) {
                    dl->AddLine(
                        ImVec2(b1.screen.x, b1.screen.y),
                        ImVec2(b2.screen.x, b2.screen.y),
                        col, 1.5f
                    );
                }
            }

            // Head circle
            if (eb.bones[kBoneHead].visible) {
                const auto& head = eb.bones[kBoneHead];
                const auto& neck = eb.bones[kBoneNeck];
                float radius = 1.0f;
                if (neck.visible) {
                    const float dx = head.screen.x - neck.screen.x;
                    const float dy = head.screen.y - neck.screen.y;
                    radius = std::sqrt(dx * dx + dy * dy) * 0.8f;
                }
                dl->AddCircle(
                    ImVec2(head.screen.x, head.screen.y),
                    radius, col, 32, 1.5f
                );
            }
        }
    }

    [[nodiscard]] const std::vector<EntityBones>& GetEntityBones() const noexcept {
        return entityBones_;
    }

    bool& Enabled() noexcept { return enabled_; }
    [[nodiscard]] bool IsEnabled() const noexcept { return enabled_; }
    bool& ShowTeammates() noexcept { return showTeammates_; }
    [[nodiscard]] bool IsShowTeammates() const noexcept { return showTeammates_; }

private:
    bool enabled_ = false;
    bool showTeammates_ = false;
    uint8_t localTeam_ = 0;
    std::vector<EntityBones> entityBones_;
};

} // namespace features
