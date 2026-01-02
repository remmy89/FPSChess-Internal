#include "pch.h"

#define ConfigFile ("C:\\Config\\GreedIsBad.ini")

void settings::initialize_settings()
{
	this->fov_changer = false;
	this->fov_value = 120.0f;
	this->init_hooks = true;
	this->lines = false;
	this->names = false;
	this->box = false;
	this->aimbot = false;
	this->aimbot_smooth = false;
	this->aimbot_fov = 90.0f;
	this->aimbot_smooth_speed = 5.0f;
	this->aimbot_vis_check = true;
	this->god_mode = false;
	this->rapid_fire = false;
	this->one_hit_kill = false;
	this->no_cooldown = false;
	this->speed_hack = false;
	this->speed_value = 1000.0f;
	this->noclip = false;
	this->noclip_speed = 1000.0f;
	this->disable_vfx = false;
	this->block_shoot = false;
	this->block_move = false;
	this->block_abilities = false;
	this->every_move_valid = false;
	this->infinite_jump = false;
	this->invisibility = false;
	this->remove_spread = false;
	this->remove_arrow_drop = false;
	this->penetration = false;
	this->disable_ai = false;
	this->stream_proof = false;
	// ESP Colors (RGBA)
	this->esp_color_visible[0] = 0.0f;   // Green for visible
	this->esp_color_visible[1] = 1.0f;
	this->esp_color_visible[2] = 0.0f;
	this->esp_color_visible[3] = 1.0f;
	this->esp_color_invisible[0] = 1.0f; // Red for not visible
	this->esp_color_invisible[1] = 0.0f;
	this->esp_color_invisible[2] = 0.0f;
	this->esp_color_invisible[3] = 1.0f;
	// Keybinds
	this->aimbot_key = 0x02; // Right mouse button
	this->noclip_key = 0x56; // V key
}

void settings::save_settings()
{
	fopen_s(&file, ConfigFile, ("wb"));
	if (file) {
		fwrite(&cfg, sizeof(cfg), 1, file);
		fclose(file);
	}
}

void settings::load_settings()
{
	fopen_s(&file, ConfigFile, ("rb"));
	if (file) {
		fseek(file, 0, SEEK_END);
		auto size = ftell(file);

		if (size == sizeof(cfg)) {
			fseek(file, 0, SEEK_SET);
			fread(&cfg, sizeof(cfg), 1, file);
			fclose(file);
		}
		else
		{
			fclose(file);
			initialize_settings();
		}
	}
	else
	{
		initialize_settings();
	}
}
