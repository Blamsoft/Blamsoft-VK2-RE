format_version = "2.0"
Q=5

front = jbox.panel{
	graphics = { node = "S_backdrop" },
	widgets = {
		jbox.static_decoration{
			graphics = { node = "panel_mod_lfo" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},

		-- Chorus
		jbox.static_decoration{
			graphics = { node = "panel_chorus" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_chorus_delay", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_chorus_delay",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_chorus_rate", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_chorus_rate",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_chorus_depth", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_chorus_depth",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_analog_knob_chorus_feedback", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_chorus_feedback",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_chorus_mix", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_chorus_mix",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1 },
		},

		-- Phaser
		jbox.static_decoration{
			graphics = { node = "panel_phaser" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_notches", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_notches",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_width", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_width",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_frequency", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_frequency",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_mod_amt", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_mod_amount",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_feedback", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_feedback",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_rate", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_rate",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_analog_knob_phaser_offset", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_offset",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_phaser_mix", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_phaser_mix",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 2 },
		},

		-- Distortion
		jbox.static_decoration{
			graphics = { node = "panel_distortion" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_drive", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_drive",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_high_cut", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_high_cut",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_type", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_type",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_low_cut", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_low_cut",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_level", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_level",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_distortion_mix", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_distortion_mix",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 3 },
		},

		-- Delay
		jbox.static_decoration{
			graphics = { node = "panel_delay" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_mode", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_mode",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_time", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_time",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_analog_knob_delay_tone", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_tone",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_drive", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_drive",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_feedback", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_feedback",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_mod_amt", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_mod_amount",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_mod_rate", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_mod_rate",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_delay_mix", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_delay_mix",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 4 },
		},

		-- Reverb
		jbox.static_decoration{
			graphics = { node = "panel_reverb" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_low_time", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_low_time",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_mid_time", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_mid_time",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_crossover", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_crossover",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_damping", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_damping",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_delay", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_delay",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_mod_amt", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_mod_amount",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_mod_rate", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_mod_rate",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_reverb_mix", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/fx_reverb_mix",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 5 },
		},

		-- Effects ordering and enable
		jbox.custom_display{
			graphics={ node = "panel_effects_display", },
			display_width_pixels = 48,
			display_height_pixels = 93,
			draw_function="display_effects",
			gesture_function="recognize_gesture_effects",
			values={
				"/custom_properties/fx_chorus_enable",
				"/custom_properties/fx_distortion_enable",
				"/custom_properties/fx_phaser_enable",
				"/custom_properties/fx_delay_enable",
				"/custom_properties/fx_reverb_enable",
				"/custom_properties/fx_chorus_slot",
				"/custom_properties/fx_distortion_slot",
				"/custom_properties/fx_phaser_slot",
				"/custom_properties/fx_delay_slot",
				"/custom_properties/fx_reverb_slot",
			},
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 1, 2, 3, 4, 5 },
        },

		-- Panel selection
		jbox.static_decoration{
			graphics = { node = "panel_selection_button_bg" },
		},
		jbox.popup_button{
			graphics = { node = "panel_selection_button" },
			value = "/custom_properties/panel_selection",
			text_color = { 38, 152, 162 },
			text_style = "Big bold LCD font",
			show_automation_rect = true,
			show_remote_box = true,
		},

		jbox.device_name{
			graphics = { node = "S_device_name" },
		},
		jbox.patch_browse_group{
			graphics = { node = "S_patch_browse_group" },
		},
		jbox.patch_name{
			graphics = { node = "S_patch_name" },
			text_style = "Small LCD font",
			center = true,
			loader_alt_color = { 0, 0, 0 },
			fg_color = { 229, 45, 22 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc1_range_osc1_sync_time_osc1_low_octave_osc1_semi_osc1_semi_osc1_semi_osc1_semi_osc1_semi_osc1_semi", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*9 } },
			value_switch = "/custom_properties/osc1_range",
			values = { "/custom_properties/osc1_sync_time", "/custom_properties/osc1_low_octave", "/custom_properties/osc1_semi", "/custom_properties/osc1_semi", "/custom_properties/osc1_semi", "/custom_properties/osc1_semi", "/custom_properties/osc1_semi", "/custom_properties/osc1_semi" },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc1_range_osc1_sync_fine_osc1_low_semitones_osc1_fine_osc1_fine_osc1_fine_osc1_fine_osc1_fine_osc1_fine", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*9 } },
			value_switch = "/custom_properties/osc1_range",
			values = { "/custom_properties/osc1_sync_fine", "/custom_properties/osc1_low_semitones", "/custom_properties/osc1_fine", "/custom_properties/osc1_fine", "/custom_properties/osc1_fine", "/custom_properties/osc1_fine", "/custom_properties/osc1_fine", "/custom_properties/osc1_fine" },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc1_range", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*10 } },
			value = "/custom_properties/osc1_range",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc1_shape", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/osc1_shape",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc1_frequency_mod_1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc1_frequency_mod_1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc1_frequency_mod_1_selection" },
			gesture_function = "recognize_gesture_osc1_frequency_mod_1_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc1_frequency_mod_1_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc1_frequency_mod_2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc1_frequency_mod_2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc1_frequency_mod_2_selection" },
			gesture_function = "recognize_gesture_osc1_frequency_mod_2_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc1_frequency_mod_2_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc1_linear_fm_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc1_linear_fm_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc1_linear_fm_mod_selection" },
			gesture_function = "recognize_gesture_osc1_linear_fm_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc1_linear_fm_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc1_shape_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc1_shape_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc1_shape_mod_selection" },
			gesture_function = "recognize_gesture_osc1_shape_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc1_shape_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc2_range_osc2_sync_time_osc2_low_octave_osc2_semi_osc2_semi_osc2_semi_osc2_semi_osc2_semi_osc2_semi", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*9 } },
			value_switch = "/custom_properties/osc2_range",
			values = { "/custom_properties/osc2_sync_time", "/custom_properties/osc2_low_octave", "/custom_properties/osc2_semi", "/custom_properties/osc2_semi", "/custom_properties/osc2_semi", "/custom_properties/osc2_semi", "/custom_properties/osc2_semi", "/custom_properties/osc2_semi" },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc2_range_osc2_sync_fine_osc2_low_semitones_osc2_fine_osc2_fine_osc2_fine_osc2_fine_osc2_fine_osc2_fine", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*9 } },
			value_switch = "/custom_properties/osc2_range",
			values = { "/custom_properties/osc2_sync_fine", "/custom_properties/osc2_low_semitones", "/custom_properties/osc2_fine", "/custom_properties/osc2_fine", "/custom_properties/osc2_fine", "/custom_properties/osc2_fine", "/custom_properties/osc2_fine", "/custom_properties/osc2_fine" },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc2_range", hit_boundaries = { left=Q*3, top=Q*3, right=Q*3, bottom=Q*10 } },
			value = "/custom_properties/osc2_range",
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_osc2_hard_sync", hit_boundaries = { left=Q*2, top=Q*10, right=Q*2, bottom=Q*9 } },
			value = "/custom_properties/osc2_hard_sync",
			handle_size = 0,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc2_shape", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/osc2_shape",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc2_frequency_mod_1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc2_frequency_mod_1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc2_frequency_mod_1_selection" },
			gesture_function = "recognize_gesture_osc2_frequency_mod_1_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc2_frequency_mod_1_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc2_frequency_mod_2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc2_frequency_mod_2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc2_frequency_mod_2_selection" },
			gesture_function = "recognize_gesture_osc2_frequency_mod_2_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc2_frequency_mod_2_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc2_linear_fm_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc2_linear_fm_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc2_linear_fm_mod_selection" },
			gesture_function = "recognize_gesture_osc2_linear_fm_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc2_linear_fm_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc2_shape_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc2_shape_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc2_shape_mod_selection" },
			gesture_function = "recognize_gesture_osc2_shape_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc2_shape_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc3_range_osc3_sync_time_osc3_low_octave_osc3_semi_osc3_semi_osc3_semi_osc3_semi_osc3_semi_osc3_semi", hit_boundaries = { left=Q*3, top=Q*3, right=Q*4, bottom=Q*9 } },
			value_switch = "/custom_properties/osc3_range",
			values = { "/custom_properties/osc3_sync_time", "/custom_properties/osc3_low_octave", "/custom_properties/osc3_semi", "/custom_properties/osc3_semi", "/custom_properties/osc3_semi", "/custom_properties/osc3_semi", "/custom_properties/osc3_semi", "/custom_properties/osc3_semi" },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc3_range_osc3_sync_fine_osc3_low_semitones_osc3_fine_osc3_fine_osc3_fine_osc3_fine_osc3_fine_osc3_fine", hit_boundaries = { left=Q*3, top=Q*3, right=Q*4, bottom=Q*9 } },
			value_switch = "/custom_properties/osc3_range",
			values = { "/custom_properties/osc3_sync_fine", "/custom_properties/osc3_low_semitones", "/custom_properties/osc3_fine", "/custom_properties/osc3_fine", "/custom_properties/osc3_fine", "/custom_properties/osc3_fine", "/custom_properties/osc3_fine", "/custom_properties/osc3_fine" },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc3_range", hit_boundaries = { left=Q*3, top=Q*3, right=Q*4, bottom=Q*10 } },
			value = "/custom_properties/osc3_range",
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_osc3_hard_sync", hit_boundaries = { left=Q*2, top=Q*10, right=Q*2, bottom=Q*9 } },
			value = "/custom_properties/osc3_hard_sync",
			handle_size = 0,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc3_shape", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/osc3_shape",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc3_frequency_mod_1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc3_frequency_mod_1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc3_frequency_mod_1_selection" },
			gesture_function = "recognize_gesture_osc3_frequency_mod_1_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc3_frequency_mod_1_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc3_frequency_mod_2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc3_frequency_mod_2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc3_frequency_mod_2_selection" },
			gesture_function = "recognize_gesture_osc3_frequency_mod_2_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc3_frequency_mod_2_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc3_linear_fm_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/osc3_linear_fm_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc3_linear_fm_mod_selection" },
			gesture_function = "recognize_gesture_osc3_linear_fm_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc3_linear_fm_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_osc3_shape_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/osc3_shape_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_osc3_shape_mod_selection" },
			gesture_function = "recognize_gesture_osc3_shape_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/osc3_shape_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mix1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/mix1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_mix1_selection" },
			gesture_function = "recognize_gesture_mix1_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/mix1_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mix2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/mix2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_mix2_selection" },
			gesture_function = "recognize_gesture_mix2_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/mix2_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mix3_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/mix3_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_mix3_selection" },
			gesture_function = "recognize_gesture_mix3_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/mix3_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mix4_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/mix4_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_mix4_selection" },
			gesture_function = "recognize_gesture_mix4_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/mix4_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mixer_drive", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/mixer_drive",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_filters_frequency", hit_boundaries = { left=Q*4, top=Q*3, right=Q*3, bottom=Q*10 } },
			value = "/custom_properties/filters_frequency",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_filters_resonance", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/filters_resonance",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_filters_mode_filters_spacing_filters_bandwidth_filters_crossfade", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value_switch = "/custom_properties/filters_mode",
			values = { "/custom_properties/filters_spacing", "/custom_properties/filters_bandwidth", "/custom_properties/filters_crossfade" },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_filters_lp_poles_filters_lp_poles" },
			gesture_function = "recognize_gesture_filters_lp_poles",
			draw_function = "display_filters_lp_poles",
			values = { "/custom_properties/filters_lp_poles" },
			display_height_pixels = 13,
			display_width_pixels = 23,
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_filters_hp_poles_filters_hp_poles" },
			gesture_function = "recognize_gesture_filters_hp_poles",
			draw_function = "display_filters_hp_poles",
			values = { "/custom_properties/filters_hp_poles" },
			display_height_pixels = 13,
			display_width_pixels = 23,
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_filters_mode", hit_boundaries = { left=Q*2, top=Q*10, right=Q*2, bottom=Q*10 } },
			value = "/custom_properties/filters_mode",
			handle_size = 0,
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_filters_algorithm", hit_boundaries = { left=Q*2, top=Q*10, right=Q*2, bottom=Q*10 } },
			value = "/custom_properties/filters_algorithm",
			handle_size = 0,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_filters_frequency_mod_1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/filters_frequency_mod_1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_filters_frequency_mod_1_selection" },
			gesture_function = "recognize_gesture_filters_frequency_mod_1_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/filters_frequency_mod_1_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_filters_frequency_mod_2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/filters_frequency_mod_2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_filters_frequency_mod_2_selection" },
			gesture_function = "recognize_gesture_filters_frequency_mod_2_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/filters_frequency_mod_2_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_filters_frequency_mod_3_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/filters_frequency_mod_3_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_filters_frequency_mod_3_selection" },
			gesture_function = "recognize_gesture_filters_frequency_mod_3_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/filters_frequency_mod_3_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_filters_signal_mod_selection" },
			gesture_function = "recognize_gesture_filters_signal_mod_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/filters_signal_mod_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env1_attack", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack_synced",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
			},
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env1_decay", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay_synced",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
			},
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env1_sustain", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/env1_sustain",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env1_release", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release_synced",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
			},
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_env1_velocity_sensitivity", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/env1_velocity_sensitivity",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_env1_curve", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/env1_curve",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_env1_mode_selection_env1_mode_selection" },
			gesture_function = "recognize_gesture_env1_mode_selection",
			draw_function = "display_env1_mode_selection",
			values = { "/custom_properties/env1_mode_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env2_attack", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack_synced",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
			},
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env2_decay", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay_synced",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
			},
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env2_sustain", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/env2_sustain",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_env2_release", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release_synced",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
			},
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_env2_velocity_sensitivity", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/env2_velocity_sensitivity",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_env2_curve", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/env2_curve",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_env2_mode_selection_env2_mode_selection" },
			gesture_function = "recognize_gesture_env2_mode_selection",
			draw_function = "display_env2_mode_selection",
			values = { "/custom_properties/env2_mode_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_amp_level_mode_amp_level_lin_amp_level_db", hit_boundaries = { left=Q*3, top=Q*4, right=Q*3, bottom=Q*9 } },
			value = "/custom_properties/amp_level_db",
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_amp_level_mode", hit_boundaries = { left=Q*1, top=Q*9, right=Q*1, bottom=Q*10 } },
			value = "/custom_properties/amp_level_mode",
			handle_size = 0,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_amp_drive", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/amp_drive",
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_amp_control_mod_1_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/amp_control_mod_1_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_amp_control_mod_1_selection" },
			gesture_function = "recognize_gesture_amp_control_mod_1_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/amp_control_mod_1_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_amp_control_mod_2_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/amp_control_mod_2_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_amp_control_mod_2_selection" },
			gesture_function = "recognize_gesture_amp_control_mod_2_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/amp_control_mod_2_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_amp_pan_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/amp_pan_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_amp_pan_mod_selection" },
			gesture_function = "recognize_gesture_amp_pan_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/amp_pan_mod_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_stereo_amp_signal_mod_selection" },
			gesture_function = "recognize_gesture_amp_signal_mod_selection",
			draw_function = "display_vk2_popup_button_stereo",
			values = { "/custom_properties/amp_signal_mod_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.sequence_meter{
			graphics = { node = "S_sequence_meter_note_on" },
			value = "/custom_properties/note_on",
		},
		jbox.pitch_wheel{
			graphics = { node = "S_pitch_wheel_pitch_bend", hit_boundaries = { left=Q*4, top=Q*7, right=Q*3, bottom=Q*7 } },
			value = "/custom_properties/pitch_bend",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mod_wheel", hit_boundaries = { left=Q*3, top=Q*7, right=Q*4, bottom=Q*7 } },
			value = "/custom_properties/mod_wheel",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_bend_range_bend_range" },
			gesture_function = "recognize_gesture_bend_range",
			draw_function = "display_bend_range",
			values = { "/custom_properties/bend_range" },
			display_height_pixels = 13,
			display_width_pixels = 23,
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_pitch_mod_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/pitch_mod_amount",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_pitch_mod_selection" },
			gesture_function = "recognize_gesture_pitch_mod_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/pitch_mod_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_polyphony_polyphony" },
			gesture_function = "recognize_gesture_polyphony",
			draw_function = "display_polyphony",
			values = { "/custom_properties/polyphony" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_keyboard_mode_keyboard_mode" },
			gesture_function = "recognize_gesture_keyboard_mode",
			draw_function = "display_keyboard_mode",
			values = { "/custom_properties/keyboard_mode" },
			display_height_pixels = 14,
			display_width_pixels = 47,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_glide_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/glide_amount",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_unison_density", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/unison_density",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_unison_detune", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value = "/custom_properties/unison_detune",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_unison_spread", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/unison_spread",
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_modbus1_source_selection" },
			gesture_function = "recognize_gesture_modbus1_source_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/modbus1_source_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_modbus1_scale_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*4 } },
			value = "/custom_properties/modbus1_scale_amount",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_modbus1_scale_selection" },
			gesture_function = "recognize_gesture_modbus1_scale_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/modbus1_scale_selection" },
			display_height_pixels = 13,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_modbus2_source_selection" },
			gesture_function = "recognize_gesture_modbus2_source_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/modbus2_source_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.zero_snap_knob{
			graphics = { node = "S_zero_snap_knob_modbus2_scale_amount", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*5 } },
			value = "/custom_properties/modbus2_scale_amount",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_vk2_popup_button_modbus2_scale_selection" },
			gesture_function = "recognize_gesture_modbus2_scale_selection",
			draw_function = "display_vk2_popup_button",
			values = { "/custom_properties/modbus2_scale_selection" },
			display_height_pixels = 14,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_lfo1_mode_lfo1_rate_lfo1_rate_lfo1_rate_lfo1_sync_time", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value_switch = "/custom_properties/lfo1_mode",
			values = { "/custom_properties/lfo1_rate", "/custom_properties/lfo1_rate", "/custom_properties/lfo1_rate", "/custom_properties/lfo1_sync_time" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_lfo1_mode_lfo1_mode" },
			gesture_function = "recognize_gesture_lfo1_mode",
			draw_function = "display_lfo1_mode",
			values = { "/custom_properties/lfo1_mode" },
			display_height_pixels = 13,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.sequence_meter{
			graphics = { node = "S_sequence_meter_lfo1_lamp" },
			value = "/custom_properties/lfo1_lamp",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_lfo2_mode_lfo2_rate_lfo2_rate_lfo2_rate_lfo2_sync_time", hit_boundaries = { left=Q*0, top=Q*0, right=Q*0, bottom=Q*3 } },
			value_switch = "/custom_properties/lfo2_mode",
			values = { "/custom_properties/lfo2_rate", "/custom_properties/lfo2_rate", "/custom_properties/lfo2_rate", "/custom_properties/lfo2_sync_time" },
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.custom_display{
			graphics = { node = "S_custom_display_display_lfo2_mode_lfo2_mode" },
			gesture_function = "recognize_gesture_lfo2_mode",
			draw_function = "display_lfo2_mode",
			values = { "/custom_properties/lfo2_mode" },
			display_height_pixels = 14,
			display_width_pixels = 47,
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
		jbox.sequence_meter{
			graphics = { node = "S_sequence_meter_lfo2_lamp" },
			value = "/custom_properties/lfo2_lamp",
			visibility_switch = "/custom_properties/panel_selection",
			visibility_values = { 0 },
		},
	},
}

folded_front = jbox.panel{
	graphics = { node = "S_backdrop" },
	widgets = {
		jbox.device_name{
			graphics = { node = "S_device_name" },
		},
		jbox.sequence_meter{
			graphics = { node = "S_sequence_meter_note_on" },
			value = "/custom_properties/note_on",
		},
		jbox.patch_browse_group{
			graphics = { node = "S_patch_browse_group" },
		},
		jbox.patch_name{
			graphics = { node = "S_patch_name" },
			text_style = "Small LCD font",
			center = true,
			loader_alt_color = { 0, 0, 0 },
			fg_color = { 255, 50, 25 },
		},
	},
}

back = jbox.panel{
	graphics = { node = "S_backdrop" },
	widgets = {
		jbox.device_name{
			graphics = { node = "S_device_name" },
		},
		jbox.placeholder{
			graphics = { node = "S_placeholder" },
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc1_sine" },
			socket = "/cv_outputs/cv_out_osc1_sine",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc1_sine" },
			socket = "/audio_outputs/audio_out_osc1_sine",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc1_triangular" },
			socket = "/cv_outputs/cv_out_osc1_triangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc1_triangular" },
			socket = "/audio_outputs/audio_out_osc1_triangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc1_sawtooth" },
			socket = "/cv_outputs/cv_out_osc1_sawtooth",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc1_sawtooth" },
			socket = "/audio_outputs/audio_out_osc1_sawtooth",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc1_rectangular" },
			socket = "/cv_outputs/cv_out_osc1_rectangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc1_rectangular" },
			socket = "/audio_outputs/audio_out_osc1_rectangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc1_variable" },
			socket = "/cv_outputs/cv_out_osc1_variable",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc1_variable" },
			socket = "/audio_outputs/audio_out_osc1_variable",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc1_frequency" },
			socket = "/cv_inputs/cv_in_osc1_frequency",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc1_frequency" },
			socket = "/cv_inputs/cv_in_osc1_frequency",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc1_frequency" },
			socket = "/audio_inputs/audio_in_osc1_frequency",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc1_frequency_trim", hit_boundaries = { left=Q*2, top=Q*1, right=Q*3, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc1_frequency_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc1_linear_fm" },
			socket = "/cv_inputs/cv_in_osc1_linear_fm",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc1_linear_fm" },
			socket = "/cv_inputs/cv_in_osc1_linear_fm",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc1_linear_fm" },
			socket = "/audio_inputs/audio_in_osc1_linear_fm",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc1_linear_fm_trim", hit_boundaries = { left=Q*2, top=Q*2, right=Q*3, bottom=Q*1 } },
			value = "/custom_properties/audio_in_osc1_linear_fm_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc1_shape" },
			socket = "/cv_inputs/cv_in_osc1_shape",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc1_shape" },
			socket = "/cv_inputs/cv_in_osc1_shape",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc1_shape" },
			socket = "/audio_inputs/audio_in_osc1_shape",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc1_shape_trim", hit_boundaries = { left=Q*2, top=Q*1, right=Q*3, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc1_shape_trim",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc2_sine" },
			socket = "/cv_outputs/cv_out_osc2_sine",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc2_sine" },
			socket = "/audio_outputs/audio_out_osc2_sine",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc2_triangular" },
			socket = "/cv_outputs/cv_out_osc2_triangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc2_triangular" },
			socket = "/audio_outputs/audio_out_osc2_triangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc2_sawtooth" },
			socket = "/cv_outputs/cv_out_osc2_sawtooth",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc2_sawtooth" },
			socket = "/audio_outputs/audio_out_osc2_sawtooth",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc2_rectangular" },
			socket = "/cv_outputs/cv_out_osc2_rectangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc2_rectangular" },
			socket = "/audio_outputs/audio_out_osc2_rectangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc2_variable" },
			socket = "/cv_outputs/cv_out_osc2_variable",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc2_variable" },
			socket = "/audio_outputs/audio_out_osc2_variable",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc2_frequency" },
			socket = "/cv_inputs/cv_in_osc2_frequency",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc2_frequency" },
			socket = "/cv_inputs/cv_in_osc2_frequency",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc2_frequency" },
			socket = "/audio_inputs/audio_in_osc2_frequency",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc2_frequency_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc2_frequency_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc2_linear_fm" },
			socket = "/cv_inputs/cv_in_osc2_linear_fm",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc2_linear_fm" },
			socket = "/cv_inputs/cv_in_osc2_linear_fm",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc2_linear_fm" },
			socket = "/audio_inputs/audio_in_osc2_linear_fm",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc2_linear_fm_trim", hit_boundaries = { left=Q*3, top=Q*2, right=Q*2, bottom=Q*1 } },
			value = "/custom_properties/audio_in_osc2_linear_fm_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc2_shape" },
			socket = "/cv_inputs/cv_in_osc2_shape",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc2_shape" },
			socket = "/cv_inputs/cv_in_osc2_shape",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc2_shape" },
			socket = "/audio_inputs/audio_in_osc2_shape",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc2_shape_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc2_shape_trim",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc3_sine" },
			socket = "/cv_outputs/cv_out_osc3_sine",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc3_sine" },
			socket = "/audio_outputs/audio_out_osc3_sine",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc3_triangular" },
			socket = "/cv_outputs/cv_out_osc3_triangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc3_triangular" },
			socket = "/audio_outputs/audio_out_osc3_triangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc3_sawtooth" },
			socket = "/cv_outputs/cv_out_osc3_sawtooth",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc3_sawtooth" },
			socket = "/audio_outputs/audio_out_osc3_sawtooth",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc3_rectangular" },
			socket = "/cv_outputs/cv_out_osc3_rectangular",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc3_rectangular" },
			socket = "/audio_outputs/audio_out_osc3_rectangular",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_osc3_variable" },
			socket = "/cv_outputs/cv_out_osc3_variable",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_osc3_variable" },
			socket = "/audio_outputs/audio_out_osc3_variable",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc3_frequency" },
			socket = "/cv_inputs/cv_in_osc3_frequency",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc3_frequency" },
			socket = "/cv_inputs/cv_in_osc3_frequency",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc3_frequency" },
			socket = "/audio_inputs/audio_in_osc3_frequency",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc3_frequency_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc3_frequency_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc3_linear_fm" },
			socket = "/cv_inputs/cv_in_osc3_linear_fm",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc3_linear_fm" },
			socket = "/cv_inputs/cv_in_osc3_linear_fm",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc3_linear_fm" },
			socket = "/audio_inputs/audio_in_osc3_linear_fm",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc3_linear_fm_trim", hit_boundaries = { left=Q*3, top=Q*2, right=Q*2, bottom=Q*1 } },
			value = "/custom_properties/audio_in_osc3_linear_fm_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_osc3_shape" },
			socket = "/cv_inputs/cv_in_osc3_shape",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_osc3_shape" },
			socket = "/cv_inputs/cv_in_osc3_shape",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_osc3_shape" },
			socket = "/audio_inputs/audio_in_osc3_shape",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_osc3_shape_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_osc3_shape_trim",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_mixer_1" },
			socket = "/cv_outputs/cv_out_mixer_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_mixer_2" },
			socket = "/cv_outputs/cv_out_mixer_2",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_mixer_1" },
			socket = "/audio_outputs/audio_out_mixer_1",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_mixer_2" },
			socket = "/audio_outputs/audio_out_mixer_2",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_pink_noise" },
			socket = "/audio_outputs/audio_out_pink_noise",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_white_noise" },
			socket = "/audio_outputs/audio_out_white_noise",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_filter_1" },
			socket = "/audio_outputs/audio_out_filter_1",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_filter_2" },
			socket = "/audio_outputs/audio_out_filter_2",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_filter_frequency" },
			socket = "/cv_inputs/cv_in_filter_frequency",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_filter_frequency" },
			socket = "/cv_inputs/cv_in_filter_frequency",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_filter_frequency" },
			socket = "/audio_inputs/audio_in_filter_frequency",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_filter_frequency_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_filter_frequency_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_filter_resonance" },
			socket = "/cv_inputs/cv_in_filter_resonance",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_filter_resonance" },
			socket = "/cv_inputs/cv_in_filter_resonance",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_filter_resonance" },
			socket = "/audio_inputs/audio_in_filter_resonance",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_filter_resonance_trim", hit_boundaries = { left=Q*3, top=Q*2, right=Q*2, bottom=Q*1 } },
			value = "/custom_properties/audio_in_filter_resonance_trim",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_filter_signal_1" },
			socket = "/audio_inputs/audio_in_filter_signal_1",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_filter_signal_2" },
			socket = "/audio_inputs/audio_in_filter_signal_2",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_envelope_1" },
			socket = "/cv_outputs/cv_out_envelope_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_envelope_2" },
			socket = "/cv_outputs/cv_out_envelope_2",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_amp_1" },
			socket = "/cv_outputs/cv_out_amp_1",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_amp_1" },
			socket = "/audio_outputs/audio_out_amp_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_amp_2" },
			socket = "/cv_outputs/cv_out_amp_2",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_amp_2" },
			socket = "/audio_outputs/audio_out_amp_2",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_amp_control" },
			socket = "/cv_inputs/cv_in_amp_control",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_cv_in_amp_control_trim", hit_boundaries = { left=Q*2, top=Q*2, right=Q*3, bottom=Q*1 } },
			value = "/custom_properties/cv_in_amp_control_trim",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_amp_control" },
			socket = "/audio_inputs/audio_in_amp_control",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_amp_control_trim", hit_boundaries = { left=Q*3, top=Q*2, right=Q*2, bottom=Q*1 } },
			value = "/custom_properties/audio_in_amp_control_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_amp_pan" },
			socket = "/cv_inputs/cv_in_amp_pan",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_amp_pan" },
			socket = "/cv_inputs/cv_in_amp_pan",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_amp_pan" },
			socket = "/audio_inputs/audio_in_amp_pan",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_audio_in_amp_pan_trim", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/audio_in_amp_pan_trim",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_amp_signal_1" },
			socket = "/cv_inputs/cv_in_amp_signal_1",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_amp_signal_1" },
			socket = "/audio_inputs/audio_in_amp_signal_1",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_amp_signal_2" },
			socket = "/cv_inputs/cv_in_amp_signal_2",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_amp_signal_2" },
			socket = "/audio_inputs/audio_in_amp_signal_2",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_gate" },
			socket = "/cv_inputs/cv_in_gate",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_note" },
			socket = "/cv_inputs/cv_in_note",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_pw" },
			socket = "/cv_inputs/cv_in_pw",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_pw" },
			socket = "/cv_inputs/cv_in_pw",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_mw" },
			socket = "/cv_inputs/cv_in_mw",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_mw" },
			socket = "/cv_inputs/cv_in_mw",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_at" },
			socket = "/cv_inputs/cv_in_at",
		},
		jbox.cv_trim_knob{
			graphics = { node = "S_cv_trim_knob_cv_in_at" },
			socket = "/cv_inputs/cv_in_at",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_sust" },
			socket = "/cv_inputs/cv_in_sust",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_1" },
			socket = "/cv_inputs/cv_in_general_1",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_2" },
			socket = "/cv_inputs/cv_in_general_2",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_3" },
			socket = "/cv_inputs/cv_in_general_3",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_4" },
			socket = "/cv_inputs/cv_in_general_4",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_5" },
			socket = "/cv_inputs/cv_in_general_5",
		},
		jbox.cv_input_socket{
			graphics = { node = "S_cv_input_socket_cv_in_general_6" },
			socket = "/cv_inputs/cv_in_general_6",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_1" },
			socket = "/audio_inputs/audio_in_general_1",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_2" },
			socket = "/audio_inputs/audio_in_general_2",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_3" },
			socket = "/audio_inputs/audio_in_general_3",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_4" },
			socket = "/audio_inputs/audio_in_general_4",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_5" },
			socket = "/audio_inputs/audio_in_general_5",
		},
		jbox.audio_input_socket{
			graphics = { node = "S_audio_input_socket_audio_in_general_6" },
			socket = "/audio_inputs/audio_in_general_6",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_mod_bus_1" },
			socket = "/cv_outputs/cv_out_mod_bus_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_mod_bus_2" },
			socket = "/cv_outputs/cv_out_mod_bus_2",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_mod_bus_1" },
			socket = "/audio_outputs/audio_out_mod_bus_1",
		},
		jbox.audio_output_socket{
			graphics = { node = "S_audio_output_socket_audio_out_mod_bus_2" },
			socket = "/audio_outputs/audio_out_mod_bus_2",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_sine" },
			socket = "/cv_outputs/cv_out_lfo_1_sine",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_tri" },
			socket = "/cv_outputs/cv_out_lfo_1_tri",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_ramp" },
			socket = "/cv_outputs/cv_out_lfo_1_ramp",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_saw" },
			socket = "/cv_outputs/cv_out_lfo_1_saw",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_sqr" },
			socket = "/cv_outputs/cv_out_lfo_1_sqr",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_sh_1" },
			socket = "/cv_outputs/cv_out_lfo_1_sh_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_1_sh_2" },
			socket = "/cv_outputs/cv_out_lfo_1_sh_2",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_sine" },
			socket = "/cv_outputs/cv_out_lfo_2_sine",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_tri" },
			socket = "/cv_outputs/cv_out_lfo_2_tri",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_ramp" },
			socket = "/cv_outputs/cv_out_lfo_2_ramp",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_saw" },
			socket = "/cv_outputs/cv_out_lfo_2_saw",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_sqr" },
			socket = "/cv_outputs/cv_out_lfo_2_sqr",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_sh_1" },
			socket = "/cv_outputs/cv_out_lfo_2_sh_1",
		},
		jbox.cv_output_socket{
			graphics = { node = "S_cv_output_socket_cv_out_lfo_2_sh_2" },
			socket = "/cv_outputs/cv_out_lfo_2_sh_2",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc1_tracking", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/osc1_tracking",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc2_tracking", hit_boundaries = { left=Q*2, top=Q*1, right=Q*3, bottom=Q*2 } },
			value = "/custom_properties/osc2_tracking",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc3_tracking", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/osc3_tracking",
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_drive_cpu", hit_boundaries = { left=Q*2, top=Q*2, right=Q*2, bottom=Q*7 } },
			value = "/custom_properties/drive_cpu",
			handle_size = 0,
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_osc_cpu", hit_boundaries = { left=Q*1, top=Q*2, right=Q*1, bottom=Q*7 } },
			value = "/custom_properties/osc_cpu",
			handle_size = 0,
		},
		jbox.sequence_fader{
			graphics = { node = "S_sequence_fader_osc_mode", hit_boundaries = { left=Q*2, top=Q*2, right=Q*2, bottom=Q*7 } },
			value = "/custom_properties/osc_mode",
			handle_size = 0,
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc_jitter", hit_boundaries = { left=Q*2, top=Q*1, right=Q*3, bottom=Q*2 } },
			value = "/custom_properties/osc_jitter",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_osc_drift", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/osc_drift",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_filters_drive", hit_boundaries = { left=Q*2, top=Q*1, right=Q*3, bottom=Q*2 } },
			value = "/custom_properties/filters_drive",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_filters_compensation", hit_boundaries = { left=Q*3, top=Q*1, right=Q*2, bottom=Q*2 } },
			value = "/custom_properties/filters_compensation",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_mixer_drive_mode", hit_boundaries = { left=Q*2, top=Q*2, right=Q*3, bottom=Q*1 } },
			value = "/custom_properties/mixer_drive_mode",
		},
		jbox.analog_knob{
			graphics = { node = "S_analog_knob_amp_drive_mode", hit_boundaries = { left=Q*2, top=Q*2, right=Q*3, bottom=Q*1 } },
			value = "/custom_properties/amp_drive_mode",
		},
	},
}

folded_back = jbox.panel{
	graphics = { node = "S_backdrop" },
	cable_origin = { node = "S_cable_origin" },
	widgets = {
		jbox.device_name{
			graphics = { node = "S_device_name" },
		},
	},
}

