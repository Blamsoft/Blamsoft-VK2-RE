format_version = "1.0"
Q=5

front = {
	S_backdrop = {{path="Reason_GUI_front_root_Panel"}},
	{
		panel_mod_lfo = {
			offset = {1936, 2438},
			{ path = "Panel_Mod_LFO" }
		},

		-- Chorus
		panel_chorus = {
			offset = {1936, 2438},
			{ path = "Panel_Chorus" }
		},
		S_analog_knob_chorus_delay = {
			offset = {1936+432,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_chorus_rate = {
			offset = {1936+700,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_chorus_depth = {
			offset = {1936+432,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_chorus_feedback = {
			offset = {1936+700,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_chorus_mix = {
			offset = {1936+990,2438+256},
			{path="Panel_Large_Knob", frames = 63},
		},

		-- Phaser
		panel_phaser = {
			offset = {1936, 2438},
			{ path = "Panel_Phaser" }
		},
		S_analog_knob_phaser_notches = {
			offset = {1936+432,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_width = {
			offset = {1936+432+1*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_frequency = {
			offset = {1936+432+2*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_mod_amt = {
			offset = {1936+432+3*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_feedback = {
			offset = {1936+432,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_rate = {
			offset = {1936+432+1*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_offset = {
			offset = {1936+432+2*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_phaser_mix = {
			offset = {1936+432+3*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},

		-- Distortion
		panel_distortion = {
			offset = {1936, 2438},
			{ path = "Panel_Distortion" }
		},
		S_analog_knob_distortion_drive = {
			offset = {1936+445,2438+266},
			{path="Panel_Large_Knob", frames = 63},
		},
		S_analog_knob_distortion_high_cut = {
			offset = {1936+520+1*260,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_distortion_type = {
			offset = {1936+520+2*272,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_distortion_low_cut = {
			offset = {1936+520+1*260,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_distortion_level = {
			offset = {1936+520+2*272,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_distortion_mix = {
			offset = {1936+560+3*267,2438+266},
			{path="Panel_Large_Knob", frames = 63},
		},

		-- Delay
		panel_delay = {
			offset = {1936, 2438},
			{ path = "Panel_Delay" }
		},
		S_analog_knob_delay_mode = {
			offset = {1936+432,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_time = {
			offset = {1936+432+1*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_tone = {
			offset = {1936+432+2*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_drive = {
			offset = {1936+432+3*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_feedback = {
			offset = {1936+432,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_mod_amt = {
			offset = {1936+432+1*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_mod_rate = {
			offset = {1936+432+2*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_delay_mix = {
			offset = {1936+432+3*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},

		-- Reverb
		panel_reverb = {
			offset = {1936, 2438},
			{ path = "Panel_Reverb" }
		},
		S_analog_knob_reverb_low_time = {
			offset = {1936+432,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_mid_time = {
			offset = {1936+432+1*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_crossover = {
			offset = {1936+432+2*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_damping = {
			offset = {1936+432+3*267,520*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_delay = {
			offset = {1936+432,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_mod_amt = {
			offset = {1936+432+1*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_mod_rate = {
			offset = {1936+432+2*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},
		S_analog_knob_reverb_mix = {
			offset = {1936+432+3*267,575*Q},
			{path="Panel_Small_Knob", frames = 63},
		},

		-- Panel effects display
		panel_effects_display = {
			offset = {1936+60, 2438+120},
			{ path = "Panel_Effects_Display" }
		},

		-- Panel selection
		panel_selection_button_bg = {
			offset = {3450, 2450},
			{ path = "Panel_Selection_Button" }
		},
		panel_selection_button = {
			offset = {3450, 2450},
			{ path = "Panel_Selection_Button" }
		},

		S_device_name = {
			offset = {14*Q,317*Q},
			{path="TapeVert"},
		},
		S_patch_browse_group = {
			offset = {484*Q,409*Q},
			{path="PatchBrowseGroup"},
		},
		S_patch_name = {
			offset = {550*Q,412*Q},
			{path="142x14_5x5"},
		},
		S_analog_knob_osc1_range_osc1_sync_time_osc1_low_octave_osc1_semi_osc1_semi_osc1_semi_osc1_semi_osc1_semi_osc1_semi = {
			offset = {50*Q,46*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Semitones", frames = 63},
		},
		S_zero_snap_knob_osc1_range_osc1_sync_fine_osc1_low_semitones_osc1_fine_osc1_fine_osc1_fine_osc1_fine_osc1_fine_osc1_fine = {
			offset = {50*Q,128*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Fine", frames = 63},
		},
		S_analog_knob_osc1_range = {
			offset = {50*Q,211*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Range", frames = 63},
		},
		S_analog_knob_osc1_shape = {
			offset = {80*Q,274*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Shape", frames = 63},
		},
		S_zero_snap_knob_osc1_frequency_mod_1_amount = {
			offset = {35*Q,330*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Frequency_Mod_1_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc1_frequency_mod_1_selection = {
			offset = {64*Q,335*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc1_frequency_mod_2_amount = {
			offset = {35*Q,369*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Frequency_Mod_2_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc1_frequency_mod_2_selection = {
			offset = {64*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc1_linear_fm_mod_amount = {
			offset = {35*Q,408*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Linear_FM_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc1_linear_fm_mod_selection = {
			offset = {64*Q,412*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_osc1_shape_mod_amount = {
			offset = {35*Q,447*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Shape_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc1_shape_mod_selection = {
			offset = {64*Q,451*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_osc2_range_osc2_sync_time_osc2_low_octave_osc2_semi_osc2_semi_osc2_semi_osc2_semi_osc2_semi_osc2_semi = {
			offset = {137*Q,46*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Semitones", frames = 63},
		},
		S_zero_snap_knob_osc2_range_osc2_sync_fine_osc2_low_semitones_osc2_fine_osc2_fine_osc2_fine_osc2_fine_osc2_fine_osc2_fine = {
			offset = {137*Q,128*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Fine", frames = 63},
		},
		S_analog_knob_osc2_range = {
			offset = {137*Q,211*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Range", frames = 63},
		},
		S_sequence_fader_osc2_hard_sync = {
			offset = {132*Q,271*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Sync", frames = 3},
		},
		S_analog_knob_osc2_shape = {
			offset = {166*Q,274*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Shape", frames = 63},
		},
		S_zero_snap_knob_osc2_frequency_mod_1_amount = {
			offset = {122*Q,330*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Frequency_Mod_1_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc2_frequency_mod_1_selection = {
			offset = {150*Q,335*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc2_frequency_mod_2_amount = {
			offset = {122*Q,369*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Frequency_Mod_2_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc2_frequency_mod_2_selection = {
			offset = {150*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc2_linear_fm_mod_amount = {
			offset = {122*Q,408*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Linear_FM_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc2_linear_fm_mod_selection = {
			offset = {150*Q,412*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_osc2_shape_mod_amount = {
			offset = {122*Q,447*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Shape_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc2_shape_mod_selection = {
			offset = {150*Q,451*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_osc3_range_osc3_sync_time_osc3_low_octave_osc3_semi_osc3_semi_osc3_semi_osc3_semi_osc3_semi_osc3_semi = {
			offset = {223*Q,46*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Semitones", frames = 63},
		},
		S_zero_snap_knob_osc3_range_osc3_sync_fine_osc3_low_semitones_osc3_fine_osc3_fine_osc3_fine_osc3_fine_osc3_fine_osc3_fine = {
			offset = {223*Q,128*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Fine", frames = 63},
		},
		S_analog_knob_osc3_range = {
			offset = {223*Q,211*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Range", frames = 63},
		},
		S_sequence_fader_osc3_hard_sync = {
			offset = {218*Q,271*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_2_Sync", frames = 3},
		},
		S_analog_knob_osc3_shape = {
			offset = {252*Q,274*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_1_Shape", frames = 63},
		},
		S_zero_snap_knob_osc3_frequency_mod_1_amount = {
			offset = {208*Q,330*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_3_Frequency_Mod_1_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc3_frequency_mod_1_selection = {
			offset = {236*Q,335*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc3_frequency_mod_2_amount = {
			offset = {208*Q,369*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_3_Frequency_Mod_2_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc3_frequency_mod_2_selection = {
			offset = {236*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_osc3_linear_fm_mod_amount = {
			offset = {208*Q,408*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_3_Linear_FM_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc3_linear_fm_mod_selection = {
			offset = {236*Q,412*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_osc3_shape_mod_amount = {
			offset = {208*Q,447*Q},
			{path="Reason_GUI_front_root_gui_Oscillator_3_Shape_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_osc3_shape_mod_selection = {
			offset = {236*Q,451*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_mix1_amount = {
			offset = {315*Q,35*Q},
			{path="Reason_GUI_front_root_gui_Mixer_Mix_1_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_stereo_mix1_selection = {
			offset = {311*Q,82*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_mix2_amount = {
			offset = {315*Q,113*Q},
			{path="Reason_GUI_front_root_gui_Mixer_Mix_1_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_stereo_mix2_selection = {
			offset = {311*Q,160*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_mix3_amount = {
			offset = {315*Q,190*Q},
			{path="Reason_GUI_front_root_gui_Mixer_Mix_1_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_stereo_mix3_selection = {
			offset = {311*Q,238*Q},
			{path="47x13_5x5"},
		},
		S_analog_knob_mix4_amount = {
			offset = {315*Q,268*Q},
			{path="Reason_GUI_front_root_gui_Mixer_Mix_1_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_stereo_mix4_selection = {
			offset = {311*Q,315*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_mixer_drive = {
			offset = {315*Q,423*Q},
			{path="Reason_GUI_front_root_gui_Mixer_Drive", frames = 63},
		},
		S_analog_knob_filters_frequency = {
			offset = {394*Q,41*Q},
			{path="Reason_GUI_front_root_gui_Filters_Frequency", frames = 63},
		},
		S_analog_knob_filters_resonance = {
			offset = {401*Q,119*Q},
			{path="Reason_GUI_front_root_gui_Filters_Resonance", frames = 63},
		},
		S_zero_snap_knob_filters_mode_filters_spacing_filters_bandwidth_filters_crossfade = {
			offset = {401*Q,184*Q},
			{path="Reason_GUI_front_root_gui_Filters_Modifier", frames = 63},
		},
		S_custom_display_display_filters_lp_poles_filters_lp_poles = {
			offset = {391*Q,248*Q},
			{path="23x13_5x5"},
		},
		S_custom_display_display_filters_hp_poles_filters_hp_poles = {
			offset = {426*Q,248*Q},
			{path="23x13_5x5"},
		},
		S_sequence_fader_filters_mode = {
			offset = {390*Q,274*Q},
			{path="Reason_GUI_front_root_gui_Filters_Mode", frames = 3},
		},
		S_sequence_fader_filters_algorithm = {
			offset = {430*Q,274*Q},
			{path="Reason_GUI_front_root_gui_Filters_Algorithm", frames = 3},
		},
		S_zero_snap_knob_filters_frequency_mod_1_amount = {
			offset = {380*Q,330*Q},
			{path="Reason_GUI_front_root_gui_Filters_Frequency_Mod_1_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_filters_frequency_mod_1_selection = {
			offset = {408*Q,335*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_filters_frequency_mod_2_amount = {
			offset = {380*Q,369*Q},
			{path="Reason_GUI_front_root_gui_Filters_Frequency_Mod_2_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_filters_frequency_mod_2_selection = {
			offset = {408*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_filters_frequency_mod_3_amount = {
			offset = {380*Q,408*Q},
			{path="Reason_GUI_front_root_gui_Filters_Frequency_Mod_3_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_filters_frequency_mod_3_selection = {
			offset = {408*Q,412*Q},
			{path="47x14_5x5"},
		},
		S_custom_display_display_vk2_popup_button_stereo_filters_signal_mod_selection = {
			offset = {408*Q,451*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_env1_attack = {
			offset = {487*Q,44*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Attack", frames = 63},
		},
		S_analog_knob_env1_decay = {
			offset = {487*Q,112*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Decay", frames = 63},
		},
		S_analog_knob_env1_sustain = {
			offset = {487*Q,180*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Sustain", frames = 63},
		},
		S_analog_knob_env1_release = {
			offset = {487*Q,249*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Release", frames = 63},
		},
		S_zero_snap_knob_env1_velocity_sensitivity = {
			offset = {469*Q,312*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Velocity", frames = 63},
		},
		S_zero_snap_knob_env1_curve = {
			offset = {510*Q,312*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Curve", frames = 63},
		},
		S_custom_display_display_env1_mode_selection_env1_mode_selection = {
			offset = {482*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_analog_knob_env2_attack = {
			offset = {573*Q,44*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Attack", frames = 63},
		},
		S_analog_knob_env2_decay = {
			offset = {573*Q,112*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Decay", frames = 63},
		},
		S_analog_knob_env2_sustain = {
			offset = {573*Q,180*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Sustain", frames = 63},
		},
		S_analog_knob_env2_release = {
			offset = {573*Q,249*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Release", frames = 63},
		},
		S_zero_snap_knob_env2_velocity_sensitivity = {
			offset = {555*Q,312*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Velocity", frames = 63},
		},
		S_zero_snap_knob_env2_curve = {
			offset = {596*Q,312*Q},
			{path="Reason_GUI_front_root_gui_Envelope_1_Curve", frames = 63},
		},
		S_custom_display_display_env2_mode_selection_env2_mode_selection = {
			offset = {568*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_analog_knob_amp_level_mode_amp_level_lin_amp_level_db = {
			offset = {652*Q,41*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Level", frames = 63},
		},
		S_sequence_fader_amp_level_mode = {
			offset = {668*Q,118*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Level_Mode", frames = 2},
		},
		S_analog_knob_amp_drive = {
			offset = {658*Q,180*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Drive", frames = 63},
		},
		S_zero_snap_knob_amp_control_mod_1_amount = {
			offset = {637*Q,253*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Control_Mod_1_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_amp_control_mod_1_selection = {
			offset = {666*Q,257*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_amp_control_mod_2_amount = {
			offset = {637*Q,291*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Control_Mod_2_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_amp_control_mod_2_selection = {
			offset = {666*Q,296*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_amp_pan_mod_amount = {
			offset = {637*Q,330*Q},
			{path="Reason_GUI_front_root_gui_Amplifier_Pan_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_amp_pan_mod_selection = {
			offset = {666*Q,335*Q},
			{path="47x13_5x5"},
		},
		S_custom_display_display_vk2_popup_button_stereo_amp_signal_mod_selection = {
			offset = {666*Q,374*Q},
			{path="47x13_5x5"},
		},
		S_sequence_meter_note_on = {
			offset = {52*Q,491*Q},
			{path="Reason_GUI_front_root_gui_Performance_Note_On_LED", frames = 11},
		},
		S_pitch_wheel_pitch_bend = {
			offset = {44*Q,515*Q},
			{path="Reason_GUI_front_root_gui_Performance_Pitch_Wheel", frames = 64},
		},
		S_analog_knob_mod_wheel = {
			offset = {84*Q,515*Q},
			{path="Reason_GUI_front_root_gui_Performance_Mod_Wheel", frames = 64},
		},
		S_custom_display_display_bend_range_bend_range = {
			offset = {137*Q,526*Q},
			{path="23x13_5x5"},
		},
		S_zero_snap_knob_pitch_mod_amount = {
			offset = {186*Q,521*Q},
			{path="Reason_GUI_front_root_gui_Performance_Pitch_Mod_Amount", frames = 64},
		},
		S_custom_display_display_vk2_popup_button_pitch_mod_selection = {
			offset = {214*Q,526*Q},
			{path="47x13_5x5"},
		},
		S_custom_display_display_polyphony_polyphony = {
			offset = {125*Q,566*Q},
			{path="47x14_5x5"},
		},
		S_custom_display_display_keyboard_mode_keyboard_mode = {
			offset = {214*Q,566*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_glide_amount = {
			offset = {289*Q,575*Q},
			{path="Reason_GUI_front_root_gui_Performance_Glide_Amount", frames = 63},
		},
		S_analog_knob_unison_density = {
			offset = {289*Q,520*Q},
			{path="Reason_GUI_front_root_gui_Unison_Density", frames = 63},
		},
		S_analog_knob_unison_detune = {
			offset = {342*Q,520*Q},
			{path="Reason_GUI_front_root_gui_Unison_Detune", frames = 63},
		},
		S_analog_knob_unison_spread = {
			offset = {342*Q,575*Q},
			{path="Reason_GUI_front_root_gui_Unison_Spread", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_modbus1_source_selection = {
			offset = {400*Q,525*Q},
			{path="47x13_5x5"},
		},
		S_zero_snap_knob_modbus1_scale_amount = {
			offset = {459*Q,512*Q},
			{path="Reason_GUI_front_root_gui_Modulation_Buses_Scale_1_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_modbus1_scale_selection = {
			offset = {509*Q,525*Q},
			{path="47x13_5x5"},
		},
		S_custom_display_display_vk2_popup_button_modbus2_source_selection = {
			offset = {400*Q,582*Q},
			{path="47x14_5x5"},
		},
		S_zero_snap_knob_modbus2_scale_amount = {
			offset = {459*Q,570*Q},
			{path="Reason_GUI_front_root_gui_Modulation_Buses_Scale_2_Amount", frames = 63},
		},
		S_custom_display_display_vk2_popup_button_modbus2_scale_selection = {
			offset = {509*Q,582*Q},
			{path="47x14_5x5"},
		},
		S_analog_knob_lfo1_mode_lfo1_rate_lfo1_rate_lfo1_rate_lfo1_sync_time = {
			offset = {580*Q,515*Q},
			{path="Reason_GUI_front_root_gui_LFOs_Rate_1", frames = 63},
		},
		S_custom_display_display_lfo1_mode_lfo1_mode = {
			offset = {631*Q,525*Q},
			{path="47x13_5x5"},
		},
		S_sequence_meter_lfo1_lamp = {
			offset = {692*Q,526*Q},
			{path="Reason_GUI_front_root_gui_LFOs_Lamp_1", frames = 11},
		},
		S_analog_knob_lfo2_mode_lfo2_rate_lfo2_rate_lfo2_rate_lfo2_sync_time = {
			offset = {578*Q,573*Q},
			{path="Reason_GUI_front_root_gui_LFOs_Rate_2", frames = 63},
		},
		S_custom_display_display_lfo2_mode_lfo2_mode = {
			offset = {631*Q,582*Q},
			{path="47x14_5x5"},
		},
		S_sequence_meter_lfo2_lamp = {
			offset = {692*Q,582*Q},
			{path="Reason_GUI_front_root_gui_LFOs_Lamp_2", frames = 11},
		},
	},
}

folded_front = {
	S_backdrop = {{path="Reason_GUI_front_folded_root_Panel"}},
	{
		S_device_name = {
			offset = {144*Q,8*Q},
			{path="TapeHorz"},
		},
		S_sequence_meter_note_on = {
			offset = {238*Q,9*Q},
			{path="Reason_GUI_front_folded_root_Note_On_LED", frames = 11},
		},
		S_patch_browse_group = {
			offset = {270*Q,4*Q},
			{path="PatchBrowseGroup"},
		},
		S_patch_name = {
			offset = {336*Q,5*Q},
			{path="141x20_5x5"},
		},
	},
}

back = {
	S_backdrop = {{path="Reason_GUI_back_root_Panel"}},
	{
		S_device_name = {
			offset = {50*Q,340*Q},
			{path="TapeVert"},
		},
		S_placeholder = {
			offset = {627*Q,506*Q},
			{path="Placeholder"},
		},
		S_cv_output_socket_cv_out_osc1_sine = {
			offset = {74*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc1_sine = {
			offset = {91*Q,53*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc1_triangular = {
			offset = {74*Q,79*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc1_triangular = {
			offset = {91*Q,77*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc1_sawtooth = {
			offset = {74*Q,104*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc1_sawtooth = {
			offset = {91*Q,102*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc1_rectangular = {
			offset = {74*Q,128*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc1_rectangular = {
			offset = {91*Q,127*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc1_variable = {
			offset = {74*Q,153*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc1_variable = {
			offset = {91*Q,152*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_osc1_frequency = {
			offset = {78*Q,218*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc1_frequency = {
			offset = {74*Q,243*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc1_frequency = {
			offset = {106*Q,217*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc1_frequency_trim = {
			offset = {102*Q,242*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_1_Audio_In_Frequency_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc1_linear_fm = {
			offset = {78*Q,296*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc1_linear_fm = {
			offset = {74*Q,321*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc1_linear_fm = {
			offset = {106*Q,295*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc1_linear_fm_trim = {
			offset = {102*Q,319*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_1_Audio_In_Linear_FM_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc1_shape = {
			offset = {78*Q,374*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc1_shape = {
			offset = {74*Q,398*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc1_shape = {
			offset = {106*Q,372*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc1_shape_trim = {
			offset = {102*Q,397*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_1_Audio_In_Shape_Trim", frames = 64},
		},
		S_cv_output_socket_cv_out_osc2_sine = {
			offset = {153*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc2_sine = {
			offset = {170*Q,53*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc2_triangular = {
			offset = {153*Q,79*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc2_triangular = {
			offset = {170*Q,77*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc2_sawtooth = {
			offset = {153*Q,104*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc2_sawtooth = {
			offset = {170*Q,102*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc2_rectangular = {
			offset = {153*Q,128*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc2_rectangular = {
			offset = {170*Q,127*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc2_variable = {
			offset = {153*Q,153*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc2_variable = {
			offset = {170*Q,152*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_osc2_frequency = {
			offset = {158*Q,218*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc2_frequency = {
			offset = {154*Q,243*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc2_frequency = {
			offset = {186*Q,217*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc2_frequency_trim = {
			offset = {181*Q,242*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_2_Audio_In_Frequency_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc2_linear_fm = {
			offset = {158*Q,296*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc2_linear_fm = {
			offset = {154*Q,321*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc2_linear_fm = {
			offset = {186*Q,295*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc2_linear_fm_trim = {
			offset = {181*Q,319*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_2_Audio_In_Linear_FM_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc2_shape = {
			offset = {158*Q,374*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc2_shape = {
			offset = {154*Q,398*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc2_shape = {
			offset = {186*Q,372*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc2_shape_trim = {
			offset = {181*Q,397*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_2_Audio_In_Shape_Trim", frames = 64},
		},
		S_cv_output_socket_cv_out_osc3_sine = {
			offset = {231*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc3_sine = {
			offset = {248*Q,53*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc3_triangular = {
			offset = {231*Q,79*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc3_triangular = {
			offset = {248*Q,77*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc3_sawtooth = {
			offset = {231*Q,104*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc3_sawtooth = {
			offset = {248*Q,102*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc3_rectangular = {
			offset = {231*Q,128*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc3_rectangular = {
			offset = {248*Q,127*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_osc3_variable = {
			offset = {231*Q,153*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_osc3_variable = {
			offset = {248*Q,152*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_osc3_frequency = {
			offset = {236*Q,218*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc3_frequency = {
			offset = {232*Q,243*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc3_frequency = {
			offset = {264*Q,217*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc3_frequency_trim = {
			offset = {259*Q,242*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_3_Audio_In_Frequency_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc3_linear_fm = {
			offset = {236*Q,296*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc3_linear_fm = {
			offset = {232*Q,321*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc3_linear_fm = {
			offset = {264*Q,295*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc3_linear_fm_trim = {
			offset = {259*Q,319*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_3_Audio_In_Linear_FM_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_osc3_shape = {
			offset = {236*Q,374*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_osc3_shape = {
			offset = {232*Q,398*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_osc3_shape = {
			offset = {264*Q,372*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_osc3_shape_trim = {
			offset = {259*Q,397*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Oscillator_3_Audio_In_Shape_Trim", frames = 64},
		},
		S_cv_output_socket_cv_out_mixer_1 = {
			offset = {316*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_mixer_2 = {
			offset = {347*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_mixer_1 = {
			offset = {314*Q,74*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_mixer_2 = {
			offset = {345*Q,74*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_pink_noise = {
			offset = {329*Q,298*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_white_noise = {
			offset = {329*Q,343*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_filter_1 = {
			offset = {392*Q,53*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_filter_2 = {
			offset = {423*Q,53*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_filter_frequency = {
			offset = {394*Q,135*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_filter_frequency = {
			offset = {390*Q,159*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_filter_frequency = {
			offset = {422*Q,133*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_filter_frequency_trim = {
			offset = {417*Q,158*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Filter_Audio_In_Frequency_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_filter_resonance = {
			offset = {394*Q,212*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_filter_resonance = {
			offset = {390*Q,237*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_filter_resonance = {
			offset = {422*Q,211*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_filter_resonance_trim = {
			offset = {417*Q,235*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Filter_Audio_In_Resonance_Trim", frames = 64},
		},
		S_audio_input_socket_audio_in_filter_signal_1 = {
			offset = {391*Q,289*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_filter_signal_2 = {
			offset = {422*Q,289*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_envelope_1 = {
			offset = {489*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_envelope_2 = {
			offset = {569*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_amp_1 = {
			offset = {631*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_amp_1 = {
			offset = {629*Q,74*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_amp_2 = {
			offset = {663*Q,54*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_amp_2 = {
			offset = {661*Q,74*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_amp_control = {
			offset = {632*Q,209*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_analog_knob_cv_in_amp_control_trim = {
			offset = {626*Q,232*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Amp_CV_In_Control_Trim", frames = 64},
		},
		S_audio_input_socket_audio_in_amp_control = {
			offset = {660*Q,208*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_amp_control_trim = {
			offset = {655*Q,232*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Amp_Audio_In_Control_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_amp_pan = {
			offset = {632*Q,287*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_amp_pan = {
			offset = {628*Q,311*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_audio_input_socket_audio_in_amp_pan = {
			offset = {660*Q,285*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_analog_knob_audio_in_amp_pan_trim = {
			offset = {655*Q,310*Q},
			{path="Reason_GUI_back_root_gui_In_Sockets_Amp_Audio_In_Pan_Trim", frames = 64},
		},
		S_cv_input_socket_cv_in_amp_signal_1 = {
			offset = {631*Q,364*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_input_socket_audio_in_amp_signal_1 = {
			offset = {629*Q,388*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_amp_signal_2 = {
			offset = {663*Q,364*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_input_socket_audio_in_amp_signal_2 = {
			offset = {661*Q,388*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_input_socket_cv_in_gate = {
			offset = {80*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_note = {
			offset = {111*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_pw = {
			offset = {142*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_pw = {
			offset = {138*Q,557*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_cv_input_socket_cv_in_mw = {
			offset = {174*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_mw = {
			offset = {170*Q,557*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_cv_input_socket_cv_in_at = {
			offset = {205*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_trim_knob_cv_in_at = {
			offset = {201*Q,557*Q},
			{path="SharedKnob01", frames = 64},
		},
		S_cv_input_socket_cv_in_sust = {
			offset = {236*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_1 = {
			offset = {290*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_2 = {
			offset = {321*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_3 = {
			offset = {353*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_4 = {
			offset = {384*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_5 = {
			offset = {415*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_input_socket_cv_in_general_6 = {
			offset = {446*Q,535*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_1 = {
			offset = {288*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_2 = {
			offset = {319*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_3 = {
			offset = {351*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_4 = {
			offset = {382*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_5 = {
			offset = {413*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_input_socket_audio_in_general_6 = {
			offset = {444*Q,559*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_mod_bus_1 = {
			offset = {528*Q,532*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_mod_bus_2 = {
			offset = {528*Q,579*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_audio_output_socket_audio_out_mod_bus_1 = {
			offset = {555*Q,531*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_audio_output_socket_audio_out_mod_bus_2 = {
			offset = {555*Q,577*Q},
			{path="SharedAudioJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_sine = {
			offset = {489*Q,104*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_tri = {
			offset = {489*Q,128*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_ramp = {
			offset = {489*Q,153*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_saw = {
			offset = {489*Q,178*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_sqr = {
			offset = {489*Q,203*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_sh_1 = {
			offset = {489*Q,228*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_1_sh_2 = {
			offset = {489*Q,253*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_sine = {
			offset = {569*Q,104*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_tri = {
			offset = {569*Q,128*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_ramp = {
			offset = {569*Q,153*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_saw = {
			offset = {569*Q,178*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_sqr = {
			offset = {569*Q,203*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_sh_1 = {
			offset = {569*Q,228*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_cv_output_socket_cv_out_lfo_2_sh_2 = {
			offset = {569*Q,253*Q},
			{path="SharedCVJack", frames = 3},
		},
		S_analog_knob_osc1_tracking = {
			offset = {88*Q,445*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillator_1_Tracking", frames = 64},
		},
		S_analog_knob_osc2_tracking = {
			offset = {168*Q,445*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillator_2_Tracking", frames = 64},
		},
		S_analog_knob_osc3_tracking = {
			offset = {245*Q,445*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillator_3_Tracking", frames = 64},
		},
		S_sequence_fader_drive_cpu = {
			offset = {328*Q,409*Q},
			{path="Reason_GUI_back_root_gui_Settings_Drive_CPU", frames = 3},
		},
		S_sequence_fader_osc_cpu = {
			offset = {412*Q,409*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillators_OSC_CPU", frames = 3},
		},
		S_sequence_fader_osc_mode = {
			offset = {460*Q,409*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillators_OSC_Mode", frames = 3},
		},
		S_analog_knob_osc_jitter = {
			offset = {507*Q,408*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillators_OSC_Jitter", frames = 64},
		},
		S_analog_knob_osc_drift = {
			offset = {555*Q,408*Q},
			{path="Reason_GUI_back_root_gui_Settings_Oscillators_OSC_Drift", frames = 64},
		},
		S_analog_knob_filters_drive = {
			offset = {387*Q,338*Q},
			{path="Reason_GUI_back_root_gui_Settings_Filter_Drive", frames = 64},
		},
		S_analog_knob_filters_compensation = {
			offset = {419*Q,338*Q},
			{path="Reason_GUI_back_root_gui_Settings_Filter_Compensation", frames = 64},
		},
		S_analog_knob_mixer_drive_mode = {
			offset = {325*Q,131*Q},
			{path="Reason_GUI_back_root_gui_Settings_Mixer_Drive_Mode", frames = 64},
		},
		S_analog_knob_amp_drive_mode = {
			offset = {641*Q,131*Q},
			{path="Reason_GUI_back_root_gui_Settings_Amp_Drive_Mode", frames = 64},
		},
	},
}

folded_back = {
	S_backdrop = {{path="Reason_GUI_back_folded_root_Panel"}},
	S_cable_origin = {offset={1885,75}},
	{
		S_device_name = {
			offset = {452*Q,8*Q},
			{path="TapeHorz"},
		},
	},
}

