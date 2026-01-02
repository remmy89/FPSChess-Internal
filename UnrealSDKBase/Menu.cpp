#include "pch.h"
#include "Menu.hpp"
#include "Settings.hpp"

// Forward define tabs content to keep code clean
void DrawLegitTab();
void DrawVisualsTab();
void DrawExploitsTab();
void DrawMovementTab();
void DrawMiscTab();
void DrawConfigTab();

void menu_imgui::cheat_gui() {
    ImGui::SetNextWindowSize(ImVec2(750, 500), ImGuiCond_Once);
    ImGui::SetNextWindowPos(ImVec2(100, 100), ImGuiCond_Once);

    ImGui::Begin("##CheatMenu", &cfg->menu_open, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoScrollbar);
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImVec2 pos = ImGui::GetWindowPos();
        ImVec2 size = ImGui::GetWindowSize();
        
        // Draw window background
        draw->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), StyleManager::bgColor, 6.0f);
        
        // --- Sidebar ---
        float sidebarWidth = 180.0f;
        draw->AddRectFilled(pos, ImVec2(pos.x + sidebarWidth, pos.y + size.y), StyleManager::sidebarColor, 6.0f, ImDrawCornerFlags_Left);
        
        // Sidebar Border
        draw->AddLine(ImVec2(pos.x + sidebarWidth, pos.y), ImVec2(pos.x + sidebarWidth, pos.y + size.y), StyleManager::borderColor);

        ImGui::SetCursorPos(ImVec2(15, 20));
        ImGui::BeginChild("##Sidebar", ImVec2(sidebarWidth - 30, size.y - 40), false);
        {
            ImGui::Spacing();
            ImGui::Spacing();
            
            const char* tabs[] = { "Aimbot", "Visuals", "Exploits", "Movement", "Misc", "Config" };
            const char* icons[] = { "(A)", "(V)", "(E)", "(M)", "(O)", "(C)" };
            
            for (int i = 0; i < 6; i++) {
                bool selected = (current_tab == i);
                
                ImGui::PushStyleColor(ImGuiCol_Button, selected ? ImVec4(0.15f, 0.15f, 0.20f, 1.0f) : ImVec4(0,0,0,0));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.15f, 0.15f, 0.20f, 0.5f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.15f, 0.20f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, selected ? StyleManager::accentColor : IM_COL32(150, 150, 160, 255));
                
                char label[64];
                sprintf_s(label, " %s  %s", icons[i], tabs[i]);
                
                if (ImGui::Button(label, ImVec2(sidebarWidth - 30, 40))) {
                    current_tab = i;
                }
                
                ImGui::PopStyleColor(4);
            }
        }
        ImGui::EndChild();

        // --- Main Content ---
        ImGui::SetCursorPos(ImVec2(sidebarWidth + 20, 20));
        ImGui::BeginChild("##Content", ImVec2(size.x - sidebarWidth - 40, size.y - 40), false);
        {
            // Top Bar (Tabs for sub-sections if needed, or just title)
            ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "Menu");
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.6f, 1.0f), "   v1.0");
            
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            
            switch (current_tab) {
                case 0: DrawLegitTab(); break;
                case 1: DrawVisualsTab(); break;
                case 2: DrawExploitsTab(); break;
                case 3: DrawMovementTab(); break;
                case 4: DrawMiscTab(); break;
                case 5: DrawConfigTab(); break;
            }
        }
        ImGui::EndChild();
    }
    ImGui::End();
}

void DrawLegitTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);
    
    // Left Column
    ChildManager::BeginChild("Aim General", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Enable Aimbot", &cfg->aimbot);
        CompBuilder::Checkbox("Visibility Check", &cfg->aimbot_vis_check);
        CompBuilder::Checkbox("Smooth Aim", &cfg->aimbot_smooth);
    }
    ChildManager::EndChild();
    
    ImGui::NextColumn();
    
    // Right Column
    ChildManager::BeginChild("Aim Settings", ImVec2(0, 0));
    {
        CompBuilder::SliderFloat("FOV", &cfg->aimbot_fov, 1.f, 180.f, "%.0f");
        
        if (cfg->aimbot_smooth) {
            CompBuilder::SliderFloat("Smooth", &cfg->aimbot_smooth_speed, 1.f, 20.f, "%.1f");
        }
        
        CompBuilder::Keybind("Aimbot Key", &cfg->aimbot_key);
    }
    ChildManager::EndChild();
    
    ImGui::Columns(1);
}

void DrawVisualsTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);
    
    ChildManager::BeginChild("ESP Options", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Box ESP", &cfg->box);
        CompBuilder::Checkbox("Snaplines", &cfg->lines);
        CompBuilder::Checkbox("Names", &cfg->names);
    }
    ChildManager::EndChild();
    
    ImGui::NextColumn();
    
    ChildManager::BeginChild("ESP Colors", ImVec2(0, 0));
    {
        CompBuilder::ColorEdit4("Visible Color", cfg->esp_color_visible);
        CompBuilder::ColorEdit4("Invisible Color", cfg->esp_color_invisible);
    }
    ChildManager::EndChild();
    
    ImGui::Columns(1);
}

void DrawExploitsTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);

    ChildManager::BeginChild("Weapon", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Rapid Fire", &cfg->rapid_fire);
        CompBuilder::Checkbox("Remove Spread", &cfg->remove_spread);
        CompBuilder::Checkbox("Remove Arrow Drop", &cfg->remove_arrow_drop);
        CompBuilder::Checkbox("Penetration", &cfg->penetration);
        CompBuilder::Checkbox("One Hit Kill", &cfg->one_hit_kill);
        CompBuilder::Checkbox("No Cooldown", &cfg->no_cooldown);
    }
    ChildManager::EndChild();

    ImGui::NextColumn();

    ChildManager::BeginChild("Player", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("God Mode", &cfg->god_mode);
    }
    ChildManager::EndChild();

    ImGui::Columns(1);
}

void DrawMovementTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);

    ChildManager::BeginChild("Movement", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Speed Hack", &cfg->speed_hack);
        if (cfg->speed_hack) {
            CompBuilder::SliderFloat("Speed", &cfg->speed_value, 100.f, 5000.f, "%.0f");
        }
        CompBuilder::Checkbox("Infinite Jump", &cfg->infinite_jump);
        CompBuilder::Checkbox("Invisibility", &cfg->invisibility);
    }
    ChildManager::EndChild();

    ImGui::NextColumn();

    ChildManager::BeginChild("Noclip", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Noclip", &cfg->noclip);
        if (cfg->noclip) {
            CompBuilder::SliderFloat("Speed", &cfg->noclip_speed, 100.f, 5000.f, "%.0f");
            CompBuilder::Keybind("Toggle Key", &cfg->noclip_key);
        }
    }
    ChildManager::EndChild();

    ImGui::Columns(1);
}

void DrawMiscTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);
    
    ChildManager::BeginChild("General", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("FOV Changer", &cfg->fov_changer);
        if (cfg->fov_changer) {
            CompBuilder::SliderFloat("FOV", &cfg->fov_value, 50.f, 170.f, "%.0f");
        }
        CompBuilder::Checkbox("Disable VFX", &cfg->disable_vfx);
        CompBuilder::Checkbox("Every Move Valid", &cfg->every_move_valid);
        CompBuilder::Checkbox("Disable AI", &cfg->disable_ai);
        
        // Stream-proof toggle (hides overlay from OBS/Discord screen capture)
        static bool prev_stream_proof = cfg->stream_proof;
        CompBuilder::Checkbox("Stream Proof", &cfg->stream_proof);
        if (cfg->stream_proof != prev_stream_proof) {
            extern HWND window;
            SetWindowDisplayAffinity(window, cfg->stream_proof ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
            prev_stream_proof = cfg->stream_proof;
        }
    }
    ChildManager::EndChild();
    
    ImGui::NextColumn();
    
    ChildManager::BeginChild("Griefing", ImVec2(0, 0));
    {
        CompBuilder::Checkbox("Block Enemy Shoot", &cfg->block_shoot);
        CompBuilder::Checkbox("Block Enemy Move", &cfg->block_move);
        CompBuilder::Checkbox("Block Enemy Abilities", &cfg->block_abilities);
    }
    ChildManager::EndChild();
    
    ImGui::Columns(1);
}

void DrawConfigTab() {
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 260);
    
    ChildManager::BeginChild("Configuration", ImVec2(0, 0));
    {
        if (ImGui::Button("Save Config", ImVec2(196, 30))) {
            cfg->save_settings();
        }
        
        ImGui::Spacing();

        if (ImGui::Button("Load Config", ImVec2(196, 30))) {
            cfg->load_settings();
        }
        
        ImGui::Spacing();

        if (ImGui::Button("Reset Config", ImVec2(196, 30))) {
            cfg->initialize_settings();
        }
    }
    ChildManager::EndChild();
    
    ImGui::Columns(1);
}
