#pragma once
#include "imgui.h"
#include "GUI/Style.hpp"
#include "Features/Aimbot.hpp"
#include "Features/ESP.hpp"
#include "Features/Radar.hpp"
#include "Features/Bones.hpp"
#include "Features/Crosshair.hpp"
#include "Core/Constants.hpp"
#include "Core/Config.hpp"
#include "Core/Logger.hpp"

namespace gui {

class Menu final {
public:
    void Render(features::Aimbot& aimbot, features::ESP& esp,
                features::Radar& radar, features::Bones& bones,
                features::Crosshair& crosshair,
                bool& showWatermark, core::AppConfig& cfg,
                bool& done) noexcept {
        ImGui::SetNextWindowSize(ImVec2(620.0f, 530.0f), ImGuiCond_FirstUseEver);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
        ImGui::Begin("DOMA FREE", nullptr, flags);
        {
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 win_pos = ImGui::GetWindowPos();
            ImVec2 win_size = ImGui::GetWindowSize();

            RenderTabs();
            float tab_height = 42.0f;
            float tab_bottom = tab_height;

            ImGui::SetCursorPosY(tab_bottom + 4.0f);
            ImGui::Separator();

            const float footer_height = 34.0f;
            float content_y = tab_height + 14.0f;
            float content_h = win_size.y - content_y - footer_height - 8.0f;
            if (content_h < 200.0f) content_h = 200.0f;

            ImGui::SetCursorPos(ImVec2(16.0f, content_y));
            ImVec2 content_size = ImVec2(win_size.x - 32.0f, content_h);

            if (active_tab_ == 0) RenderAimbotTab(aimbot, content_size);
            else if (active_tab_ == 1) RenderESPTab(esp, bones, content_size);
            else if (active_tab_ == 2) RenderMiscTab(radar, crosshair, showWatermark, content_size);
            else if (active_tab_ == 3) RenderSettingsTab(aimbot, esp, radar, bones, crosshair, showWatermark, cfg, done, content_size);

            // Footer
            float footer_y = win_pos.y + win_size.y - footer_height - 1.0f;
            float footer_x = win_pos.x;

            dl->AddRectFilled(
                ImVec2(footer_x, footer_y),
                ImVec2(footer_x + win_size.x, footer_y + footer_height),
                IM_COL32(10, 10, 12, 255), 0.0f
            );

            dl->AddRectFilled(
                ImVec2(footer_x, footer_y),
                ImVec2(footer_x + win_size.x, footer_y + 1.0f),
                ImGui::ColorConvertFloat4ToU32(COLOR_PURPLE), 0.0f
            );

            char title_text[64];
            snprintf(title_text, sizeof(title_text), "DOMA SERVICE");
            ImVec2 title_size = ImGui::CalcTextSize(title_text);
            dl->AddText(
                ImVec2(footer_x + 16.0f, footer_y + (footer_height - title_size.y) * 0.5f),
                ImGui::ColorConvertFloat4ToU32(COLOR_PURPLE), title_text
            );

            ImVec2 free_pos = ImVec2(footer_x + 16.0f + title_size.x + 8.0f, footer_y + (footer_height - title_size.y) * 0.5f);
            ImVec2 free_size = ImGui::CalcTextSize("FREE CHEAT");
            dl->AddRectFilled(ImVec2(free_pos.x - 3, free_pos.y - 1),
                              ImVec2(free_pos.x + free_size.x + 3, free_pos.y + free_size.y + 1),
                              IM_COL32(0, 200, 0, 200), 3.0f);
            dl->AddText(free_pos, IM_COL32(255, 255, 255, 255), "FREE CHEAT");

            char fps_text[64];
            float fps = ImGui::GetIO().Framerate;
            snprintf(fps_text, sizeof(fps_text), "%.0f FPS  |  dsc.gg/domaservice", fps);
            ImVec2 fps_size = ImGui::CalcTextSize(fps_text);
            dl->AddText(
                ImVec2(footer_x + win_size.x - fps_size.x - 16.0f, footer_y + (footer_height - fps_size.y) * 0.5f),
                IM_COL32(150, 150, 150, 255), fps_text
            );
        }
        ImGui::End();
    }

private:
    int active_tab_ = 0;
    float skelColor_[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

    static constexpr int kTabCount = 4;
    static constexpr const char* kTabNames[kTabCount] = { "Aimbot", "ESP", "Misc", "Settings" };

    void RenderTabs() noexcept {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));

