#pragma once

class settings
{
public:
	bool menu_open;
	bool init_hooks;
	bool fov_changer;
	float fov_value;
	bool lines;
	bool names;
	bool box;
	float esp_color_visible[4];
	float esp_color_invisible[4];
	bool aimbot;
	bool aimbot_smooth;
	float aimbot_fov;
	float aimbot_smooth_speed;
	bool aimbot_vis_check;
	bool god_mode;
	bool rapid_fire;
	bool one_hit_kill;
	bool no_cooldown;
	bool speed_hack;
	float speed_value;
	bool noclip;
	float noclip_speed;
	bool disable_vfx;
	bool block_shoot;
	bool block_move;
	bool block_abilities;
	bool every_move_valid;
	bool infinite_jump;
	bool invisibility;
	bool remove_spread;
	bool remove_arrow_drop;
	bool penetration;
	bool disable_ai;
	bool stream_proof;
	int aimbot_key;
	int noclip_key;


	void initialize_settings();
	void save_settings();
	void load_settings();
};