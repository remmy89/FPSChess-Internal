#pragma once
#include "pch.h"
#include <map>
#include <string>
#include <vector>
#include <functional>
#include <algorithm>

// --- Animations Helper (Recreated) ---
namespace Anim {
    template <typename T>
    T& Get(const char* label, unsigned int unique_id, T default_val) {
        static std::map<unsigned int, T> states;
        ImGuiID id = ImGui::GetID(label);
        unsigned int combined = id ^ unique_id;
        if (states.find(combined) == states.end())
            states[combined] = default_val;
        return states[combined];
    }

    inline float Lerp(float current, float target, float speed) {
        return current + (target - current) * speed * ImGui::GetIO().DeltaTime;
    }

    inline ImU32 LerpColor(ImU32 c1, ImU32 c2, float t) {
        ImVec4 v1 = ImGui::ColorConvertU32ToFloat4(c1);
        ImVec4 v2 = ImGui::ColorConvertU32ToFloat4(c2);
        ImVec4 r = ImVec4(v1.x + (v2.x - v1.x) * t, v1.y + (v2.y - v1.y) * t, v1.z + (v2.z - v1.z) * t, v1.w + (v2.w - v1.w) * t);
        return ImGui::ColorConvertFloat4ToU32(r);
    }
}

// --- Icons (Placeholders if unicodes.hpp is missing) ---
#define I_SEARCH "S"
#define I_COG "O"
#define I_EYE "V"
#define I_USER "U"

// --- Style Manager ---
class StyleManager {
public:
    // Colors
    static inline ImU32 accentColor = IM_COL32(138, 117, 255, 255);
    static inline ImU32 accentColorDim = IM_COL32(138, 117, 255, 50);
    static inline ImU32 bgColor = IM_COL32(15, 15, 19, 255);
    static inline ImU32 sidebarColor = IM_COL32(15, 15, 19, 255);
    static inline ImU32 cardColor = IM_COL32(22, 22, 27, 255);
    static inline ImU32 cardColorHover = IM_COL32(28, 28, 35, 255);
    static inline ImU32 textColor = IM_COL32(255, 255, 255, 255);
    static inline ImU32 textDimColor = IM_COL32(100, 100, 110, 255);
    static inline ImU32 borderColor = IM_COL32(40, 40, 50, 255);

    static void ApplyStyle() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 6.0f;
        style.ChildRounding = 6.0f;
        style.FrameRounding = 4.0f;
        style.GrabRounding = 4.0f;
        style.PopupRounding = 4.0f;
        style.ScrollbarRounding = 4.0f;
        style.WindowPadding = ImVec2(0, 0);
        style.FramePadding = ImVec2(8, 6);
        style.ItemSpacing = ImVec2(10, 10);
        style.ItemInnerSpacing = ImVec2(8, 6);
        style.WindowBorderSize = 0.0f;
        style.ChildBorderSize = 0.0f;
        style.FrameBorderSize = 0.0f;
        
        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg] = ImColor(15, 15, 19, 255);
        colors[ImGuiCol_ChildBg] = ImColor(22, 22, 27, 255);
        colors[ImGuiCol_Text] = ImColor(255, 255, 255, 255);
        colors[ImGuiCol_TextDisabled] = ImColor(100, 100, 110, 255);
        colors[ImGuiCol_FrameBg] = ImColor(28, 28, 35, 255);
        colors[ImGuiCol_FrameBgHovered] = ImColor(35, 35, 45, 255);
        colors[ImGuiCol_FrameBgActive] = ImColor(40, 40, 50, 255);
        colors[ImGuiCol_Button] = ImColor(138, 117, 255, 255);
        colors[ImGuiCol_ButtonHovered] = ImColor(150, 130, 255, 255);
        colors[ImGuiCol_ButtonActive] = ImColor(120, 100, 240, 255);
        colors[ImGuiCol_Header] = ImColor(28, 28, 35, 255);
        colors[ImGuiCol_HeaderHovered] = ImColor(35, 35, 45, 255);
        colors[ImGuiCol_HeaderActive] = ImColor(40, 40, 50, 255);
        colors[ImGuiCol_SliderGrab] = ImColor(138, 117, 255, 255);
        colors[ImGuiCol_SliderGrabActive] = ImColor(150, 130, 255, 255);
        colors[ImGuiCol_CheckMark] = ImColor(255, 255, 255, 255);
        colors[ImGuiCol_Separator] = ImColor(40, 40, 50, 255);
        colors[ImGuiCol_Border] = ImColor(40, 40, 50, 255);
        colors[ImGuiCol_ScrollbarBg] = ImColor(15, 15, 19, 255);
        colors[ImGuiCol_ScrollbarGrab] = ImColor(40, 40, 50, 255);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImColor(50, 50, 60, 255);
        colors[ImGuiCol_ScrollbarGrabActive] = ImColor(60, 60, 70, 255);
    }

    static ImU32 GetSchemeColor() { return accentColor; }
};

