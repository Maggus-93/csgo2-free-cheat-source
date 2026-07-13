#pragma once
#include <windows.h>
#include "imgui.h"
#include "../Core/Types.hpp"

namespace features {

struct CrosshairConfig final {
    bool enabled = true;
    int style = 0;
    float size = 10.0f;
    float gap = 4.0f;
    float thickness = 2.0f;
    float color[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
};

class Crosshair final {
public:
    void Draw() noexcept {
        if (!config_.enabled) return;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        const float sw = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
        const float sh = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));
        const float cx = sw * 0.5f;
        const float cy = sh * 0.5f;

        const ImU32 col = IM_COL32(
            static_cast<uint8_t>(config_.color[0] * 255.0f),
            static_cast<uint8_t>(config_.color[1] * 255.0f),
            static_cast<uint8_t>(config_.color[2] * 255.0f),
            static_cast<uint8_t>(config_.color[3] * 255.0f)
        );

        const float s = config_.size;
        const float g = config_.gap;
        const float t = config_.thickness;

        switch (config_.style) {
        case 0:
            dl->AddLine(ImVec2(cx, cy - g - s), ImVec2(cx, cy - g), col, t);
            dl->AddLine(ImVec2(cx, cy + g), ImVec2(cx, cy + g + s), col, t);
            dl->AddLine(ImVec2(cx - g - s, cy), ImVec2(cx - g, cy), col, t);
            dl->AddLine(ImVec2(cx + g, cy), ImVec2(cx + g + s, cy), col, t);
            break;
        case 1:
            dl->AddCircle(ImVec2(cx, cy), s + g, col, 32, t);
            break;
        case 2:
            dl->AddCircleFilled(ImVec2(cx, cy), 2.0f, col, 16);
            break;
        case 3:
            dl->AddLine(ImVec2(cx, cy - g - s), ImVec2(cx, cy - g), col, t);
            dl->AddLine(ImVec2(cx, cy + g), ImVec2(cx, cy + g + s), col, t);
            dl->AddLine(ImVec2(cx - g - s, cy), ImVec2(cx - g, cy), col, t);
            dl->AddLine(ImVec2(cx + g, cy), ImVec2(cx + g + s, cy), col, t);
            dl->AddCircleFilled(ImVec2(cx, cy), 1.5f, col, 16);
            break;
        }
    }

    CrosshairConfig& Config() noexcept { return config_; }
    [[nodiscard]] const CrosshairConfig& Config() const noexcept { return config_; }
    bool& Enabled() noexcept { return config_.enabled; }
    int& Style() noexcept { return config_.style; }
    float& Size() noexcept { return config_.size; }
    float& Gap() noexcept { return config_.gap; }
    float& Thickness() noexcept { return config_.thickness; }
    float* Color() noexcept { return config_.color; }

private:
    CrosshairConfig config_;
};

} // namespace features
