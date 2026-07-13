#pragma once
#include <cstdint>
#include <string>
#include <windows.h>

namespace core {

inline constexpr const char* kProfileNames[] = { "Default" };
inline constexpr int kProfileCount = 1;

struct AppConfig final {
    uint32_t magic = 0x434F4E46;
    uint32_t version = 10;

    // Aimbot
    bool aimbotEnabled = false;
    bool showFov = false;

    int aimBone = 1;
    int aimKey = 0x02;
    float fovRadius = 80.0f;
    float smoothing = 1.0f;

    // ESP
    bool showBox = false;
    bool showDist = false;
    bool showSnapline = false;
    bool showHealthBar = false;

    bool showName = false;
    bool showTeammates = false;
    float boxColor[4] = { 1.0f, 0.2f, 0.2f, 1.0f };

    // Skeleton
    bool showSkeleton = false;
    bool showSkeletonTeammates = false;
    float skeletonColor[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

    // Radar
    bool showRadar = false;

    // Crosshair
    bool showCrosshair = false;
    int crosshairStyle = 0;
    float crosshairSize = 10.0f;
    float crosshairGap = 4.0f;
    float crosshairThickness = 2.0f;
    float crosshairColor[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

    // Misc
    bool showWatermark = false;
};

inline std::string GetConfigPath(int profile) noexcept {
    char buf[MAX_PATH];
    GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string path(buf);
    auto dot = path.rfind('.');
    if (dot != std::string::npos)
        path = path.substr(0, dot);
    path += '_';
    path += kProfileNames[profile];
    path += ".cfg";
    return path;
}

inline bool SaveConfig(const std::string& path, const AppConfig& cfg) noexcept {
    HANDLE f = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    WriteFile(f, &cfg, sizeof(cfg), &written, nullptr);
    CloseHandle(f);
    return written == sizeof(cfg);
}

inline bool LoadConfig(const std::string& path, AppConfig& cfg) noexcept {
    HANDLE f = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    AppConfig tmp = {};
    DWORD read = 0;
    bool ok = ReadFile(f, &tmp, sizeof(tmp), &read, nullptr) &&
              read >= sizeof(uint32_t) * 2 &&
              tmp.magic == 0x434F4E46 &&
              tmp.version >= 8;
    CloseHandle(f);
    if (ok) cfg = tmp;
    return ok;
}

} // namespace core