// --- Child Manager ---
class ChildManager {
public:
    static void BeginChild(const char* label, ImVec2 size = ImVec2(0, 0)) {
        // Resolve a stable outer height from the parent's available region to avoid oscillation
        ImVec2 resolved_size = size;
        if (resolved_size.y == 0.0f)
            resolved_size.y = ImGui::GetContentRegionAvail().y;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        // Remove scrollbars on the outer child to keep the available region stable
        ImGui::BeginChild(label, resolved_size, false,
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleVar();

        ImGuiWindow* window = ImGui::GetCurrentWindow();
        window->DrawList->AddText(ImGui::GetWindowPos() + ImVec2(14, 14), ImGui::GetColorU32(ImGuiCol_TextDisabled), label);

        ImGui::SetCursorPos(ImVec2(0, 32));
        char temp[64]; sprintf_s(temp, "child_%s", label);

        // Calculate remaining height based on the resolved outer height, subtracting header space
        float inner_height = resolved_size.y - 32.0f;
        if (inner_height < 1.0f) inner_height = 1.0f;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 14));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12, 12));
        ImGui::BeginChild(temp, ImVec2(-1, inner_height), false,
            ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysUseWindowPadding);

        // Smooth scrolling: accumulate wheel input into a target and lerp toward it
        ImGuiWindow* inner_window = ImGui::GetCurrentWindow();
        float& target_scroll = Anim::Get<float>(temp, 7788, inner_window->Scroll.y);
        if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
            float wheel = ImGui::GetIO().MouseWheel;
            if (wheel != 0.0f)
                target_scroll -= wheel * 40.0f;
        }
        target_scroll = ImClamp(target_scroll, 0.0f, inner_window->ScrollMax.y);
        float animated_scroll = Anim::Lerp(inner_window->Scroll.y, target_scroll, 12.0f);
        ImGui::SetScrollY(animated_scroll);

        ImGui::PushItemWidth(ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x * 2);
    }

    static void EndChild() {
        ImGui::PopItemWidth();
        ImGui::EndChild(); // Inner
        ImGui::PopStyleVar(2);
        ImGui::EndChild(); // Outer
    }
};

