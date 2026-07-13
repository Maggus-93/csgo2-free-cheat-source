#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <cstring>
#include "../Core/Types.hpp"
#include "../Core/Constants.hpp"
#include "../Memory/ProcessMemory.hpp"
#include "Offsets.hpp"

namespace game {

struct EntityData final {
    uintptr_t pawn = 0;
    uintptr_t controller = 0;
    core::Vector3 origin;
    int32_t team = 0;
    int32_t health = 0;
    int32_t flags = 0;
    uintptr_t gameSceneNode = 0;
    char name[32]{};

    [[nodiscard]] bool IsValid() const noexcept { return pawn != 0; }
    [[nodiscard]] bool IsAlive() const noexcept { return health > 0 && health <= 100; }
    [[nodiscard]] bool IsCrouching() const noexcept { return (flags & 2) != 0; }
    [[nodiscard]] const char* GetName() const noexcept { return name; }
};

inline core::Vector3 ReadLocalOrigin(
    const memory::ProcessMemory& mem,
    uintptr_t moduleBase
) noexcept {
    const uintptr_t pawn = mem.Read<uintptr_t>(moduleBase + offsets::dwLocalPlayerPawn);
    if (!pawn) return {};
    return mem.Read<core::Vector3>(pawn + offsets::m_vOldOrigin);
}

inline void ReadName(const memory::ProcessMemory& mem,
                     uintptr_t controller, char* out, size_t maxLen) noexcept {
    if (!controller || !out || maxLen == 0) return;
    char buf[32]{};
    (void)mem.Read(controller + offsets::m_iszPlayerName, buf);
    buf[31] = '\0';
    for (size_t i = 0; i < maxLen - 1 && buf[i]; ++i)
        out[i] = buf[i];
    out[maxLen - 1] = '\0';
}

inline std::vector<EntityData> ScanEntities(
    const memory::ProcessMemory& mem,
    uintptr_t moduleBase
) noexcept {
    std::vector<EntityData> entities;
    entities.reserve(static_cast<size_t>(core::constants::kMaxEntities));

    const uintptr_t entityList = mem.Read<uintptr_t>(moduleBase + offsets::dwEntityList);
    const uintptr_t localPawn = mem.Read<uintptr_t>(moduleBase + offsets::dwLocalPlayerPawn);

    if (!entityList || !localPawn)
        return entities;

    for (int i = 1; i < core::constants::kMaxEntities; ++i) {
        const uintptr_t listEntry = mem.Read<uintptr_t>(
            entityList + (8 * ((i & 0x7FFF) >> 9)) + 16
        );
        if (!listEntry) continue;

        const uintptr_t controller = mem.Read<uintptr_t>(
            listEntry + 112 * (i & 0x1FF)
        );
        if (controller < 0x1000000 || (controller >> 48) != 0) continue;

        const uint32_t pawnHandle = mem.Read<uint32_t>(
            controller + offsets::m_hPlayerPawn
        );
        if (!pawnHandle) continue;

        const uintptr_t listEntry2 = mem.Read<uintptr_t>(
            entityList + (8 * ((pawnHandle & 0x7FFF) >> 9)) + 16
        );
        if (!listEntry2) continue;

        const uintptr_t pawn = mem.Read<uintptr_t>(
            listEntry2 + 112 * (pawnHandle & 0x1FF)
        );
        if (!pawn || pawn == localPawn) continue;

        const int32_t health = mem.Read<int32_t>(pawn + offsets::m_iHealth);
        if (health <= 0 || health > 100) continue;

        const uint8_t team = mem.Read<uint8_t>(pawn + offsets::m_iTeamNum);
        const int32_t flags = mem.Read<int32_t>(pawn + offsets::m_fFlags);

        const core::Vector3 origin = mem.Read<core::Vector3>(
            pawn + offsets::m_vOldOrigin
        );

        const uintptr_t gameSceneNode = mem.Read<uintptr_t>(
            pawn + offsets::m_pGameSceneNode
        );

        EntityData ed;
        ed.pawn = pawn;
        ed.controller = controller;
        ed.origin = origin;
        ed.team = team;
        ed.health = health;
        ed.flags = flags;
        ed.gameSceneNode = gameSceneNode;
        ReadName(mem, controller, ed.name, sizeof(ed.name));
        entities.push_back(ed);
    }

    return entities;
}

} // namespace game