        float tab_width = ImGui::GetWindowWidth() / static_cast<float>(kTabCount);

        for (int i = 0; i < kTabCount; ++i) {
            if (i > 0) ImGui::SameLine();

            if (active_tab_ == i) {
                ImGui::PushStyleColor(ImGuiCol_Button, COLOR_BG_DARK);
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, COLOR_BG_DARK);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_BG_DARK);
                ImGui::PushStyleColor(ImGuiCol_Text, COLOR_PURPLE);
            } else {
                ImGui::PushStyleColor(ImGuiCol_Button, COLOR_BG_LIGHT);
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, COLOR_BG_LIGHT);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_BG_HOVERED);
                ImGui::PushStyleColor(ImGuiCol_Text, COLOR_TEXT_WHITE);
            }

            if (ImGui::Button(kTabNames[i], ImVec2(tab_width, 42.0f))) {
                active_tab_ = i;
            }
            ImGui::PopStyleColor(4);
        }
        ImGui::PopStyleVar(2);
    }

    void RenderAimbotTab(features::Aimbot& aimbot, const ImVec2& contentSize) noexcept {
        auto& ac = aimbot.Config();
        BeginGroupBox("Aimbot", contentSize);
        {
            ImGui::Columns(2, "aim_cols", false);
            ImGui::SetColumnWidth(0, contentSize.x * 0.45f);

            CustomCheckbox("Enable Aimbot", &ac.enabled);
            CustomCheckbox("Show FOV Circle", &ac.showFov);

            ImGui::NextColumn();

            CustomSliderFloat("FOV Radius", &ac.fovRadius, core::constants::kMinFov, core::constants::kMaxFov, "%.0f");
            ImGui::Spacing();

            float btn_w = ImGui::GetColumnWidth() - 12.0f;
            float btn_h = 26.0f;

            const char* key_label = "RMB";
            switch (ac.aimKey) {
                case 0x02: key_label = "RMB"; break;
                case 0x01: key_label = "LMB"; break;
                case 0x04: key_label = "MMB"; break;
                case 0x05: key_label = "X1"; break;
                case 0x06: key_label = "X2"; break;
            }
            if (KeybindButton(key_label, ac.aimKey == 0x02, ImVec2(btn_w, btn_h))) {
                ac.aimKey = (ac.aimKey == 0x02) ? 0x01 : (ac.aimKey == 0x01) ? 0x04 : (ac.aimKey == 0x04) ? 0x05 : (ac.aimKey == 0x05) ? 0x06 : 0x02;
            }
            ImGui::Spacing();

            const char* bone_labels[] = { "Head", "Body", "Feet" };
            int bone = static_cast<int>(ac.aimBone);
            for (int b = 0; b < 3; ++b) {
                bool isActive = (bone == b);
                if (b > 0) ImGui::SameLine();
                float bbtn_w = (btn_w - 8.0f) / 3.0f;
                if (KeybindButton(bone_labels[b], isActive, ImVec2(bbtn_w, btn_h))) {
                    ac.aimBone = static_cast<features::AimBone>(b);
                }
            }

            ImGui::Columns(1);
        }
        EndGroupBox();
    }

    void RenderESPTab(features::ESP& esp, features::Bones& bones, const ImVec2& contentSize) noexcept {
        auto& ec = esp.Config();
        BeginGroupBox("Visuals", contentSize);
        {
            // Left side: ESP toggles
            ImGui::BeginChild("##esp_left", ImVec2(contentSize.x * 0.48f, contentSize.y - 16.0f), false);
            {
                ImGui::TextUnformatted("ESP");
                ImGui::Separator();
                ImGui::Spacing();

                CustomCheckbox("Bounding Box", &ec.showBox);
                ImGui::Spacing();
                CustomCheckbox("Snapline", &ec.showSnapline);
                ImGui::Spacing();
                CustomCheckbox("Health Bar", &ec.showHealthBar);
                ImGui::Spacing();
                CustomCheckbox("Player Name", &ec.showName);
                ImGui::Spacing();
                CustomCheckbox("Distance", &ec.showDist);
                ImGui::Spacing();
                CustomCheckbox("Show Teammates", &ec.showTeammates);

                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::TextUnformatted("Box Color");
                ImGui::ColorEdit4("##boxcol", ec.boxColor,
                    ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreviewHalf);
                ImGui::SameLine();
                ImVec4 col(ec.boxColor[0], ec.boxColor[1], ec.boxColor[2], ec.boxColor[3]);
                ImGui::ColorButton("##boxprev", col, 0, ImVec2(contentSize.x * 0.48f - 100.0f, 20.0f));
            }
            ImGui::EndChild();

            ImGui::SameLine();

            // Right side: Skeleton
            ImGui::BeginChild("##esp_right", ImVec2(contentSize.x * 0.48f, contentSize.y - 16.0f), false);
            {
                ImGui::TextUnformatted("Skeleton");
                ImGui::Separator();
                ImGui::Spacing();

                CustomCheckbox("Enable Skeleton", &bones.Enabled());
                ImGui::Spacing();
                if (bones.Enabled()) {
                    CustomCheckbox("Skeleton Teammates", &bones.ShowTeammates());
                    ImGui::Spacing();
                    ImGui::Spacing();

                    ImGui::TextUnformatted("Skeleton Color");
                    ImGui::ColorEdit4("##skelcol", skelColor_,
                        ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreviewHalf);
                    ImGui::SameLine();
                    ImVec4 scol(skelColor_[0], skelColor_[1], skelColor_[2], skelColor_[3]);
                    ImGui::ColorButton("##skelprev", scol, 0, ImVec2(contentSize.x * 0.48f - 100.0f, 20.0f));
                }
            }
            ImGui::EndChild();
        }
        EndGroupBox();
    }

    void RenderMiscTab(features::Radar& radar,
                       features::Crosshair& crosshair,
                       bool& showWatermark,
                       const ImVec2& contentSize) noexcept {
        BeginGroupBox("Miscellaneous", contentSize);
        {
            ImGui::Columns(2, "misc_cols", false);
            ImGui::SetColumnWidth(0, contentSize.x * 0.50f);

            CustomCheckbox("Watermark", &showWatermark);
            CustomCheckbox("2D Radar", &radar.Enabled());

            ImGui::NextColumn();

            CustomCheckbox("Crosshair", &crosshair.Enabled());

            ImGui::Columns(1);

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::SetCursorPosX((contentSize.x - 160.0f) * 0.5f);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.12f, 0.12f, 0.14f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.18f, 0.18f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.85f, 0.0f, 1.0f));
            if (ImGui::Button("CHEAT SHOP", ImVec2(160.0f, 26.0f))) {
                ShellExecuteA(nullptr, "open", "https://domaservice.sell.app/", nullptr, nullptr, SW_SHOWNORMAL);
            }
            ImGui::PopStyleColor(3);

            if (crosshair.Enabled()) {
                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::TextUnformatted("Crosshair Settings");
                ImGui::Spacing();

                const char* styles[] = { "Cross", "Circle", "Dot" };
                int idx = crosshair.Style();
                ImGui::Combo("Style", &idx, styles, 3);
                crosshair.Style() = idx;

                ImGui::Spacing();
                CustomSliderFloat("Size", &crosshair.Size(), 2.0f, 30.0f, "%.0f");
                CustomSliderFloat("Gap", &crosshair.Gap(), 0.0f, 20.0f, "%.0f");
                CustomSliderFloat("Thickness", &crosshair.Thickness(), 1.0f, 8.0f, "%.0f");
                ImGui::Spacing();
                ImGui::ColorEdit4("Crosshair Color", crosshair.Color(),
                    ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreviewHalf);
                ImGui::SameLine();
                ImVec4 ccol(crosshair.Color()[0], crosshair.Color()[1], crosshair.Color()[2], crosshair.Color()[3]);
                ImGui::ColorButton("##ch_preview", ccol, 0, ImVec2(60, 20));
                ImGui::SameLine();
                ImGui::TextUnformatted("Color");
            }
        }
        EndGroupBox();
    }

    void RenderSettingsTab(features::Aimbot& aimbot, features::ESP& esp,
                           features::Radar& radar, features::Bones& bones,
                           features::Crosshair& crosshair,
                           bool& showWatermark,
                           core::AppConfig& cfg, bool& done,
                           const ImVec2& contentSize) noexcept {
        BeginGroupBox("Settings", contentSize);
        {
            ImGui::TextUnformatted("Profile: Default");
            ImGui::Spacing();

            if (ImGui::Button("Save Config", ImVec2(140, 28))) {
                SyncConfig(aimbot, esp, radar, bones, crosshair,
                           showWatermark, cfg, skelColor_);
                const auto path = core::GetConfigPath(0);
                if (core::SaveConfig(path, cfg))
                    core::Logger::Info("Config saved");
            }
            ImGui::SameLine();
            if (ImGui::Button("Load Config", ImVec2(140, 28))) {
                const auto path = core::GetConfigPath(0);
                if (core::LoadConfig(path, cfg)) {
                    ApplyConfig(aimbot, esp, radar, bones, crosshair,
                                showWatermark, cfg, skelColor_);
                    core::Logger::Info("Config loaded");
                }
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Exit", ImVec2(140, 28)))
                done = true;
        }
        EndGroupBox();
    }

public:
    float* SkeletonColor() noexcept { return skelColor_; }

    static void SyncConfig(features::Aimbot& aimbot, features::ESP& esp,
                           features::Radar& radar, features::Bones& bones,
                           features::Crosshair& crosshair,
                           bool showWatermark,
                           core::AppConfig& cfg, float skelColor[4]) noexcept {
        auto& ac = aimbot.Config();
        cfg.aimbotEnabled = ac.enabled;
        cfg.showFov = ac.showFov;

        cfg.aimBone = static_cast<int>(ac.aimBone);
        cfg.aimKey = ac.aimKey;
        cfg.fovRadius = ac.fovRadius;
        cfg.smoothing = ac.smoothing;

        auto& ec = esp.Config();
        cfg.showBox = ec.showBox;
        cfg.showTeammates = ec.showTeammates;

        cfg.showSnapline = ec.showSnapline;
        cfg.showHealthBar = ec.showHealthBar;
        cfg.showDist = ec.showDist;
        cfg.showName = ec.showName;
        for (int i = 0; i < 4; ++i) cfg.boxColor[i] = ec.boxColor[i];

        cfg.showRadar = radar.Enabled();
        cfg.showSkeleton = bones.IsEnabled();
        cfg.showSkeletonTeammates = bones.IsShowTeammates();
        for (int i = 0; i < 4; ++i) cfg.skeletonColor[i] = skelColor[i];

        cfg.showWatermark = showWatermark;

        cfg.showCrosshair = crosshair.Enabled();
        cfg.crosshairStyle = crosshair.Style();
        cfg.crosshairSize = crosshair.Size();
        cfg.crosshairGap = crosshair.Gap();
        cfg.crosshairThickness = crosshair.Thickness();
        for (int i = 0; i < 4; ++i) cfg.crosshairColor[i] = crosshair.Color()[i];
    }

    static void ApplyConfig(features::Aimbot& aimbot, features::ESP& esp,
                            features::Radar& radar, features::Bones& bones,
                            features::Crosshair& crosshair,
                            bool& showWatermark,
                            const core::AppConfig& cfg,
                            float skelColor[4]) noexcept {
        auto& ac = aimbot.Config();
        ac.enabled = cfg.aimbotEnabled;
        ac.showFov = cfg.showFov;

        ac.aimBone = static_cast<features::AimBone>(cfg.aimBone);
        ac.aimKey = cfg.aimKey;
        ac.fovRadius = cfg.fovRadius;
        ac.smoothing = cfg.smoothing;

        auto& ec = esp.Config();
        ec.showBox = cfg.showBox;
        ec.showTeammates = cfg.showTeammates;

        ec.showSnapline = cfg.showSnapline;
        ec.showHealthBar = cfg.showHealthBar;
        ec.showDist = cfg.showDist;
        ec.showName = cfg.showName;
        for (int i = 0; i < 4; ++i) ec.boxColor[i] = cfg.boxColor[i];

        radar.Enabled() = cfg.showRadar;
        bones.Enabled() = cfg.showSkeleton;
        bones.ShowTeammates() = cfg.showSkeletonTeammates;
        for (int i = 0; i < 4; ++i) skelColor[i] = cfg.skeletonColor[i];

        showWatermark = cfg.showWatermark;

        crosshair.Enabled() = cfg.showCrosshair;
        crosshair.Style() = cfg.crosshairStyle;
        crosshair.Size() = cfg.crosshairSize;
        crosshair.Gap() = cfg.crosshairGap;
        crosshair.Thickness() = cfg.crosshairThickness;
        for (int i = 0; i < 4; ++i) crosshair.Color()[i] = cfg.crosshairColor[i];
    }
};

} // namespace gui