// --- CompBuilder (Component Builder) ---
class CompBuilder {
public:
    // Get key name string for keybind display
    static const char* GetKeyName(int vk_key) {
        static char key_buf[2] = { 0, 0 };
        
        switch (vk_key) {
        case 0: return "None";
        case VK_LBUTTON: return "LMB";
        case VK_RBUTTON: return "RMB";
        case VK_MBUTTON: return "MMB";
        case VK_XBUTTON1: return "M4";
        case VK_XBUTTON2: return "M5";
        case VK_BACK: return "Back";
        case VK_TAB: return "Tab";
        case VK_RETURN: return "Enter";
        case VK_SHIFT: return "Shift";
        case VK_CONTROL: return "Ctrl";
        case VK_MENU: return "Alt";
        case VK_PAUSE: return "Pause";
        case VK_CAPITAL: return "Caps";
        case VK_ESCAPE: return "Escape";
        case VK_SPACE: return "Space";
        case VK_PRIOR: return "PgUp";
        case VK_NEXT: return "PgDn";
        case VK_END: return "End";
        case VK_HOME: return "Home";
        case VK_LEFT: return "Left";
        case VK_UP: return "Up";
        case VK_RIGHT: return "Right";
        case VK_DOWN: return "Down";
        case VK_INSERT: return "Ins";
        case VK_DELETE: return "Del";
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
        case 'A': case 'B': case 'C': case 'D': case 'E':
        case 'F': case 'G': case 'H': case 'I': case 'J':
        case 'K': case 'L': case 'M': case 'N': case 'O':
        case 'P': case 'Q': case 'R': case 'S': case 'T':
        case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
            key_buf[0] = (char)vk_key;
            return key_buf;
        case VK_F1: return "F1";
        case VK_F2: return "F2";
        case VK_F3: return "F3";
        case VK_F4: return "F4";
        case VK_F5: return "F5";
        case VK_F6: return "F6";
        case VK_F7: return "F7";
        case VK_F8: return "F8";
        case VK_F9: return "F9";
        case VK_F10: return "F10";
        case VK_F11: return "F11";
        case VK_F12: return "F12";
        default: return "???";
        }
    }

    static bool Checkbox(const char* label, bool* v) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
        const float square_sz = 16.0f;

