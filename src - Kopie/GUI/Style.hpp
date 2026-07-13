#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>
#include <imgui_internal.h>
#include <cstdio>

#define COLOR_PURPLE       ImVec4(0.776f, 0.365f, 0.984f, 1.0f)
#define COLOR_BG_DARK      ImVec4(0.078f, 0.078f, 0.086f, 1.0f)
#define COLOR_BG_LIGHT     ImVec4(0.200f, 0.200f, 0.227f, 1.0f)
#define COLOR_BG_HOVERED   ImVec4(0.235f, 0.235f, 0.267f, 1.0f)
#define COLOR_GREY_UNCHECK ImVec4(0.463f, 0.463f, 0.463f, 1.0f)
#define COLOR_GREY_BORDER  ImVec4(0.169f, 0.161f, 0.188f, 1.0f)
#define COLOR_TEXT_WHITE   ImVec4(0.863f, 0.863f, 0.863f, 1.0f)
#define COLOR_BUTTON_BG    ImVec4(0.235f, 0.235f, 0.255f, 1.0f)
#define COLOR_BUTTON_BORDER ImVec4(0.314f, 0.314f, 0.333f, 1.0f)

inline void SetupTes6tesStyle() {
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding = 0.0f;
    style.ChildRounding = 0.0f;
    style.FrameRounding = 0.0f;
    style.GrabRounding = 0.0f;
    style.PopupRounding = 0.0f;
    style.ScrollbarRounding = 0.0f;
    style.TabRounding = 0.0f;

    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.PopupBorderSize = 1.0f;

    style.WindowPadding = ImVec2(0.0f, 0.0f);
    style.ItemSpacing = ImVec2(8.0f, 8.0f);
    style.ItemInnerSpacing = ImVec2(8.0f, 8.0f);

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg] = COLOR_BG_DARK;
    colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    colors[ImGuiCol_Border] = COLOR_GREY_BORDER;
    colors[ImGuiCol_Text] = COLOR_TEXT_WHITE;

    colors[ImGuiCol_Header] = COLOR_BG_DARK;
    colors[ImGuiCol_HeaderActive] = COLOR_BG_DARK;
    colors[ImGuiCol_HeaderHovered] = COLOR_BG_DARK;

    colors[ImGuiCol_Button] = COLOR_BUTTON_BG;
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.28f, 0.28f, 0.31f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.32f, 0.32f, 0.35f, 1.0f);

    colors[ImGuiCol_FrameBg] = COLOR_BG_LIGHT;
    colors[ImGuiCol_FrameBgHovered] = COLOR_BG_HOVERED;
    colors[ImGuiCol_FrameBgActive] = COLOR_BG_HOVERED;
    colors[ImGuiCol_CheckMark] = COLOR_PURPLE;
    colors[ImGuiCol_SliderGrab] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
}