        const ImRect total_bb(window->DC.CursorPos, window->DC.CursorPos + ImVec2(label_size.x + style.ItemInnerSpacing.x + square_sz, square_sz + style.FramePadding.y * 2));
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);
        if (pressed) *v = !(*v);

        // Animation
        struct AnimState { float anim; float active; };
        auto& state = Anim::Get<AnimState>(label, 1122, { 0.f, 0.f });
        state.anim = Anim::Lerp(state.anim, (hovered || *v) ? 1.f : 0.f, 15.f);
        state.active = Anim::Lerp(state.active, *v ? 1.f : 0.f, 15.f);

        // Render
        const ImRect check_bb(total_bb.Min, total_bb.Min + ImVec2(square_sz, square_sz));
        
        // Background
        window->DrawList->AddRectFilled(check_bb.Min, check_bb.Max, ImGui::GetColorU32(ImGuiCol_FrameBg), 4.0f);
        
        // Active Fill
        if (state.active > 0.0f) {
            window->DrawList->AddRectFilled(check_bb.Min, check_bb.Max, ImGui::GetColorU32(ImGuiCol_Button, state.active), 4.0f);
        }

        // Checkmark
        if (state.active > 0.1f)
            ImGui::RenderCheckMark(check_bb.GetCenter() - ImVec2(4, 4), ImGui::GetColorU32(ImGuiCol_CheckMark, state.active), 8);

        ImU32 text_col = Anim::LerpColor(ImGui::GetColorU32(ImGuiCol_TextDisabled), ImGui::GetColorU32(ImGuiCol_Text), state.anim);
        ImGui::RenderText(ImVec2(check_bb.Max.x + style.ItemInnerSpacing.x, check_bb.Min.y - 1), label);

        return pressed;
    }

    static bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f") {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const float w = ImGui::CalcItemWidth();

        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
        const ImRect frame_bb(window->DC.CursorPos + ImVec2(0, label_size.y + style.ItemInnerSpacing.y), window->DC.CursorPos + ImVec2(w, label_size.y + style.ItemInnerSpacing.y + 6)); // Thin slider
        const ImRect total_bb(window->DC.CursorPos, frame_bb.Max);

        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id)) return false;

        const bool hovered = ImGui::ItemHoverable(frame_bb, id);
        bool temp_input_is_active = ImGui::TempInputTextIsActive(id);

        if (!temp_input_is_active) {
            const bool focus_requested = ImGui::FocusableItemRegister(window, id);
            const bool clicked = (hovered && g.IO.MouseClicked[0]);
            if (focus_requested || clicked) {
                ImGui::SetActiveID(id, window);
                ImGui::SetFocusID(id, window);
                ImGui::FocusWindow(window);
            }
        }

        if (g.ActiveId == id) {
            if (g.IO.MouseDown[0]) {
                // Only process if mouse Y is within reasonable range of slider
                const float y_tolerance = 30.0f;
                if (g.IO.MousePos.y >= frame_bb.Min.y - y_tolerance && g.IO.MousePos.y <= frame_bb.Max.y + y_tolerance) {
                    const float mouse_pos = g.IO.MousePos.x - frame_bb.Min.x;
                    float normalized = ImClamp(mouse_pos / frame_bb.GetWidth(), 0.0f, 1.0f);
                    *v = v_min + normalized * (v_max - v_min);
                }
                else {
                    // Mouse moved too far away vertically, clear active
                    ImGui::ClearActiveID();
                }
            }
            else {
                ImGui::ClearActiveID();
            }
        }

        // Animation
        struct AnimState { float fill; float dot_opacity; };
        auto& state = Anim::Get<AnimState>(label, 3344, { 0.f, 0.f });

        float fraction = ImClamp((*v - v_min) / (v_max - v_min), 0.0f, 1.0f);
        state.fill = Anim::Lerp(state.fill, fraction * frame_bb.GetWidth(), 15.f);

        // Render Label
        window->DrawList->AddText(total_bb.Min, ImGui::GetColorU32(ImGuiCol_Text), label);

        // Render Value Text
        char value_buf[64]; sprintf_s(value_buf, format, *v);
        window->DrawList->AddText(ImVec2(total_bb.Max.x - ImGui::CalcTextSize(value_buf).x, total_bb.Min.y), ImGui::GetColorU32(ImGuiCol_Text), value_buf);

        // Render Rail
        window->DrawList->AddRectFilled(frame_bb.Min, frame_bb.Max, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);

        // Render Grab
        ImRect grab_bb = ImRect(frame_bb.Min, ImVec2(frame_bb.Min.x + state.fill, frame_bb.Max.y));
        window->DrawList->AddRectFilled(grab_bb.Min, grab_bb.Max, StyleManager::GetSchemeColor(), 3.0f);

        // Render Dot
        window->DrawList->AddCircleFilled(ImVec2(frame_bb.Min.x + state.fill, frame_bb.GetCenter().y), 5.0f, ImColor(255, 255, 255, 255), 12);

        return false;
    }

    // Simple Color Button with Popup Color Picker
    static bool ColorEdit4(const char* label, float col[4]) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

        const float square_sz = 20.0f;
        const float w = ImGui::CalcItemWidth();
        
        const ImRect color_bb(window->DC.CursorPos, window->DC.CursorPos + ImVec2(square_sz, square_sz));
        const ImRect total_bb(window->DC.CursorPos, window->DC.CursorPos + ImVec2(w, square_sz));

        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(color_bb, id, &hovered, &held);

        // Draw label
        window->DrawList->AddText(ImVec2(color_bb.Max.x + style.ItemInnerSpacing.x, color_bb.Min.y + 2), ImGui::GetColorU32(ImGuiCol_Text), label);

        // Draw color preview
        ImU32 col32 = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], col[3]));
        window->DrawList->AddRectFilled(color_bb.Min, color_bb.Max, col32, 4.0f);
        window->DrawList->AddRect(color_bb.Min, color_bb.Max, ImGui::GetColorU32(ImGuiCol_Border), 4.0f);

        // Popup for color picking
        if (pressed) {
            ImGui::OpenPopup(label);
        }

        bool value_changed = false;
        if (ImGui::BeginPopup(label)) {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10, 10));

            // Simple RGB sliders
            value_changed |= ImGui::SliderFloat("R", &col[0], 0.0f, 1.0f, "%.2f");
            value_changed |= ImGui::SliderFloat("G", &col[1], 0.0f, 1.0f, "%.2f");
            value_changed |= ImGui::SliderFloat("B", &col[2], 0.0f, 1.0f, "%.2f");
            value_changed |= ImGui::SliderFloat("A", &col[3], 0.0f, 1.0f, "%.2f");

            // Color preview
            ImVec2 preview_pos = ImGui::GetCursorScreenPos();
            ImGui::GetWindowDrawList()->AddRectFilled(preview_pos, ImVec2(preview_pos.x + 100, preview_pos.y + 30),
                ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], col[3])), 4.0f);
            ImGui::Dummy(ImVec2(100, 30));

            // Preset buttons
            ImGui::Spacing();
            if (ImGui::Button("Red", ImVec2(45, 20))) { col[0] = 1.0f; col[1] = 0.0f; col[2] = 0.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Green", ImVec2(45, 20))) { col[0] = 0.0f; col[1] = 1.0f; col[2] = 0.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Blue", ImVec2(45, 20))) { col[0] = 0.0f; col[1] = 0.0f; col[2] = 1.0f; col[3] = 1.0f; value_changed = true; }

            if (ImGui::Button("Yellow", ImVec2(45, 20))) { col[0] = 1.0f; col[1] = 1.0f; col[2] = 0.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Cyan", ImVec2(45, 20))) { col[0] = 0.0f; col[1] = 1.0f; col[2] = 1.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Purple", ImVec2(45, 20))) { col[0] = 0.54f; col[1] = 0.46f; col[2] = 1.0f; col[3] = 1.0f; value_changed = true; }

            if (ImGui::Button("White", ImVec2(45, 20))) { col[0] = 1.0f; col[1] = 1.0f; col[2] = 1.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Black", ImVec2(45, 20))) { col[0] = 0.0f; col[1] = 0.0f; col[2] = 0.0f; col[3] = 1.0f; value_changed = true; }
            ImGui::SameLine();
            if (ImGui::Button("Orange", ImVec2(50, 20))) { col[0] = 1.0f; col[1] = 0.5f; col[2] = 0.0f; col[3] = 1.0f; value_changed = true; }

            ImGui::PopStyleVar();
            ImGui::EndPopup();
        }

        return value_changed;
    }

    // Keybind Button
    static bool Keybind(const char* label, int* key) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

        static int waiting_for_key = 0;
        static bool is_waiting = false;

        const char* key_name = is_waiting && waiting_for_key == id ? "..." : GetKeyName(*key);
        const ImVec2 key_size = ImGui::CalcTextSize(key_name, NULL, true);
        const float button_w = ImMax(50.0f, key_size.x + style.FramePadding.x * 2);
        const float w = ImGui::CalcItemWidth();

        const ImRect button_bb(window->DC.CursorPos + ImVec2(w - button_w, 0), window->DC.CursorPos + ImVec2(w, 20));
        const ImRect total_bb(window->DC.CursorPos, button_bb.Max);

        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(button_bb, id, &hovered, &held);

        // Draw label
        window->DrawList->AddText(total_bb.Min + ImVec2(0, 2), ImGui::GetColorU32(ImGuiCol_Text), label);

        // Draw button background
        ImU32 bg_col = hovered ? ImGui::GetColorU32(ImGuiCol_FrameBgHovered) : ImGui::GetColorU32(ImGuiCol_FrameBg);
        if (is_waiting && waiting_for_key == id) bg_col = StyleManager::GetSchemeColor();
        window->DrawList->AddRectFilled(button_bb.Min, button_bb.Max, bg_col, 4.0f);

        // Draw key name centered
        ImVec2 text_pos = button_bb.GetCenter() - key_size * 0.5f;
        window->DrawList->AddText(text_pos, ImGui::GetColorU32(ImGuiCol_Text), key_name);

        if (pressed) {
            is_waiting = true;
            waiting_for_key = id;
            return false;
        }

        if (is_waiting && waiting_for_key == id) {
            for (int i = 1; i < 256; i++) {
                if (GetAsyncKeyState(i) & 0x8000) {
                    if (i == VK_ESCAPE) {
                        *key = 0; // Clear bind
                        is_waiting = false;
                        waiting_for_key = 0;
                        return true;
                    }
                    else if (i != VK_LBUTTON || !hovered) {
                        *key = i;
                        is_waiting = false;
                        waiting_for_key = 0;
                        return true;
                    }
                }
            }
        }

        return false;
    }
};