inline bool CustomCheckbox(const char* label, bool* v) {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
    const float square_sz = 16.0f;
    const ImVec2 pos = window->DC.CursorPos;

    const ImRect total_bb(
        ImVec2(pos.x, pos.y + 4.0f),
        ImVec2(pos.x + square_sz + style.ItemInnerSpacing.x + label_size.x, pos.y + square_sz + 4.0f)
    );

    ImGui::ItemSize(total_bb, 0.0f);
    if (!ImGui::ItemAdd(total_bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);
    if (pressed) { *v = !(*v); ImGui::MarkItemEdited(id); }

    const ImRect check_bb(
        ImVec2(pos.x, pos.y + 4.0f),
        ImVec2(pos.x + square_sz, pos.y + square_sz + 4.0f)
    );

    ImU32 box_col = *v ? ImGui::ColorConvertFloat4ToU32(COLOR_PURPLE) : ImGui::ColorConvertFloat4ToU32(COLOR_GREY_UNCHECK);
    window->DrawList->AddRectFilled(check_bb.Min, check_bb.Max, box_col, 0.0f);

    if (label_size.x > 0.0f) {
        ImGui::RenderText(ImVec2(check_bb.Max.x + style.ItemInnerSpacing.x, check_bb.Min.y - 1.0f), label);
    }
    return pressed;
}

inline bool CustomSliderInt(const char* label, int* v, int v_min, int v_max) {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float width = ImGui::GetContentRegionAvail().x;
    const float label_height = ImGui::GetTextLineHeight();
    const float track_height = 6.0f;
    const float total_height = label_height + track_height + 10.0f;

    const ImVec2 pos = window->DC.CursorPos;
    const ImRect total_bb(pos, ImVec2(pos.x + width, pos.y + total_height));

    ImGui::ItemSize(total_bb, 0.0f);
    if (!ImGui::ItemAdd(total_bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

    float fraction = (float)(*v - v_min) / (float)(v_max - v_min);
    if (fraction < 0.0f) fraction = 0.0f;
    if (fraction > 1.0f) fraction = 1.0f;

    if (held) {
        const float track_y_start = pos.y + label_height + 6.0f;
        float mouse_x = g.IO.MousePos.x;
        float clicked_fraction = (mouse_x - pos.x) / width;
        if (clicked_fraction < 0.0f) clicked_fraction = 0.0f;
        if (clicked_fraction > 1.0f) clicked_fraction = 1.0f;
        *v = v_min + (int)(clicked_fraction * (v_max - v_min) + 0.5f);
        if (*v < v_min) *v = v_min;
        if (*v > v_max) *v = v_max;
        pressed = true;
    }

    window->DrawList->AddText(pos, ImGui::GetColorU32(ImGuiCol_Text), label);

    char value_buf[16];
    snprintf(value_buf, sizeof(value_buf), "%d", *v);
    float value_width = ImGui::CalcTextSize(value_buf).x;
    window->DrawList->AddText(ImVec2(pos.x + width - value_width, pos.y), ImGui::GetColorU32(ImGuiCol_Text), value_buf);

    const float track_y = pos.y + label_height + 6.0f;
    const ImRect track_bb(ImVec2(pos.x, track_y), ImVec2(pos.x + width, track_y + track_height));
    const float grab_x = pos.x + fraction * width;

    window->DrawList->AddRectFilled(track_bb.Min, track_bb.Max, IM_COL32(45, 45, 52, 255), 0.0f);
    window->DrawList->AddRectFilled(track_bb.Min, ImVec2(grab_x, track_bb.Max.y), ImGui::ColorConvertFloat4ToU32(COLOR_PURPLE), 0.0f);

    const float grab_w = 6.0f;
    const float grab_h = 12.0f;
    const ImRect grab_bb(
        ImVec2(grab_x - grab_w / 2.0f, track_y - (grab_h - track_height) / 2.0f),
        ImVec2(grab_x + grab_w / 2.0f, track_y + track_height + (grab_h - track_height) / 2.0f)
    );
    window->DrawList->AddRectFilled(grab_bb.Min, grab_bb.Max, IM_COL32(255, 255, 255, 255), 0.0f);

    return pressed;
}

inline bool CustomSliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f") {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float width = ImGui::GetContentRegionAvail().x;
    const float label_height = ImGui::GetTextLineHeight();
    const float track_height = 6.0f;
    const float total_height = label_height + track_height + 10.0f;

    const ImVec2 pos = window->DC.CursorPos;
    const ImRect total_bb(pos, ImVec2(pos.x + width, pos.y + total_height));

    ImGui::ItemSize(total_bb, 0.0f);
    if (!ImGui::ItemAdd(total_bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

    float fraction = (*v - v_min) / (v_max - v_min);
    if (fraction < 0.0f) fraction = 0.0f;
    if (fraction > 1.0f) fraction = 1.0f;

    if (held) {
        float mouse_x = g.IO.MousePos.x;
        float clicked_fraction = (mouse_x - pos.x) / width;
        if (clicked_fraction < 0.0f) clicked_fraction = 0.0f;
        if (clicked_fraction > 1.0f) clicked_fraction = 1.0f;
        *v = v_min + clicked_fraction * (v_max - v_min);
        if (*v < v_min) *v = v_min;
        if (*v > v_max) *v = v_max;
        pressed = true;
    }

    window->DrawList->AddText(pos, ImGui::GetColorU32(ImGuiCol_Text), label);

    char value_buf[16];
    snprintf(value_buf, sizeof(value_buf), format, *v);
    float value_width = ImGui::CalcTextSize(value_buf).x;
    window->DrawList->AddText(ImVec2(pos.x + width - value_width, pos.y), ImGui::GetColorU32(ImGuiCol_Text), value_buf);

    const float track_y = pos.y + label_height + 6.0f;
    const ImRect track_bb(ImVec2(pos.x, track_y), ImVec2(pos.x + width, track_y + track_height));
    const float grab_x = pos.x + fraction * width;

    window->DrawList->AddRectFilled(track_bb.Min, track_bb.Max, IM_COL32(45, 45, 52, 255), 0.0f);
    window->DrawList->AddRectFilled(track_bb.Min, ImVec2(grab_x, track_bb.Max.y), ImGui::ColorConvertFloat4ToU32(COLOR_PURPLE), 0.0f);

    const float grab_w = 6.0f;
    const float grab_h = 12.0f;
    const ImRect grab_bb(
        ImVec2(grab_x - grab_w / 2.0f, track_y - (grab_h - track_height) / 2.0f),
        ImVec2(grab_x + grab_w / 2.0f, track_y + track_height + (grab_h - track_height) / 2.0f)
    );
    window->DrawList->AddRectFilled(grab_bb.Min, grab_bb.Max, IM_COL32(255, 255, 255, 255), 0.0f);

    return pressed;
}

inline void BeginGroupBox(const char* title, const ImVec2& size = ImVec2(0.0f, 0.0f)) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_Border, COLOR_GREY_BORDER);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.0f, 20.0f));

    ImGui::BeginChild(title, size, true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    float window_width = ImGui::GetWindowSize().x;
    float text_width = ImGui::CalcTextSize(title).x;
    ImGui::SetCursorPosX((window_width - text_width) * 0.5f);

    ImGui::PushStyleColor(ImGuiCol_Text, COLOR_PURPLE);
    ImGui::Text(title);
    ImGui::PopStyleColor();

    ImGui::Spacing();
    ImGui::Spacing();
}

inline void EndGroupBox() {
    ImGui::EndChild();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor(2);
}

inline bool KeybindButton(const char* label, bool active, const ImVec2& size = ImVec2(0.0f, 0.0f)) {
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Border, COLOR_BUTTON_BORDER);

    if (active) {
        ImGui::PushStyleColor(ImGuiCol_Text, COLOR_PURPLE);
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, COLOR_TEXT_WHITE);
    }

    bool pressed = ImGui::Button(label, size);

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();
    return pressed;
}
