-- VK-2 GUI Script
-- Copyright 2017 Blamsoft, Inc.
format_version = "2.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/gui/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/gui/Patch_Display",
				boundaries={left=-45, right=45, bottom=-4, top=4}
			},
			text_style = "Small LCD font",
			fg_color = {0.9*255, 0.9*50, 0.9*25, 255},
			loader_alt_color = {0,0,0},
			center = true,
		},
		--jbox.number{
			-- value = "/custom_properties/panel_selection",
			-- ui_name = "Panel Selection"
			-- short_ui_name = "Panel"
			-- shortest_ui_name = "PSel"
			-- default = 0
			-- ui_selector_text = "     Mod Busses / LFOs"
			-- ui_selector_text = "     Chorus"
			-- ui_selector_text = "     Phaser"
			-- ui_selector_text = "     Distortion"
			-- ui_selector_text = "     Delay"
			-- ui_selector_text = "     Reverb"
			-- midi_cc = remote_only
		--},
		-- Oscillator 1
		-- ui_group = "Oscillator 1"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Semitones",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc1_range",
			values={
				"/custom_properties/osc1_sync_time",
				-- ui_name = "OSC 1 Sync Time"
				-- short_ui_name = "1 Sync T"
				-- shortest_ui_name = "1ST"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 14
				"/custom_properties/osc1_low_octave",
				-- ui_name = "OSC 1 Low Coarse"
				-- short_ui_name = "1 Low O"
				-- shortest_ui_name = "1LO"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
				-- units = "octaves"
				"/custom_properties/osc1_semi",
				-- ui_name = "OSC 1 Coarse"
				-- short_ui_name = "1 Semi"
				-- shortest_ui_name = "1Sem"
				-- min = -7
				-- max = 7
				-- default = 0
				-- stepped = true
				-- units = "semitones"
				"/custom_properties/osc1_semi",
				"/custom_properties/osc1_semi",
				"/custom_properties/osc1_semi",
				"/custom_properties/osc1_semi",
				"/custom_properties/osc1_semi",
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Fine",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc1_range",
			values={
				"/custom_properties/osc1_sync_fine",
				-- ui_name = "OSC 1 Sync Fine"
				-- short_ui_name = "1 Sync F"
				-- shortest_ui_name = "1SF"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc1_low_semitones",
				-- ui_name = "OSC 1 Low Fine"
				-- short_ui_name = "1 Low S"
				-- shortest_ui_name = "1LS"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc1_fine",
				-- ui_name = "OSC 1 Fine"
				-- short_ui_name = "1 Fine"
				-- shortest_ui_name = "1Fin"
				-- min = -50
				-- max = 50
				-- decimals = 1
				-- default = 0
				-- units = "cents"
				-- iir = 0.012
				"/custom_properties/osc1_fine",
				"/custom_properties/osc1_fine",
				"/custom_properties/osc1_fine",
				"/custom_properties/osc1_fine",
				"/custom_properties/osc1_fine",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Range",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/osc1_range",
			-- ui_name = "OSC 1 Range"
			-- short_ui_name = "1 Range"
			-- shortest_ui_name = "1Rng"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "32'"
			-- ui_selector_text = "16'"
			-- ui_selector_text = "8'"
			-- ui_selector_text = "4'"
			-- ui_selector_text = "2'"
			-- ui_selector_text = "1'"
			-- default = 4
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Shape",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/osc1_shape",
			-- ui_name = "OSC 1 Shape"
			-- short_ui_name = "1 Shape"
			-- shortest_ui_name = "1Shp"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 50
			-- units = "%"
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Frequency_Mod_1_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc1_frequency_mod_1_amount",
			-- ui_name = "OSC 1 Frequency Mod 1 Amount"
			-- short_ui_name = "1 FM1 A"
			-- shortest_ui_name = "1F1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 100
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc1_frequency_mod_1_selection",
			-- ui_name = "OSC 1 Frequency Mod 1 Selection"
			-- short_ui_name = "1 FM1 S"
			-- shortest_ui_name = "1F1S"
			-- default = 1
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_1/Frequency_Mod_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc1_frequency_mod_1_selection",
			values={
				"/custom_properties/osc1_frequency_mod_1_selection",
			},
			-- ui_text = "Change OSC 1 Frequency Mod 1 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Frequency_Mod_2_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc1_frequency_mod_2_amount",
			-- ui_name = "OSC 1 Frequency Mod 2 Amount"
			-- short_ui_name = "1 FM2 A"
			-- shortest_ui_name = "1F2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc1_frequency_mod_2_selection",
			-- ui_name = "OSC 1 Frequency Mod 2 Selection"
			-- short_ui_name = "1 FM2 S"
			-- shortest_ui_name = "1F2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_1/Frequency_Mod_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc1_frequency_mod_2_selection",
			values={
				"/custom_properties/osc1_frequency_mod_2_selection",
			},
			-- ui_text = "Change OSC 1 Frequency Mod 2 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Linear_FM_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc1_linear_fm_mod_amount",
			-- ui_name = "OSC 1 Linear FM Mod Amount"
			-- short_ui_name = "1 FM3 A"
			-- shortest_ui_name = "1F3A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc1_linear_fm_mod_selection",
			-- ui_name = "OSC 1 Linear FM Mod Selection"
			-- short_ui_name = "1 FM3 S"
			-- shortest_ui_name = "1F3S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_1/Linear_FM_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc1_linear_fm_mod_selection",
			values={
				"/custom_properties/osc1_linear_fm_mod_selection",
			},
			-- ui_text = "Change OSC 1 Linear FM Mod Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_1/Shape_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc1_shape_mod_amount",
			-- ui_name = "OSC 1 Shape Mod Amount"
			-- short_ui_name = "1 SM A"
			-- shortest_ui_name = "1SMA"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc1_shape_mod_selection",
			-- ui_name = "OSC 1 Shape Mod Selection"
			-- short_ui_name = "1 SM S"
			-- shortest_ui_name = "1SMS"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_1/Shape_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc1_shape_mod_selection",
			values={
				"/custom_properties/osc1_shape_mod_selection",
			},
			-- ui_text = "Change OSC 1 Shape Mod Selection"
		},
		-- Oscilator 2
		-- ui_group = "Oscillator 2"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Semitones",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc2_range",
			values={
				"/custom_properties/osc2_sync_time",
				-- ui_name = "OSC 2 Sync Time"
				-- short_ui_name = "2 Sync T"
				-- shortest_ui_name = "2ST"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 14
				"/custom_properties/osc2_low_octave",
				-- ui_name = "OSC 2 Low Coarse"
				-- short_ui_name = "2 Low O"
				-- shortest_ui_name = "2LO"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
				-- units = "octaves"
				"/custom_properties/osc2_semi",
				-- ui_name = "OSC 2 Coarse"
				-- short_ui_name = "2 Semi"
				-- shortest_ui_name = "2Sem"
				-- min = -7
				-- max = 7
				-- default = 0
				-- stepped = true
				-- units = "semitones"
				"/custom_properties/osc2_semi",
				"/custom_properties/osc2_semi",
				"/custom_properties/osc2_semi",
				"/custom_properties/osc2_semi",
				"/custom_properties/osc2_semi",
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Fine",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc2_range",
			values={
				"/custom_properties/osc2_sync_fine",
				-- ui_name = "OSC 2 Sync Fine"
				-- short_ui_name = "2 Sync F"
				-- shortest_ui_name = "2SF"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc2_low_semitones",
				-- ui_name = "OSC 2 Low Fine"
				-- short_ui_name = "2 Low S"
				-- shortest_ui_name = "2LS"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc2_fine",
				-- ui_name = "OSC 2 Fine"
				-- short_ui_name = "2 Fine"
				-- shortest_ui_name = "2Fin"
				-- min = -50
				-- max = 50
				-- decimals = 1
				-- default = 0
				-- units = "cents"
				-- iir = 0.012
				"/custom_properties/osc2_fine",
				"/custom_properties/osc2_fine",
				"/custom_properties/osc2_fine",
				"/custom_properties/osc2_fine",
				"/custom_properties/osc2_fine",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Range",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/osc2_range",
			-- ui_name = "OSC 2 Range"
			-- short_ui_name = "2 Range"
			-- shortest_ui_name = "2Rng"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "32'"
			-- ui_selector_text = "16'"
			-- ui_selector_text = "8'"
			-- ui_selector_text = "4'"
			-- ui_selector_text = "2'"
			-- ui_selector_text = "1'"
			-- default = 4
		},
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Oscillator_2/Sync",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc2_hard_sync",
			-- ui_name = "OSC 2 Hard Sync"
			-- short_ui_name = "2 Sync"
			-- shortest_ui_name = "2Syn"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "OSC 1 Hard Sync"
			-- ui_selector_text = "OSC 1 Reverse Sync"
			-- default = 0
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Shape",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/osc2_shape",
			-- ui_name = "OSC 2 Shape"
			-- short_ui_name = "2 Shape"
			-- shortest_ui_name = "2Shp"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 50
			-- units = "%"
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Frequency_Mod_1_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc2_frequency_mod_1_amount",
			-- ui_name = "OSC 2 Frequency Mod 1 Amount"
			-- short_ui_name = "2 FM1 A"
			-- shortest_ui_name = "2F1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 100
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc2_frequency_mod_1_selection",
			-- ui_name = "OSC 2 Frequency Mod 1 Selection"
			-- short_ui_name = "2 FM1 S"
			-- shortest_ui_name = "2F1S"
			-- default = 1
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_2/Frequency_Mod_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc2_frequency_mod_1_selection",
			values={
				"/custom_properties/osc2_frequency_mod_1_selection",
			},
			-- ui_text = "Change OSC 2 Frequency Mod 1 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Frequency_Mod_2_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc2_frequency_mod_2_amount",
			-- ui_name = "OSC 2 Frequency Mod 2 Amount"
			-- short_ui_name = "2 FM2 A"
			-- shortest_ui_name = "2F2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc2_frequency_mod_2_selection",
			-- ui_name = "OSC 2 Frequency Mod 2 Selection"
			-- short_ui_name = "2 FM2 S"
			-- shortest_ui_name = "2F2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_2/Frequency_Mod_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc2_frequency_mod_2_selection",
			values={
				"/custom_properties/osc2_frequency_mod_2_selection",
			},
			-- ui_text = "Change OSC 2 Frequency Mod 2 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Linear_FM_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc2_linear_fm_mod_amount",
			-- ui_name = "OSC 2 Linear FM Mod Amount"
			-- short_ui_name = "2 FM3 A"
			-- shortest_ui_name = "2F3A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc2_linear_fm_mod_selection",
			-- ui_name = "OSC 2 Linear FM Mod Selection"
			-- short_ui_name = "2 FM3 S"
			-- shortest_ui_name = "2F3S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_2/Linear_FM_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc2_linear_fm_mod_selection",
			values={
				"/custom_properties/osc2_linear_fm_mod_selection",
			},
			-- ui_text = "Change OSC 2 Linear FM Mod Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_2/Shape_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc2_shape_mod_amount",
			-- ui_name = "OSC 2 Shape Mod Amount"
			-- short_ui_name = "2 SM A"
			-- shortest_ui_name = "2SMA"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc2_shape_mod_selection",
			-- ui_name = "OSC 2 Shape Mod Selection"
			-- short_ui_name = "2 SM S"
			-- shortest_ui_name = "2SMS"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_2/Shape_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc2_shape_mod_selection",
			values={
				"/custom_properties/osc2_shape_mod_selection",
			},
			-- ui_text = "Change OSC 2 Shape Mod Selection"
		},
		-- Oscilator 3
		-- ui_group = "Oscillator 3"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Semitones",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc3_range",
			values={
				"/custom_properties/osc3_sync_time",
				-- ui_name = "OSC 3 Sync Time"
				-- short_ui_name = "3 Sync T"
				-- shortest_ui_name = "1ST"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 14
				"/custom_properties/osc3_low_octave",
				-- ui_name = "OSC 3 Low Coarse"
				-- short_ui_name = "3 Low O"
				-- shortest_ui_name = "3LO"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
				-- units = "octaves"
				"/custom_properties/osc3_semi",
				-- ui_name = "OSC 3 Coarse"
				-- short_ui_name = "3 Semi"
				-- shortest_ui_name = "3Sem"
				-- min = -7
				-- max = 7
				-- default = 0
				-- stepped = true
				-- units = "semitones"
				"/custom_properties/osc3_semi",
				"/custom_properties/osc3_semi",
				"/custom_properties/osc3_semi",
				"/custom_properties/osc3_semi",
				"/custom_properties/osc3_semi",
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Fine",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value_switch = "/custom_properties/osc3_range",
			values={
				"/custom_properties/osc3_sync_fine",
				-- ui_name = "OSC 3 Sync Fine"
				-- short_ui_name = "3 Sync F"
				-- shortest_ui_name = "3SF"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc3_low_semitones",
				-- ui_name = "OSC 3 Low Fine"
				-- short_ui_name = "3 Low S"
				-- shortest_ui_name = "3LS"
				-- min = -12
				-- max = 12
				-- decimals = 1
				-- default = 0
				-- units = "semitones"
				-- iir = 0.012
				"/custom_properties/osc3_fine",
				-- ui_name = "OSC 3 Fine"
				-- short_ui_name = "3 Fine"
				-- shortest_ui_name = "3Fin"
				-- min = -50
				-- max = 50
				-- decimals = 1
				-- default = 0
				-- units = "cents"
				-- iir = 0.012
				"/custom_properties/osc3_fine",
				"/custom_properties/osc3_fine",
				"/custom_properties/osc3_fine",
				"/custom_properties/osc3_fine",
				"/custom_properties/osc3_fine",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Range",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/osc3_range",
			-- ui_name = "OSC 3 Range"
			-- short_ui_name = "3 Range"
			-- shortest_ui_name = "3Rng"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "32'"
			-- ui_selector_text = "16'"
			-- ui_selector_text = "8'"
			-- ui_selector_text = "4'"
			-- ui_selector_text = "2'"
			-- ui_selector_text = "1'"
			-- default = 4
		},
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Oscillator_3/Sync",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc3_hard_sync",
			-- ui_name = "OSC 3 Hard Sync"
			-- short_ui_name = "3 Sync"
			-- shortest_ui_name = "3Syn"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "OSC 1 Hard Sync"
			-- ui_selector_text = "OSC 1 Reverse Sync"
			-- default = 0
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Shape",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/osc3_shape",
			-- ui_name = "OSC 3 Shape"
			-- short_ui_name = "3 Shape"
			-- shortest_ui_name = "3Shp"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 50
			-- units = "%"
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Frequency_Mod_1_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc3_frequency_mod_1_amount",
			-- ui_name = "OSC 3 Frequency Mod 1 Amount"
			-- short_ui_name = "3 FM1 A"
			-- shortest_ui_name = "3F1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 100
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc3_frequency_mod_1_selection",
			-- ui_name = "OSC 3 Frequency Mod 1 Selection"
			-- short_ui_name = "3 FM1 S"
			-- shortest_ui_name = "3F1S"
			-- default = 1
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_3/Frequency_Mod_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc3_frequency_mod_1_selection",
			values={
				"/custom_properties/osc3_frequency_mod_1_selection",
			},
			-- ui_text = "Change OSC 3 Frequency Mod 1 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Frequency_Mod_2_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc3_frequency_mod_2_amount",
			-- ui_name = "OSC 3 Frequency Mod 2 Amount"
			-- short_ui_name = "3 FM2 A"
			-- shortest_ui_name = "3F2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc3_frequency_mod_2_selection",
			-- ui_name = "OSC 3 Frequency Mod 2 Selection"
			-- short_ui_name = "3 FM2 S"
			-- shortest_ui_name = "3F2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_3/Frequency_Mod_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc3_frequency_mod_2_selection",
			values={
				"/custom_properties/osc3_frequency_mod_2_selection",
			},
			-- ui_text = "Change OSC 3 Frequency Mod 2 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Linear_FM_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc3_linear_fm_mod_amount",
			-- ui_name = "OSC 3 Linear FM Mod Amount"
			-- short_ui_name = "3 FM3 A"
			-- shortest_ui_name = "3F3A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc3_linear_fm_mod_selection",
			-- ui_name = "OSC 3 Linear FM Mod Selection"
			-- short_ui_name = "3 FM3 S"
			-- shortest_ui_name = "3F3S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_3/Linear_FM_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc3_linear_fm_mod_selection",
			values={
				"/custom_properties/osc3_linear_fm_mod_selection",
			},
			-- ui_text = "Change OSC 3 Linear FM Mod Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Oscillator_3/Shape_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/osc3_shape_mod_amount",
			-- ui_name = "OSC 3 Shape Mod Amount"
			-- short_ui_name = "3 SM A"
			-- shortest_ui_name = "3SMA"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/osc3_shape_mod_selection",
			-- ui_name = "OSC 3 Shape Mod Selection"
			-- short_ui_name = "3 SM S"
			-- shortest_ui_name = "3SMS"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Oscillator_3/Shape_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_osc3_shape_mod_selection",
			values={
				"/custom_properties/osc3_shape_mod_selection",
			},
			-- ui_text = "Change OSC 3 Shape Mod Selection"
		},
		-- Mixer
		-- ui_group = "Mixer"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mixer/Mix_1/Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/mix1_amount",
			-- ui_name = "Mix 1 Amount"
			-- short_ui_name = "Mix 1 A"
			-- shortest_ui_name = "M1A"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 75
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/mix1_selection",
			-- ui_name = "Mix 1 Selection"
			-- short_ui_name = "Mix 1 S"
			-- shortest_ui_name = "M1S"
			-- default = 10
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Mixer/Mix_1/Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_mix1_selection",
			values={
				"/custom_properties/mix1_selection",
			},
			-- ui_text = "Change Mix 1 Selection"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mixer/Mix_2/Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/mix2_amount",
			-- ui_name = "Mix 2 Amount"
			-- short_ui_name = "Mix 2 A"
			-- shortest_ui_name = "M2A"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/mix2_selection",
			-- ui_name = "Mix 2 Selection"
			-- short_ui_name = "Mix 2 S"
			-- shortest_ui_name = "M2S"
			-- default = 15
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Mixer/Mix_2/Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_mix2_selection",
			values={
				"/custom_properties/mix2_selection",
			},
			-- ui_text = "Change Mix 2 Selection"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mixer/Mix_3/Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/mix3_amount",
			-- ui_name = "Mix 3 Amount"
			-- short_ui_name = "Mix 3 A"
			-- shortest_ui_name = "M3A"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/mix3_selection",
			-- ui_name = "Mix 3 Selection"
			-- short_ui_name = "Mix 3 S"
			-- shortest_ui_name = "M3S"
			-- default = 20
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Mixer/Mix_3/Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_mix3_selection",
			values={
				"/custom_properties/mix3_selection",
			},
			-- ui_text = "Change Mix 3 Selection"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mixer/Mix_4/Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/mix4_amount",
			-- ui_name = "Mix 4 Amount"
			-- short_ui_name = "Mix 4 A"
			-- shortest_ui_name = "M4A"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/mix4_selection",
			-- ui_name = "Mix 4 Selection"
			-- short_ui_name = "Mix 4 S"
			-- shortest_ui_name = "M4S"
			-- default = 27
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Mixer/Mix_4/Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_mix4_selection",
			values={
				"/custom_properties/mix4_selection",
			},
			-- ui_text = "Change Mix 4 Selection"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mixer/Drive",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/mixer_drive",
			-- ui_name = "Mixer Drive"
			-- short_ui_name = "Mix Drv"
			-- shortest_ui_name = "MD"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		-- Filters
		-- ui_group = "Filters"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Filters/Frequency",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/filters_frequency",
			-- ui_name = "Filters Frequency"
			-- short_ui_name = "Filt Frq"
			-- shortest_ui_name = "Freq"
		    -- data_to_gui = 10*math.pow(10, 3.34242268082221*data_value)
		    -- gui_to_data = math.log10(gui_value/10)/3.34242268082221
		    -- default = 0.75
            -- units = "Hz"
		    -- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Filters/Resonance",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/filters_resonance",
			-- ui_name = "Filters Resonance"
			-- short_ui_name = "Filt Res"
			-- shortest_ui_name = "Res"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Filters/Modifier",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/filters_mode",
			values={
				"/custom_properties/filters_spacing",
				-- ui_name = "Filters Spacing"
				-- short_ui_name = "Filt Spc"
				-- shortest_ui_name = "Spc"
				-- min = -3
				-- max = 3
				-- decimals = 2
				-- default = 0
				-- units = "Octaves"
				-- iir = 0.012
				"/custom_properties/filters_bandwidth",
				-- ui_name = "Filters Bandwidth"
				-- short_ui_name = "Filt BW"
				-- shortest_ui_name = "FBW"
				-- min = 0
				-- max = 6
				-- decimals = 2
				-- default = 3
				-- units = "Octaves"
				-- iir = 0.012
				"/custom_properties/filters_crossfade",
				-- ui_name = "Filters Crossfade"
				-- short_ui_name = "Filt CF"
				-- shortest_ui_name = "FCF"
				-- min = 0
				-- max = 100
				-- decimals = 1
				-- default = 50
				-- units = "%"
				-- iir = 0.012
			},
		},
		--jbox.number{
			-- value = "/custom_properties/filters_lp_poles",
			-- ui_name = "Filters LP Poles"
			-- short_ui_name = "Filt LPP"
			-- shortest_ui_name = "FLPP"
			-- default = 3
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/LP_Poles/Display/Display/Pixels"
			},
			display_width_pixels = 23,
			display_height_pixels = 13,
			draw_function="display_filters_lp_poles",
			gesture_function="recognize_gesture_filters_lp_poles",
			values={
				"/custom_properties/filters_lp_poles",
			},
			-- ui_text = "Change Filters LP Poles"
		},
		--jbox.number{
			-- value = "/custom_properties/filters_hp_poles",
			-- ui_name = "Filters HP Poles"
			-- short_ui_name = "Filt HPP"
			-- shortest_ui_name = "FHPP"
			-- default = 0
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/HP_Poles/Display/Display/Pixels"
			},
			display_width_pixels = 23,
			display_height_pixels = 13,
			draw_function="display_filters_hp_poles",
			gesture_function="recognize_gesture_filters_hp_poles",
			values={
				"/custom_properties/filters_hp_poles",
			},
			-- ui_text = "Change Filters HP Poles"
		},
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Filters/Mode",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/filters_mode",
			-- ui_name = "Filters Mode"
			-- short_ui_name = "Filt Md"
			-- shortest_ui_name = "FlMd"
			-- ui_selector_text = "Dual LP"
			-- ui_selector_text = "HP / LP"
			-- ui_selector_text = "Notch"
			-- default = 0
		},
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Filters/Algorithm",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/filters_algorithm",
			-- ui_name = "Filters Algorithm"
			-- short_ui_name = "Filt Alg"
			-- shortest_ui_name = "FlAl"
		    -- ui_selector_text = "Supersaver"
			-- ui_selector_text = "Normal"
			-- ui_selector_text = "Ultra"
			-- default = 0
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Filters/Frequency_Mod_1_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/filters_frequency_mod_1_amount",
			-- ui_name = "Filters Frequency Mod 1 Amount"
			-- short_ui_name = "F FM1 A"
			-- shortest_ui_name = "FF1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 50
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/filters_frequency_mod_1_selection",
			-- ui_name = "Filters Frequency Mod 1 Selection"
			-- short_ui_name = "F FM1 S"
			-- shortest_ui_name = "FF1S"
			-- default = 42
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/Frequency_Mod_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_filters_frequency_mod_1_selection",
			values={
				"/custom_properties/filters_frequency_mod_1_selection",
			},
			-- ui_text = "Change Filters Frequency Mod 1 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Filters/Frequency_Mod_2_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/filters_frequency_mod_2_amount",
			-- ui_name = "Filters Frequency Mod 2 Amount"
			-- short_ui_name = "F FM2 A"
			-- shortest_ui_name = "FF2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/filters_frequency_mod_2_selection",
			-- ui_name = "Filters Frequency Mod 2 Selection"
			-- short_ui_name = "F FM2 S"
			-- shortest_ui_name = "FF2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/Frequency_Mod_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_filters_frequency_mod_2_selection",
			values={
				"/custom_properties/filters_frequency_mod_2_selection",
			},
			-- ui_text = "Change Filters Frequency Mod 2 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Filters/Frequency_Mod_3_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/filters_frequency_mod_3_amount",
			-- ui_name = "Filters Frequency Mod 3 Amount"
			-- short_ui_name = "F FM3 A"
			-- shortest_ui_name = "FF3A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/filters_frequency_mod_3_selection",
			-- ui_name = "Filters Frequency Mod 3 Selection"
			-- short_ui_name = "F FM3 S"
			-- shortest_ui_name = "FF3S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/Frequency_Mod_3_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_filters_frequency_mod_3_selection",
			values={
				"/custom_properties/filters_frequency_mod_3_selection",
			},
			-- ui_text = "Change Filters Frequency Mod 3 Selection"
		},
		--jbox.number{
			-- value = "/custom_properties/filters_signal_mod_selection",
			-- ui_name = "Filters Signal Mod Selection"
			-- short_ui_name = "F SM S"
			-- shortest_ui_name = "FSMS"
			-- default = 23
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Filters/Signal_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_filters_signal_mod_selection",
			values={
				"/custom_properties/filters_signal_mod_selection",
			},
			-- ui_text = "Change Filters Signal Mod Selection"
		},
		-- Envelope 1
		-- ui_group = "Envelope 1"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Attack",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_attack",
				-- ui_name = "Envelope 1 Attack"
				-- short_ui_name = "Env 1 A"
				-- shortest_ui_name = "EG1A"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.0
				-- iir = 0.012
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack_synced",
				-- ui_name = "Envelope 1 Attack Synced"
				-- short_ui_name = "Env 1 A"
				-- shortest_ui_name = "EG1A"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
				"/custom_properties/env1_attack",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Decay",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_decay",
				-- ui_name = "Envelope 1 Decay"
				-- short_ui_name = "Env 1 D"
				-- shortest_ui_name = "EG1D"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.440134254258502
				-- iir = 0.012
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay_synced",
				-- ui_name = "Envelope 1 Decay Synced"
				-- short_ui_name = "Env 1 D"
				-- shortest_ui_name = "EG1D"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
				"/custom_properties/env1_decay",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Sustain",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/env1_sustain",
			-- ui_name = "Envelope 1 Sustain"
			-- short_ui_name = "Env 1 S"
			-- shortest_ui_name = "EG1S"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 75
			-- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Release",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env1_mode_selection",
			values={
				"/custom_properties/env1_release",
				-- ui_name = "Envelope 1 Release"
				-- short_ui_name = "Env 1 R"
				-- shortest_ui_name = "EG1R"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.440134254258502
				-- iir = 0.012
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release_synced",
				-- ui_name = "Envelope 1 Release Synced"
				-- short_ui_name = "Env 1 R"
				-- shortest_ui_name = "EG1R"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
				"/custom_properties/env1_release",
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Velocity",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/env1_velocity_sensitivity",
			-- ui_name = "Envelope 1 Velocity Sensitivity"
			-- short_ui_name = "Env 1 VS"
			-- shortest_ui_name = "EG1V"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 0
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Envelope_1/Curve",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/env1_curve",
			-- ui_name = "Envelope 1 Curve"
			-- short_ui_name = "Env 1 C"
			-- shortest_ui_name = "EG1C"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 100
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/env1_mode_selection",
			-- ui_name = "Envelope 1 Mode"
			-- short_ui_name = "Env 1 M"
			-- shortest_ui_name = "EG1M"
			-- default = 0
			-- ui_selector_text = "Legato"
			-- ui_selector_text = "Retrig"
			-- ui_selector_text = "Loop AD"
			-- ui_selector_text = "Loop ADR"
			-- ui_selector_text = "Loop S"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Envelope_1/Mode_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_env1_mode_selection",
			gesture_function="recognize_gesture_env1_mode_selection",
			values={
				"/custom_properties/env1_mode_selection",
			},
			-- ui_text = "Change Envelope 1 Mode"
		},
		-- Envelope 2
		-- ui_group = "Envelope 2"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Attack",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_attack",
				-- ui_name = "Envelope 2 Attack"
				-- short_ui_name = "Env 2 A"
				-- shortest_ui_name = "EG2A"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.0
				-- iir = 0.012
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack_synced",
				-- ui_name = "Envelope 2 Attack Synced"
				-- short_ui_name = "Env 2 A"
				-- shortest_ui_name = "EG2A"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
				"/custom_properties/env2_attack",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Decay",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_decay",
				-- ui_name = "Envelope 2 Decay"
				-- short_ui_name = "Env 2 D"
				-- shortest_ui_name = "EG2D"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.440134254258502
				-- iir = 0.012
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay_synced",
				-- ui_name = "Envelope 2 Decay Synced"
				-- short_ui_name = "Env 2 D"
				-- shortest_ui_name = "EG2D"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
				"/custom_properties/env2_decay",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Sustain",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/env2_sustain",
			-- ui_name = "Envelope 2 Sustain"
			-- short_ui_name = "Env 2 S"
			-- shortest_ui_name = "EG2S"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 75
			-- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Release",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value_switch = "/custom_properties/env2_mode_selection",
			values={
				"/custom_properties/env2_release",
				-- ui_name = "Envelope 2 Release"
				-- short_ui_name = "Env 2 R"
				-- shortest_ui_name = "EG2R"
				-- data_to_gui = math.pow(10, -3.0 + 4.54406804435028*data_value)
				-- gui_to_data = 0.220067127129251*(math.log10(gui_value) + 3.0)
				-- decimals = 3
				-- units = "s"
				-- default = 0.440134254258502
				-- iir = 0.012
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release_synced",
				-- ui_name = "Envelope 2 Release Synced"
				-- short_ui_name = "Env 2 R"
				-- shortest_ui_name = "EG2R"
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "32/4"
				-- default = 8
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
				"/custom_properties/env2_release",
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Velocity",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/env2_velocity_sensitivity",
			-- ui_name = "Envelope 2 Velocity Sensitivity"
			-- short_ui_name = "Env 2 VS"
			-- shortest_ui_name = "EG2V"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 0
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Envelope_2/Curve",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/env2_curve",
			-- ui_name = "Envelope 2 Curve"
			-- short_ui_name = "Env 2 C"
			-- shortest_ui_name = "EG2C"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 100
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/env2_mode_selection",
			-- ui_name = "Envelope 2 Mode"
			-- short_ui_name = "Env 2 M"
			-- shortest_ui_name = "EG2M"
			-- default = 0
			-- ui_selector_text = "Legato"
			-- ui_selector_text = "Retrig"
			-- ui_selector_text = "Loop AD"
			-- ui_selector_text = "Loop ADR"
			-- ui_selector_text = "Loop S"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Envelope_2/Mode_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_env2_mode_selection",
			gesture_function="recognize_gesture_env2_mode_selection",
			values={
				"/custom_properties/env2_mode_selection",
			},
			-- ui_text = "Change Envelope 2 Mode"
		},
		-- Amplifier
		-- ui_group = "Amplifier"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Amplifier/Level",
				boundaries={left=-16, right=16, bottom=-20, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/amp_level_db",
			-- ui_name = "Amp Level"
			-- short_ui_name = "Amp Lev"
			-- shortest_ui_name = "ALev"
			-- min = -60
			-- max = 0
			-- decimals = 1
			-- default = -12
			-- units = "dB"
			-- iir = 0.012
		},
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Amplifier/Level_Mode",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/amp_level_mode",
			-- ui_name = "Amp Level Mode"
			-- short_ui_name = "Amp Mode"
			-- shortest_ui_name = "AMd"
			-- ui_selector_text = "Linear"
			-- ui_selector_text = "Exponential"
			-- default = 0
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Amplifier/Drive",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/amp_drive",
			-- ui_name = "Amp Drive"
			-- short_ui_name = "Amp Drv"
			-- shortest_ui_name = "AD"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Amplifier/Control_Mod_1_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/amp_control_mod_1_amount",
			-- ui_name = "Amp Control Mod 1 Amount"
			-- short_ui_name = "Amp C1 A"
			-- shortest_ui_name = "AC1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 100
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/amp_control_mod_1_selection",
			-- ui_name = "Amp Control Mod 1 Selection"
			-- short_ui_name = "Amp C1 S"
			-- shortest_ui_name = "AC1S"
			-- default = 43
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Amplifier/Control_Mod_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_amp_control_mod_1_selection",
			values={
				"/custom_properties/amp_control_mod_1_selection",
			},
			-- ui_text = "Change Amp Control Mod 1 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Amplifier/Control_Mod_2_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/amp_control_mod_2_amount",
			-- ui_name = "Amp Control Mod 2 Amount"
			-- short_ui_name = "Amp C2 A"
			-- shortest_ui_name = "AC2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/amp_control_mod_2_selection",
			-- ui_name = "Amp Control Mod 2 Selection"
			-- short_ui_name = "Amp C2 S"
			-- shortest_ui_name = "AC2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Amplifier/Control_Mod_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_amp_control_mod_2_selection",
			values={
				"/custom_properties/amp_control_mod_2_selection",
			},
			-- ui_text = "Change Amp Control Mod 2 Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Amplifier/Pan_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/amp_pan_mod_amount",
			-- ui_name = "Amp Pan Mod Amount"
			-- short_ui_name = "Amp PM A"
			-- shortest_ui_name = "APMA"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/amp_pan_mod_selection",
			-- ui_name = "Amp Pan Mod Selection"
			-- short_ui_name = "Amp PM S"
			-- shortest_ui_name = "APMS"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Amplifier/Pan_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_amp_pan_mod_selection",
			values={
				"/custom_properties/amp_pan_mod_selection",
			},
			-- ui_text = "Change Amp Pan Mod Selection"
		},
		--jbox.number{
			-- value = "/custom_properties/amp_signal_mod_selection",
			-- ui_name = "Amp Signal Mod Selection"
			-- short_ui_name = "A SM S"
			-- shortest_ui_name = "ASMS"
			-- default = 24
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1-2"
			-- ui_selector_text = "Audio In 3-4"
			-- ui_selector_text = "Audio In 5-6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Amplifier/Signal_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button_stereo",
			gesture_function="recognize_gesture_amp_signal_mod_selection",
			values={
				"/custom_properties/amp_signal_mod_selection",
			},
			-- ui_text = "Change Amp Signal Mod Selection"
		},
		-- Performance
		-- ui_group = "none"
        jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Performance/Note_On_LED"
			},
			value = "/custom_properties/note_on",
			-- ui_name = "Note On LED"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
        },
		jbox.pitch_wheel {
			graphics={
				main_node="/root/gui/Performance/Pitch_Wheel",
				boundaries={left=-8, right=8, bottom=-22, top=22},
			},
			value = "/custom_properties/pitch_bend",
			-- ui_name = "Pitch Wheel"
			-- performance = pitchbend
			-- iir = 0.012
		},
		-- Performance
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Performance/Mod_Wheel",
				boundaries={left=-8, right=8, bottom=-22, top=22},
			},
			value="/custom_properties/mod_wheel",
			-- ui_name = "Mod Wheel"
			-- performance = modwheel
			-- iir = 0.012
		},
        --jbox.number{
			-- value="/custom_properties/expression",
			-- performance = expression
            -- iir = 0.012
		--},
        --jbox.number{
			-- value="/custom_properties/aftertouch",
			-- performance = aftertouch
            -- iir = 0.012
		--},
        --jbox.number{
			-- value="/custom_properties/breath_control",
			-- performance = breathcontrol
            -- iir = 0.012
		--},
		--jbox.number{
			-- value="/custom_properties/sustain_pedal",
			-- performance = sustainpedal
		--},
		-- ui_group = "Performance"
		--jbox.number{
			-- value = "/custom_properties/bend_range",
			-- ui_name = "Bend Range"
			-- short_ui_name = "Bend Rng"
			-- shortest_ui_name = "BR"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
			-- ui_selector_text = "5"
			-- ui_selector_text = "6"
			-- ui_selector_text = "7"
			-- ui_selector_text = "8"
			-- ui_selector_text = "9"
			-- ui_selector_text = "10"
			-- ui_selector_text = "11"
			-- ui_selector_text = "12"
			-- ui_selector_text = "13"
			-- ui_selector_text = "14"
			-- ui_selector_text = "15"
			-- ui_selector_text = "16"
			-- ui_selector_text = "17"
			-- ui_selector_text = "18"
			-- ui_selector_text = "19"
			-- ui_selector_text = "20"
			-- ui_selector_text = "21"
			-- ui_selector_text = "22"
			-- ui_selector_text = "23"
			-- ui_selector_text = "24"
			-- default = 2
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Performance/Bend_Range/Display/Display/Pixels"
			},
			display_width_pixels = 23,
			display_height_pixels = 13,
			draw_function="display_bend_range",
			gesture_function="recognize_gesture_bend_range",
			values={
				"/custom_properties/bend_range",
			},
			-- ui_text = "Change Bend Range"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Performance/Pitch_Mod_Amount",
				boundaries={left=-7, right=7, bottom=-10, top=7},
				hit_boundaries={left=-7, right=7, bottom=-7, top=7},
			},
			value = "/custom_properties/pitch_mod_amount",
			-- ui_name = "Pitch Mod Amount"
			-- short_ui_name = "Pitch A"
			-- shortest_ui_name = "PA"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- default = 15
			-- units = "%"
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/pitch_mod_selection",
			-- ui_name = "Pitch Mod Selection"
			-- short_ui_name = "Pitch S"
			-- shortest_ui_name = "PS"
			-- default = 44
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Performance/Pitch_Mod_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_pitch_mod_selection",
			values={
				"/custom_properties/pitch_mod_selection",
			},
			-- ui_text = "Change Pitch Mod Selection"
		},
		--jbox.number{
			-- value = "/custom_properties/polyphony",
			-- ui_name = "Polyphony"
			-- short_ui_name = "Poly"
			-- shortest_ui_name = "Poly"
			-- default = 0
			-- ui_selector_text = "Mono"
			-- ui_selector_text = "Modular"
			-- ui_selector_text = "2 Voice"
			-- ui_selector_text = "3 Voice"
			-- ui_selector_text = "4 Voice"
			-- ui_selector_text = "5 Voice"
			-- ui_selector_text = "6 Voice"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Performance/Poly/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_polyphony",
			gesture_function="recognize_gesture_polyphony",
			values={
				"/custom_properties/polyphony",
			},
			-- ui_text = "Change Polyphony"
		},
		--jbox.number{
			-- value = "/custom_properties/keyboard_mode",
			-- ui_name = "Keyboard Mode"
			-- short_ui_name = "KB Mode"
			-- shortest_ui_name = "KBMd"
			-- default = 0
			-- ui_selector_text = "Last"
			-- ui_selector_text = "Lowest"
			-- ui_selector_text = "Highest"
			-- ui_selector_text = "Single"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Performance/Keyboard/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_keyboard_mode",
			gesture_function="recognize_gesture_keyboard_mode",
			values={
				"/custom_properties/keyboard_mode",
			},
			-- ui_text = "Change Kebyoard Mode"
		},
		-- ui_group = "Unison"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Performance/Glide_Amount",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/glide_amount",
			-- ui_name = "Glide Amount"
			-- short_ui_name = "Glide A"
			-- shortest_ui_name = "GldA"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- units = "%"
			-- iir = 0.012
		},
		-- Unison
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Unison/Density",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/unison_density",
			-- ui_name = "Unison Density"
			-- short_ui_name = "Density"
			-- shortest_ui_name = "UDen"
			-- min = 1
			-- max = 4
			-- stepped = true
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Unison/Detune",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/unison_detune",
			-- ui_name = "Unison Detune"
			-- short_ui_name = "Detune"
			-- shortest_ui_name = "UDet"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 25
			-- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Unison/Spread",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/unison_spread",
			-- ui_name = "Unison Spread"
			-- short_ui_name = "Spread"
			-- shortest_ui_name = "USpr"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 50
			-- iir = 0.012
		},
		-- Modulation Buses
		-- ui_group = "Modulation Bus 1"
		--jbox.number{
			-- value = "/custom_properties/modbus1_source_selection",
			-- ui_name = "Modulation Bus 1 Source Selection"
			-- short_ui_name = "MB1 Src"
			-- shortest_ui_name = "MB1S"
			-- default = 29
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Modulation_Buses/Source_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_modbus1_source_selection",
			values={
				"/custom_properties/modbus1_source_selection",
			},
			-- ui_text = "Change Modulation Bus 1 Source Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Modulation_Buses/Scale_1_Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/modbus1_scale_amount",
			-- ui_name = "Modulation Bus 1 Scale Amount"
			-- short_ui_name = "MB1 Amt"
			-- shortest_ui_name = "MB1A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 100
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/modbus1_scale_selection",
			-- ui_name = "Modulation Bus 1 Scale Selection"
			-- short_ui_name = "MB1 Scl"
			-- shortest_ui_name = "MB1S"
			-- default = 4
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Modulation_Buses/Scale_1_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_modbus1_scale_selection",
			values={
				"/custom_properties/modbus1_scale_selection",
			},
			-- ui_text = "Change Modulation Bus 1 Scale Selection"
		},
		-- ui_group = "Modulation Bus 2"
		--jbox.number{
			-- value = "/custom_properties/modbus2_source_selection",
			-- ui_name = "Modulation Bus 2 Source Selection"
			-- short_ui_name = "MB2 Src"
			-- shortest_ui_name = "MB2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Modulation_Buses/Source_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_modbus2_source_selection",
			values={
				"/custom_properties/modbus2_source_selection",
			},
			-- ui_text = "Change Modulation Bus 2 Source Selection"
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Modulation_Buses/Scale_2_Amount",
				boundaries={left=-12, right=12, bottom=-15, top=12},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value = "/custom_properties/modbus2_scale_amount",
			-- ui_name = "Modulation Bus 2 Scale Amount"
			-- short_ui_name = "MB2 Amt"
			-- shortest_ui_name = "MB2A"
			-- min = -100
			-- max = 100
			-- decimals = 1
			-- units = "%"
			-- default = 100
			-- iir = 0.012
		},
		--jbox.number{
			-- value = "/custom_properties/modbus2_scale_selection",
			-- ui_name = "Modulation Bus 2 Scale Selection"
			-- short_ui_name = "MB2 Scl"
			-- shortest_ui_name = "MB2S"
			-- default = 0
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Note"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "M. Wheel"
			-- ui_selector_text = "P. Wheel"
			-- ui_selector_text = "Constant"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "OSC1 Sine"
			-- ui_selector_text = "OSC1 Tri"
			-- ui_selector_text = "OSC1 Saw"
			-- ui_selector_text = "OSC1 Rect"
			-- ui_selector_text = "OSC1 VK-1"
			-- ui_selector_text = "OSC2 Sine"
			-- ui_selector_text = "OSC2 Tri"
			-- ui_selector_text = "OSC2 Saw"
			-- ui_selector_text = "OSC2 Rect"
			-- ui_selector_text = "OSC2 VK-1"
			-- ui_selector_text = "OSC3 Sine"
			-- ui_selector_text = "OSC3 Tri"
			-- ui_selector_text = "OSC3 Saw"
			-- ui_selector_text = "OSC3 Rect"
			-- ui_selector_text = "OSC3 VK-1"
			-- ui_selector_text = "Mixer"
			-- ui_selector_text = "Filters"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "P. Noise"
			-- ui_selector_text = "W. Noise"
			-- ui_selector_text = "LFO1 Sine"
			-- ui_selector_text = "LFO1 Tri"
			-- ui_selector_text = "LFO1 Ramp"
			-- ui_selector_text = "LFO1 Saw"
			-- ui_selector_text = "LFO1 Sqr"
			-- ui_selector_text = "LFO1 SH 1"
			-- ui_selector_text = "LFO1 SH 2"
			-- ui_selector_text = "LFO2 Sine"
			-- ui_selector_text = "LFO2 Tri"
			-- ui_selector_text = "LFO2 Ramp"
			-- ui_selector_text = "LFO2 Saw"
			-- ui_selector_text = "LFO2 Sqr"
			-- ui_selector_text = "LFO2 SH 1"
			-- ui_selector_text = "LFO2 SH 2"
			-- ui_selector_text = "EG 1"
			-- ui_selector_text = "EG 2"
			-- ui_selector_text = "Mod Bus 1"
			-- ui_selector_text = "Mod Bus 1*MW"
			-- ui_selector_text = "Mod Bus 2"
			-- ui_selector_text = "Mod Bus 2*MW"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- ui_selector_text = "CV In 4"
			-- ui_selector_text = "CV In 5"
			-- ui_selector_text = "CV In 6"
			-- ui_selector_text = "Audio In 1"
			-- ui_selector_text = "Audio In 2"
			-- ui_selector_text = "Audio In 3"
			-- ui_selector_text = "Audio In 4"
			-- ui_selector_text = "Audio In 5"
			-- ui_selector_text = "Audio In 6"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/Modulation_Buses/Scale_2_Selection/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_vk2_popup_button",
			gesture_function="recognize_gesture_modbus2_scale_selection",
			values={
				"/custom_properties/modbus2_scale_selection",
			},
			-- ui_text = "Change Modulation Bus 2 Scale Selection"
		},
		-- LFOs
		-- ui_group = "LFO 1"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/LFOs/Rate_1",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value_switch = "/custom_properties/lfo1_mode",
			values = {
				"/custom_properties/lfo1_rate",
				-- ui_name = "LFO 1 Rate"
				-- short_ui_name = "L1 Rate"
				-- shortest_ui_name = "L1Rt"
				-- default = 0.58
				-- data_to_gui = 0.05*math.pow(10, 3.60205999132796*data_value)
				-- gui_to_data = (1/3.60205999132796)*math.log10(gui_value/0.05)
				-- units = "Hz"
				-- iir = 0.012
				-- decimals = 2
				"/custom_properties/lfo1_rate",
				"/custom_properties/lfo1_rate",
				"/custom_properties/lfo1_sync_time",
				-- ui_name = "LFO 1 Sync Time"
				-- short_ui_name = "L1 Sync"
				-- shortest_ui_name = "L1Sy"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 14
			},
		},
		--jbox.number{
			-- value = "/custom_properties/lfo1_mode",
			-- ui_name = "LFO 1 Mode Selection"
			-- short_ui_name = "L1 Mode"
			-- shortest_ui_name = "L1Md"
			-- default = 0
			-- ui_selector_text = "Free"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "One Shot"
			-- ui_selector_text = "Sync"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/LFOs/Mode_1/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 13,
			draw_function="display_lfo1_mode",
			gesture_function="recognize_gesture_lfo1_mode",
			values={
				"/custom_properties/lfo1_mode",
			},
			-- ui_text = "Change LFO 1 Mode Selection"
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/LFOs/Lamp_1",
			},
			value="/custom_properties/lfo1_lamp",
			-- ui_name = "LFO 1 Lamp"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- ui_group = "LFO 2"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/LFOs/Rate_2",
				boundaries={left=-10, right=10, bottom=-12, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value_switch = "/custom_properties/lfo2_mode",
			values = {
				"/custom_properties/lfo2_rate",
				-- ui_name = "LFO 2 Rate"
				-- short_ui_name = "L2 Rate"
				-- shortest_ui_name = "L2Rt"
				-- default = 0.58
				-- data_to_gui = 0.05*math.pow(10, 3.60205999132796*data_value)
				-- gui_to_data = (1/3.60205999132796)*math.log10(gui_value/0.05)
				-- units = "Hz"
				-- iir = 0.012
				-- decimals = 2
				"/custom_properties/lfo2_rate",
				"/custom_properties/lfo2_rate",
				"/custom_properties/lfo2_sync_time",
				-- ui_name = "LFO 2 Sync Time"
				-- short_ui_name = "L2 Sync"
				-- shortest_ui_name = "L2Sy"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 14
			},
		},
		--jbox.number{
			-- value = "/custom_properties/lfo2_mode",
			-- ui_name = "LFO 2 Mode Selection"
			-- short_ui_name = "L2 Mode"
			-- shortest_ui_name = "L2Md"
			-- default = 0
			-- ui_selector_text = "Free"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "One Shot"
			-- ui_selector_text = "Sync"
		--},
		jbox.custom_display{
			graphics={
				main_node = "/root/gui/LFOs/Mode_2/Display/Display/Pixels"
			},
			display_width_pixels = 47,
			display_height_pixels = 14,
			draw_function="display_lfo2_mode",
			gesture_function="recognize_gesture_lfo2_mode",
			values={
				"/custom_properties/lfo2_mode",
			},
			-- ui_text = "Change LFO 2 Mode Selection"
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/LFOs/Lamp_2",
			},
			value="/custom_properties/lfo2_lamp",
			-- ui_name = "LFO 2 Lamp"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- Chours
		-- ui_group = "Chorus"
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_enable"
			-- ui_name = "Chorus Enable"
			-- short_ui_name = "Chor E"
			-- shortest_ui_name = "CE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_delay",
			-- ui_name = "Chorus Delay"
			-- short_ui_name = "C Delay"
			-- shortest_ui_name = "CDel"
			-- min = 0
            -- max = 30
            -- decimals = 2
            -- units = "ms"
			-- iir = 0.012
			-- default = 10
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_rate",
			-- ui_name = "Chorus Rate"
			-- short_ui_name = "C Rate"
			-- shortest_ui_name = "CRte"
			-- data_to_gui = 2*math.pow(10, -1 + 2*data_value)
			-- gui_to_data = (math.log10(gui_value/2) + 1)/2
            -- decimals = 2
            -- units = "Hz"
			-- iir = 0.012
			-- default = 0.5
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_depth",
			-- ui_name = "Chorus Depth"
			-- short_ui_name = "C Depth"
			-- shortest_ui_name = "CDpt"
			-- min = 0
            -- max = 100
            -- decimals = 1
            -- units = "%"
			-- iir = 0.012
			-- default = 10
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_feedback",
			-- ui_name = "Chorus Feedback"
			-- short_ui_name = "C Fdbk"
			-- shortest_ui_name = "CFb"
			-- min = -90
            -- max = 90
            -- decimals = 1
            -- units = "%"
			-- iir = 0.012
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_mix",
			-- ui_name = "Chorus Mix"
			-- short_ui_name = "C Mix"
			-- shortest_ui_name = "CMix"
			-- min = 0
            -- max = 100
            -- decimals = 1
			-- units = "%"
			-- iir = 0.012
			-- default = 25
		--},
		-- Phaser
		-- ui_group = "Phaser"
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_enable"
			-- ui_name = "Phaser Enable"
			-- short_ui_name = "Phsr E"
			-- shortest_ui_name = "PE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_notches",
			-- ui_name = "Phaser Number of Notches"
			-- short_ui_name = "P Notch"
			-- shortest_ui_name = "PN"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "6"
			-- default = 2
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_width",
			-- ui_name = "Phaser Notch Width"
			-- short_ui_name = "P Width"
			-- shortest_ui_name = "PNW"
			-- data_to_gui = 8*math.pow(10, 1 + 2*data_value)
			-- gui_to_data = (math.log10(gui_value/8) - 1)/2
			-- units = "Hz"
			-- decimals = 1
			-- default = 0.5
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_frequency",
			-- ui_name = "Phaser Frequency"
			-- short_ui_name = "P Freq"
			-- shortest_ui_name = "PF"
			-- data_to_gui = 1.6*math.pow(10, 1 + 3.096910013008056*data_value)
			-- gui_to_data = (math.log10(gui_value/1.6) - 1)/3.096910013008056
			-- units = "Hz"
			-- decimals = 0
			-- default = 0.25
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_mod_amount",
			-- ui_name = "Phaser Modulation Amount"
			-- short_ui_name = "P MA"
			-- shortest_ui_name = "PMA"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 75
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_feedback",
			-- ui_name = "Phaser Feedback"
			-- short_ui_name = "P Fdbk"
			-- shortest_ui_name = "PF"
			-- min = 0
			-- max = 98
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_rate",
			-- ui_name = "Phaser Modulation Rate"
			-- short_ui_name = "P Rate"
			-- shortest_ui_name = "PR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 7
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_offset",
			-- ui_name = "Phaser Phase Offset"
			-- short_ui_name = "P Offset"
			-- shortest_ui_name = "PPO"
			-- min = 0
			-- max = 360
			-- decimals = 1
			-- units = "degrees"
			-- default = 90
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_mix",
			-- ui_name = "Phaser Mix"
			-- short_ui_name = "P Mix"
			-- shortest_ui_name = "PM"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- iir = 0.012
	    --},
		-- Distortion
		-- ui_group = "Distortion"
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_enable"
			-- ui_name = "Distortion Enable"
			-- short_ui_name = "Dist E"
			-- shortest_ui_name = "DE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_drive",
			-- ui_name = "Distortion Drive"
			-- short_ui_name = "D Drive"
			-- shortest_ui_name = "DDrv"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_low_cut",
			-- ui_name = "Distortion Low Cut"
			-- short_ui_name = "D Low C"
			-- shortest_ui_name = "DLC"
			-- data_to_gui = 2*math.pow(10, 1 + 3*data_value)
			-- gui_to_data = (math.log10(gui_value/2) - 1)/3
			-- decimals = 1
			-- units = "Hz"
			-- decimals = 1
			-- default = 0.0
			-- iir = 0.012
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_high_cut",
			-- ui_name = "Distortion High Cut"
			-- short_ui_name = "D High C"
			-- shortest_ui_name = "DHC"
			-- data_to_gui = 2*math.pow(10, 1 + 3*data_value)
			-- gui_to_data = (math.log10(gui_value/2) - 1)/3
			-- decimals = 1
			-- units = "Hz"
			-- decimals = 1
			-- default = 1.0
			-- iir = 0.012
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_type",
			-- ui_name = "Distortion Type"
			-- short_ui_name = "D Type"
			-- shortest_ui_name = "DTyp"
			-- ui_selector_text = "Saturate"
			-- ui_selector_text = "Soft Clip"
			-- ui_selector_text = "Hard Clip"
			-- ui_selector_text = "Fold Back"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Decimate"
			-- ui_selector_text = "Quantize"
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_level",
			-- ui_name = "Distortion Level"
			-- short_ui_name = "D Level"
			-- shortest_ui_name = "DLev"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_mix",
			-- ui_name = "Distortion Mix"
			-- short_ui_name = "D Mix"
			-- shortest_ui_name = "DMix"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- iir = 0.012
		--},
		-- Delay
		-- ui_group = "Delay"
		--jbox.number{
			-- value = "/custom_properties/fx_delay_enable"
			-- ui_name = "Delay Enable"
			-- short_ui_name = "Delay E"
			-- shortest_ui_name = "DE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_mode",
			-- ui_name = "Delay Mode"
			-- short_ui_name = "Dl Mode"
			-- shortest_ui_name = "DlM"
			-- min = 0
			-- max = 100
			-- units = "% Ping Pong Spread"
			-- min_text = "Normal"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_time",
			-- ui_name = "Delay Time"
			-- short_ui_name = "Dl Time"
			-- shortest_ui_name = "DlT"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "12.5 ms"
			-- ui_selector_text = "8.0 ms"
			-- default = 7
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_tone",
			-- ui_name = "Delay Tone"
			-- short_ui_name = "Dl Tone"
			-- shortest_ui_name = "DlT"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_drive",
			-- ui_name = "Delay Drive"
			-- short_ui_name = "Dl Drive"
			-- shortest_ui_name = "DlD"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_feedback",
			-- ui_name = "Delay Feedback"
			-- short_ui_name = "Dl Fdbk"
			-- shortest_ui_name = "DlF"
			-- min = 0
			-- max = 95
			-- units = "%"
			-- decimals = 1
			-- default = 39
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_mod_amount",
			-- ui_name = "Delay Modulation Amount"
			-- short_ui_name = "Dl MA"
			-- shortest_ui_name = "DlMA"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 20
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_mod_rate",
			-- ui_name = "Delay Modulation Rate"
			-- short_ui_name = "Dl MR"
			-- shortest_ui_name = "DlMR"
			-- data_to_gui = 2*math.pow(10, -1 + 2*data_value)
			-- gui_to_data = (math.log10(gui_value/2) + 1)/2
			-- decimals = 2
			-- units = "Hz"
			-- default = 0.215682
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_mix",
			-- ui_name = "Delay Mix"
			-- short_ui_name = "Dl Mix"
			-- shortest_ui_name = "DlM"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 25
			-- iir = 0.012
	    --},
		-- Reverb
		-- ui_group = "Reverb"
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_enable"
			-- ui_name = "Reverb Enable"
			-- short_ui_name = "Rev E"
			-- shortest_ui_name = "RE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_low_time",
			-- ui_name = "Reverb Low Time"
			-- short_ui_name = "Rev LT"
			-- shortest_ui_name = "RLT"
			-- data_to_gui = 0.5*math.pow(2, 6*data_value)
			-- gui_to_data = math.log10(gui_value/0.5)/math.log10(2)/6
			-- decimals = 1
			-- units = "s"
			-- iir = 0.012
			-- default = 0.597494
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_mid_time",
			-- ui_name = "Reverb Mid Time"
			-- short_ui_name = "Rev MT"
			-- shortest_ui_name = "RMT"
			-- data_to_gui = 0.5*math.pow(2, 6*data_value)
			-- gui_to_data = math.log10(gui_value/0.5)/math.log10(2)/6
			-- decimals = 1
			-- units = "s"
			-- iir = 0.012
			-- default = 0.5
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_crossover",
			-- ui_name = "Reverb Low-Mid Crossover"
			-- short_ui_name = "Rev LMC"
			-- shortest_ui_name = "RLMC"
			-- data_to_gui = 50*math.pow(10, 0 + 1.301029995663981*data_value)
			-- gui_to_data = (math.log10(gui_value/50) + 0)/1.301029995663981
			-- decimals = 1
			-- units = "Hz"
			-- iir = 0.012
			-- default = 0.880939
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_damping",
			-- ui_name = "Reverb Damping"
			-- short_ui_name = "Rev D"
			-- shortest_ui_name = "RD"
			-- data_to_gui = 1.5*math.pow(10, 0 + 1.166331421766525*data_value)
			-- gui_to_data = (math.log10(gui_value/1.5) + 0)/1.166331421766525
			-- decimals = 1
			-- units = "kHz"
			-- iir = 0.012
			-- default = 0.5162
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_delay",
			-- ui_name = "Reverb Input Delay"
			-- short_ui_name = "Rev ID"
			-- shortest_ui_name = "RID"
			-- min = 0
			-- max = 250
			-- decimals = 1
			-- units = "ms"
			-- default = 20
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_mod_amount",
			-- ui_name = "Reverb Modulation Amount"
			-- short_ui_name = "Rev MA"
			-- shortest_ui_name = "RMA"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 38
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_mod_rate",
			-- ui_name = "Reverb Modulation Rate"
			-- short_ui_name = "Rev MR"
			-- shortest_ui_name = "RMR"
			-- data_to_gui = 5*math.pow(10, -1 + 1.602059991327963*data_value)
			-- gui_to_data = (math.log10(gui_value/5) + 1)/1.602059991327963
			-- decimals = 2
			-- units = "Hz"
			-- default = 0.440598
			-- iir = 0.012
	    --},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_mix",
			-- ui_name = "Reverb Mix"
			-- short_ui_name = "Rev M"
			-- shortest_ui_name = "RM"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 25
			-- iir = 0.012
	    --},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Oscillator_1/Frequency_Mod_1_Selection/Display/Display/Pixels",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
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
			-- ui_text = "Change Effects Ordering"
			-- ui_text = "Change Chorus Effect Enable"
			-- ui_text = "Change Distortion Effect Enable"
			-- ui_text = "Change Phaser Effect Enable"
			-- ui_text = "Change Delay Effect Enable"
			-- ui_text = "Change Reverb Effect Enable"
        },
		--jbox.number{
			-- value = "/custom_properties/fx_chorus_slot"
			-- ui_name = "Chorus Slot"
			-- min = 0
			-- max = 4
			-- stepped = true
            -- default = 0
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_slot"
			-- ui_name = "Phaser Slot"
			-- min = 0
			-- max = 4
			-- stepped = true
            -- default = 1
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_distortion_slot"
			-- ui_name = "Distortion Slot"
			-- min = 0
			-- max = 4
			-- stepped = true
            -- default = 2
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_slot"
			-- ui_name = "Delay Slot"
			-- min = 0
			-- max = 4
			-- stepped = true
            -- default = 3
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_slot"
			-- ui_name = "Reverb Slot"
			-- min = 0
			-- max = 4
			-- stepped = true
            -- default = 4
			-- midi_cc = none
		--},
		-- ui_group = "none"
        --jbox.sample{
			-- value="/custom_properties/sine_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/sine_native_object",
            -- callback = sine_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/tri_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/tri_native_object",
            -- callback = tri_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/saw_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/saw_native_object",
            -- callback = saw_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/rect_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/rect_native_object",
            -- callback = rect_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/var_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/var_native_object",
            -- callback = var_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/lfo_sample",
		--},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/Placeholder",
			},
		},
		-- Oscillator 1 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/CV_Out_Sine",
			},
			socket = "/cv_outputs/cv_out_osc1_sine",
			-- ui_name = "CV Output OSC1 Sine"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/Audio_Out_Sine",
			},
			socket = "/audio_outputs/audio_out_osc1_sine",
			-- ui_name = "Audio Output OSC1 Sine"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/CV_Out_Tri",
			},
			socket = "/cv_outputs/cv_out_osc1_triangular",
			-- ui_name = "CV Output OSC1 Triangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/Audio_Out_Tri",
			},
			socket = "/audio_outputs/audio_out_osc1_triangular",
			-- ui_name = "Audio Output OSC1 Triangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/CV_Out_Saw",
			},
			socket = "/cv_outputs/cv_out_osc1_sawtooth",
			-- ui_name = "CV Output OSC1 Sawtooth"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/Audio_Out_Saw",
			},
			socket = "/audio_outputs/audio_out_osc1_sawtooth",
			-- ui_name = "Audio Output OSC1 Sawtooth"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/CV_Out_Rect",
			},
			socket = "/cv_outputs/cv_out_osc1_rectangular",
			-- ui_name = "CV Output OSC1 Rectangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/Audio_Out_Rect",
			},
			socket = "/audio_outputs/audio_out_osc1_rectangular",
			-- ui_name = "Audio Output OSC1 Rectangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/CV_Out_Var",
			},
			socket = "/cv_outputs/cv_out_osc1_variable",
			-- ui_name = "CV Output OSC1 VK-1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_1/Audio_Out_Var",
			},
			socket = "/audio_outputs/audio_out_osc1_variable",
			-- ui_name = "Audio Output OSC1 VK-1"
		},
		-- Oscilator 1 Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Frequency",
			},
			socket = "/cv_inputs/cv_in_osc1_frequency",
			-- ui_name = "CV Input OSC1 Frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Frequency_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_frequency",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Frequency",
			},
			socket = "/audio_inputs/audio_in_osc1_frequency",
			-- ui_name = "Audio Input OSC1 Frequency"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Frequency_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc1_frequency_trim",
			-- ui_name = "Audio Input OSC1 Frequency Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Linear_FM",
			},
			socket = "/cv_inputs/cv_in_osc1_linear_fm",
			-- ui_name = "CV Input OSC1 Linear FM"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Linear_FM_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_linear_fm",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Linear_FM",
			},
			socket = "/audio_inputs/audio_in_osc1_linear_fm",
			-- ui_name = "Audio Input OSC1 Linear FM"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Linear_FM_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc1_linear_fm_trim",
			-- ui_name = "Audio Input OSC1 Linear FM Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Shape",
			},
			socket = "/cv_inputs/cv_in_osc1_shape",
			-- ui_name = "CV Input OSC1 Shape"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/CV_In_Shape_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_shape",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Shape",
			},
			socket = "/audio_inputs/audio_in_osc1_shape",
			-- ui_name = "Audio Input OSC1 Shape"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_1/Audio_In_Shape_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc1_shape_trim",
			-- ui_name = "Audio Input OSC1 Shape Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		-- Oscillator 2 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/CV_Out_Sine",
			},
			socket = "/cv_outputs/cv_out_osc2_sine",
			-- ui_name = "CV Output OSC2 Sine"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/Audio_Out_Sine",
			},
			socket = "/audio_outputs/audio_out_osc2_sine",
			-- ui_name = "Audio Output OSC2 Sine"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/CV_Out_Tri",
			},
			socket = "/cv_outputs/cv_out_osc2_triangular",
			-- ui_name = "CV Output OSC2 Triangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/Audio_Out_Tri",
			},
			socket = "/audio_outputs/audio_out_osc2_triangular",
			-- ui_name = "Audio Output OSC2 Triangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/CV_Out_Saw",
			},
			socket = "/cv_outputs/cv_out_osc2_sawtooth",
			-- ui_name = "CV Output OSC2 Sawtooth"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/Audio_Out_Saw",
			},
			socket = "/audio_outputs/audio_out_osc2_sawtooth",
			-- ui_name = "AudioCV Output OSC2 Sawtooth"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/CV_Out_Rect",
			},
			socket = "/cv_outputs/cv_out_osc2_rectangular",
			-- ui_name = "CV Output OSC2 Rectangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/Audio_Out_Rect",
			},
			socket = "/audio_outputs/audio_out_osc2_rectangular",
			-- ui_name = "Audio Output OSC2 Rectangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/CV_Out_Var",
			},
			socket = "/cv_outputs/cv_out_osc2_variable",
			-- ui_name = "CV Output OSC2 VK-1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_2/Audio_Out_Var",
			},
			socket = "/audio_outputs/audio_out_osc2_variable",
			-- ui_name = "Audio Output OSC2 VK-1"
		},
		-- Oscilator 2 Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Frequency",
			},
			socket = "/cv_inputs/cv_in_osc2_frequency",
			-- ui_name = "CV Input OSC2 Frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Frequency_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_frequency",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Frequency",
			},
			socket = "/audio_inputs/audio_in_osc2_frequency",
			-- ui_name = "Audio Input OSC2 Frequency"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Frequency_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc2_frequency_trim",
			-- ui_name = "Audio Input OSC2 Frequency Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Linear_FM",
			},
			socket = "/cv_inputs/cv_in_osc2_linear_fm",
			-- ui_name = "CV Input OSC2 Linear FM"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Linear_FM_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_linear_fm",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Linear_FM",
			},
			socket = "/audio_inputs/audio_in_osc2_linear_fm",
			-- ui_name = "Audio Input OSC2 Linear FM"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Linear_FM_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc2_linear_fm_trim",
			-- ui_name = "Audio Input OSC2 Linear FM Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Shape",
			},
			socket = "/cv_inputs/cv_in_osc2_shape",
			-- ui_name = "CV Input OSC2 Shape"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/CV_In_Shape_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_shape",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Shape",
			},
			socket = "/audio_inputs/audio_in_osc2_shape",
			-- ui_name = "Audio Input OSC2 Shape"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_2/Audio_In_Shape_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc2_shape_trim",
			-- ui_name = "Audio Input OSC2 Shape Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		-- Oscillator 3 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/CV_Out_Sine",
			},
			socket = "/cv_outputs/cv_out_osc3_sine",
			-- ui_name = "CV Output OSC3 Sine"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/Audio_Out_Sine",
			},
			socket = "/audio_outputs/audio_out_osc3_sine",
			-- ui_name = "Audio Output OSC3 Sine"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/CV_Out_Tri",
			},
			socket = "/cv_outputs/cv_out_osc3_triangular",
			-- ui_name = "CV Output OSC3 Triangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/Audio_Out_Tri",
			},
			socket = "/audio_outputs/audio_out_osc3_triangular",
			-- ui_name = "Audio Output OSC3 Triangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/CV_Out_Saw",
			},
			socket = "/cv_outputs/cv_out_osc3_sawtooth",
			-- ui_name = "CV Output OSC3 Sawtooth"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/Audio_Out_Saw",
			},
			socket = "/audio_outputs/audio_out_osc3_sawtooth",
			-- ui_name = "Audio Output OSC3 Sawtooth"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/CV_Out_Rect",
			},
			socket = "/cv_outputs/cv_out_osc3_rectangular",
			-- ui_name = "CV Output OSC3 Rectangular"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/Audio_Out_Rect",
			},
			socket = "/audio_outputs/audio_out_osc3_rectangular",
			-- ui_name = "Audio Output OSC3 Rectangular"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/CV_Out_Var",
			},
			socket = "/cv_outputs/cv_out_osc3_variable",
			-- ui_name = "CV Output OSC3 VK-1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Oscillator_3/Audio_Out_Var",
			},
			socket = "/audio_outputs/audio_out_osc3_variable",
			-- ui_name = "Audio Output OSC3 VK-1"
		},
		-- Oscilator 3 Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Frequency",
			},
			socket = "/cv_inputs/cv_in_osc3_frequency",
			-- ui_name = "CV Input OSC3 Frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Frequency_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_frequency",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Frequency",
			},
			socket = "/audio_inputs/audio_in_osc3_frequency",
			-- ui_name = "Audio Input OSC3 Frequency"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Frequency_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc3_frequency_trim",
			-- ui_name = "Audio Input OSC3 Frequency Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Linear_FM",
			},
			socket = "/cv_inputs/cv_in_osc3_linear_fm",
			-- ui_name = "CV Input OSC3 Linear FM"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Linear_FM_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_linear_fm",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Linear_FM",
			},
			socket = "/audio_inputs/audio_in_osc3_linear_fm",
			-- ui_name = "Audio Input OSC3 Linear FM"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Linear_FM_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc3_linear_fm_trim",
			-- ui_name = "Audio Input OSC3 Linear FM Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Shape",
			},
			socket = "/cv_inputs/cv_in_osc3_shape",
			-- ui_name = "CV Input OSC3 Shape"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/CV_In_Shape_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_shape",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Shape",
			},
			socket = "/audio_inputs/audio_in_osc3_shape",
			-- ui_name = "Audio Input OSC3 Shape"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Oscillator_3/Audio_In_Shape_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_osc3_shape_trim",
			-- ui_name = "Audio Input OSC3 Shape Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		-- Mixer Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_mixer_1",
			-- ui_name = "CV Output Mixer 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_mixer_2",
			-- ui_name = "CV Output Mixer 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_mixer_1",
			-- ui_name = "Audio Output Mixer 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_mixer_2",
			-- ui_name = "Audio Output Mixer 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/Pink_Noise",
			},
			socket = "/audio_outputs/audio_out_pink_noise",
			-- ui_name = "Audio Output Pink Noise"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mixer/White_Noise",
			},
			socket = "/audio_outputs/audio_out_white_noise",
			-- ui_name = "Audio Output White Noise"
		},
		-- Filter Outputs
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Filter/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_filter_1",
			-- ui_name = "Audio Output Filter 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Filter/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_filter_2",
			-- ui_name = "Audio Output Filter 2"
		},
		-- Filter Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/CV_In_Frequency",
			},
			socket = "/cv_inputs/cv_in_filter_frequency",
			-- ui_name = "CV Input Filter Frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/CV_In_Frequency_Trim",
			},
			socket = "/cv_inputs/cv_in_filter_frequency",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Frequency",
			},
			socket = "/audio_inputs/audio_in_filter_frequency",
			-- ui_name = "Audio Input Filter Frequency"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Frequency_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_filter_frequency_trim",
			-- ui_name = "Audio Input Filter Frequency Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/CV_In_Resonance",
			},
			socket = "/cv_inputs/cv_in_filter_resonance",
			-- ui_name = "CV Input Filter Resonance"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/CV_In_Resonance_Trim",
			},
			socket = "/cv_inputs/cv_in_filter_resonance",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Resonance",
			},
			socket = "/audio_inputs/audio_in_filter_resonance",
			-- ui_name = "Audio Input Filter Resonance"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Resonance_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_filter_resonance_trim",
			-- ui_name = "Audio Input Filter Resonance Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Signal_1",
			},
			socket = "/audio_inputs/audio_in_filter_signal_1",
			-- ui_name = "Audio Input Filter Signal 1"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Filter/Audio_In_Signal_2",
			},
			socket = "/audio_inputs/audio_in_filter_signal_2",
			-- ui_name = "Audio Input Filter Signal 2"
		},
		-- Envelope 1 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Envelope_1/CV_Out_EG",
			},
			socket = "/cv_outputs/cv_out_envelope_1",
			-- ui_name = "CV Output Envelope 1"
		},
		-- Envelope 2 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Envelope_2/CV_Out_EG",
			},
			socket = "/cv_outputs/cv_out_envelope_2",
			-- ui_name = "CV Output Envelope 2"
		},
		-- Amp Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Amp/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_amp_1",
			-- ui_name = "CV Output Amp 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Amp/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_amp_1",
			-- ui_name = "Audio Output Amp 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Amp/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_amp_2",
			-- ui_name = "CV Output Amp 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Amp/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_amp_2",
			-- ui_name = "Audio Output Amp 2"
		},
		-- Amp Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Control",
			},
			socket = "/cv_inputs/cv_in_amp_control",
			-- ui_name = "CV Input Amp Control"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Control_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/cv_in_amp_control_trim",
			-- ui_name = "CV Input Amp Control Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Control",
			},
			socket = "/audio_inputs/audio_in_amp_control",
			-- ui_name = "Audio Input Amp Control"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Control_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_amp_control_trim",
			-- ui_name = "Audio Input Amp Control Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Pan",
			},
			socket = "/cv_inputs/cv_in_amp_pan",
			-- ui_name = "CV Input Amp Pan"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Pan_Trim",
			},
			socket = "/cv_inputs/cv_in_amp_pan",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Pan",
			},
			socket = "/audio_inputs/audio_in_amp_pan",
			-- ui_name = "Audio Input Amp Pan"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Pan_Trim",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/audio_in_amp_pan_trim",
			-- ui_name = "Audio Input Amp Pan Trim"
			-- min = 0
			-- max = 127
			-- decimals = 0
			-- default = 127
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Signal_1",
			},
			socket = "/cv_inputs/cv_in_amp_signal_1",
			-- ui_name = "CV Input Amp Signal 1"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Signal_1",
			},
			socket = "/audio_inputs/audio_in_amp_signal_1",
			-- ui_name = "Audio Input Amp Signal 1"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/CV_In_Signal_2",
			},
			socket = "/cv_inputs/cv_in_amp_signal_2",
			-- ui_name = "CV Input Amp Signal 2"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_Amp/Audio_In_Signal_2",
			},
			socket = "/audio_inputs/audio_in_amp_signal_2",
			-- ui_name = "Audio Input Amp Signal 2"
		},
		-- Performance CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Gate",
			},
			socket = "/cv_inputs/cv_in_gate",
			-- ui_name = "CV Input Gate"
            -- routing_target = gate
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Note",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
            -- routing_target = pitch
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_PW",
			},
			socket = "/cv_inputs/cv_in_pw",
			-- ui_name = "CV Input Pitch Bend"
            -- value = "/custom_properties/pitch_bend"
            -- routing_target = pitch_wheel
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_PW_Trim",
			},
			socket = "/cv_inputs/cv_in_pw",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_MW",
			},
			socket = "/cv_inputs/cv_in_mw",
			-- ui_name = "CV Input Mod Wheel"
            -- value = "/custom_properties/mod_wheel"
            -- routing_target = mod_wheel
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_MW_Trim",
			},
			socket = "/cv_inputs/cv_in_mw",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_AT",
			},
			socket = "/cv_inputs/cv_in_at",
			-- ui_name = "CV Input Aftertouch"
            -- value = "/custom_properties/aftertouch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_AT_Trim",
			},
			socket = "/cv_inputs/cv_in_at",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Sust",
			},
			socket = "/cv_inputs/cv_in_sust",
			-- ui_name = "CV Input Sustain Pedal"
            -- value = "/custom_properties/sustain_pedal"
		},
		-- General Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_general_1",
			-- ui_name = "CV Input General 1"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_2",
			},
			socket = "/cv_inputs/cv_in_general_2",
			-- ui_name = "CV Input General 2"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_3",
			},
			socket = "/cv_inputs/cv_in_general_3",
			-- ui_name = "CV Input General 3"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_4",
			},
			socket = "/cv_inputs/cv_in_general_4",
			-- ui_name = "CV Input General 4"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_5",
			},
			socket = "/cv_inputs/cv_in_general_5",
			-- ui_name = "CV Input General 5"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/CV_In_6",
			},
			socket = "/cv_inputs/cv_in_general_6",
			-- ui_name = "CV Input General 6"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_1",
			},
			socket = "/audio_inputs/audio_in_general_1",
			-- ui_name = "Audio Input General 1"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_2",
			},
			socket = "/audio_inputs/audio_in_general_2",
			-- ui_name = "Audio Input General 2"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_3",
			},
			socket = "/audio_inputs/audio_in_general_3",
			-- ui_name = "Audio Input General 3"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_4",
			},
			socket = "/audio_inputs/audio_in_general_4",
			-- ui_name = "Audio Input General 4"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_5",
			},
			socket = "/audio_inputs/audio_in_general_5",
			-- ui_name = "Audio Input General 5"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/In_Sockets_General/Audio_In_6",
			},
			socket = "/audio_inputs/audio_in_general_6",
			-- ui_name = "Audio Input General 6"
		},
		-- Mod Bus Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mod_Bus/CV_Out_Mod_Bus_1",
			},
			socket = "/cv_outputs/cv_out_mod_bus_1",
			-- ui_name = "CV Output Mod Bus 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mod_Bus/CV_Out_Mod_Bus_2",
			},
			socket = "/cv_outputs/cv_out_mod_bus_2",
			-- ui_name = "CV Output Mod Bus 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mod_Bus/Audio_Out_Mod_Bus_1",
			},
			socket = "/audio_outputs/audio_out_mod_bus_1",
			-- ui_name = "Audio Output Mod Bus 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_Mod_Bus/Audio_Out_Mod_Bus_2",
			},
			socket = "/audio_outputs/audio_out_mod_bus_2",
			-- ui_name = "Audio Output Mod Bus 2"
		},
		-- LFO 1 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_Sine",
			},
			socket = "/cv_outputs/cv_out_lfo_1_sine",
			-- ui_name = "CV Output LFO 1 Sine"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_Tri",
			},
			socket = "/cv_outputs/cv_out_lfo_1_tri",
			-- ui_name = "CV Output LFO 1 Triangle"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_Ramp",
			},
			socket = "/cv_outputs/cv_out_lfo_1_ramp",
			-- ui_name = "CV Output LFO 1 Ramp"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_Saw",
			},
			socket = "/cv_outputs/cv_out_lfo_1_saw",
			-- ui_name = "CV Output LFO 1 Saw"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_Sqr",
			},
			socket = "/cv_outputs/cv_out_lfo_1_sqr",
			-- ui_name = "CV Output LFO 1 Square"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_SH_1",
			},
			socket = "/cv_outputs/cv_out_lfo_1_sh_1",
			-- ui_name = "CV Output LFO 1 Sample and Hold 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_1/CV_Out_SH_2",
			},
			socket = "/cv_outputs/cv_out_lfo_1_sh_2",
			-- ui_name = "CV Output LFO 1 Sample and Hold 2"
		},
		-- LFO 2 Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_Sine",
			},
			socket = "/cv_outputs/cv_out_lfo_2_sine",
			-- ui_name = "CV Output LFO 2 Sine"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_Tri",
			},
			socket = "/cv_outputs/cv_out_lfo_2_tri",
			-- ui_name = "CV Output LFO 2 Triangle"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_Ramp",
			},
			socket = "/cv_outputs/cv_out_lfo_2_ramp",
			-- ui_name = "CV Output LFO 2 Ramp"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_Saw",
			},
			socket = "/cv_outputs/cv_out_lfo_2_saw",
			-- ui_name = "CV Output LFO 2 Saw"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_Sqr",
			},
			socket = "/cv_outputs/cv_out_lfo_2_sqr",
			-- ui_name = "CV Output LFO 2 Square"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_SH_1",
			},
			socket = "/cv_outputs/cv_out_lfo_2_sh_1",
			-- ui_name = "CV Output LFO 2 Sample and Hold 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Out_Sockets_LFO_2/CV_Out_SH_2",
			},
			socket = "/cv_outputs/cv_out_lfo_2_sh_2",
			-- ui_name = "CV Output LFO 2 Sample and Hold 2"
		},
	    --jbox.number{
			-- value = "/custom_properties/version",
			-- ui_name = "Version"
			-- ui_selector_text = "1"
            -- ui_selector_text = "2"
            -- default = 0
            -- midi_cc = none
		--},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Oscillator_1/Tracking",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/osc1_tracking",
			-- ui_name = "Oscillator 1 Tracking"
			-- min = 0.99
			-- max = 1.01
			-- decimals = 4
			-- default = 1.0
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Oscillator_2/Tracking",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/osc2_tracking",
			-- ui_name = "Oscillator 2 Tracking"
			-- min = 0.99
			-- max = 1.01
			-- decimals = 4
			-- default = 1.0
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Oscillator_3/Tracking",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/osc3_tracking",
			-- ui_name = "Oscillator 3 Tracking"
			-- min = 0.99
			-- max = 1.01
			-- decimals = 4
			-- default = 1.0
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Settings/Drive_CPU",
				boundaries={left=-6, right=6, bottom=-10, top=7},
			},
			value = "/custom_properties/drive_cpu",
			-- ui_name = "Drive CPU Usage"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "Medium"
			-- ui_selector_text = "High"
			-- default = 0
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Settings_Oscillators/OSC_CPU",
				boundaries={left=-6, right=6, bottom=-10, top=7},
			},
			value = "/custom_properties/osc_cpu",
			-- ui_name = "Oscillator CPU Usage"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "Medium"
			-- ui_selector_text = "High"
			-- default = 1
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Settings_Oscillators/OSC_Mode",
				boundaries={left=-6, right=6, bottom=-10, top=7},
			},
			value = "/custom_properties/osc_mode",
			-- ui_name = "Oscillator Mode"
			-- ui_selector_text = "Clean"
			-- ui_selector_text = "Mini"
			-- ui_selector_text = "921"
			-- default = 1
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Oscillators/OSC_Jitter",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/osc_jitter",
			-- ui_name = "Oscillator Jitter"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 40
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Oscillators/OSC_Drift",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/osc_drift",
			-- ui_name = "Oscillator Drift"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 40
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Filter/Drive",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/filters_drive",
			-- ui_name = "Filters Drive"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 25
			-- midi_cc = none
			-- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Filter/Compensation",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/filters_compensation",
			-- ui_name = "Filters Resonance Compensation"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 25
			-- midi_cc = none
			-- iir = 0.012
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Mixer/Drive_Mode",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/mixer_drive_mode",
			-- ui_name = "Drive Mode"
			-- ui_selector_text = "Saturation"
			-- ui_selector_text = "Soft Clip"
			-- ui_selector_text = "CP-3 Negative"
			-- ui_selector_text = "CP-3 Positive"
			-- default = 0
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Settings_Amp/Drive_Mode",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value = "/custom_properties/amp_drive_mode",
			-- ui_name = "Drive Mode"
			-- ui_selector_text = "Saturation"
			-- ui_selector_text = "Soft Clip"
			-- ui_selector_text = "CP-3 Negative"
			-- ui_selector_text = "CP-3 Positive"
			-- default = 0
			-- midi_cc = none
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
        jbox.sequence_meter{
			graphics={
				main_node="/root/Note_On_LED"
			},
			value = "/custom_properties/note_on",
        },
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/Patch_Display",
				boundaries={left=-45, right=45, bottom=-6, top=6}
			},
			text_style = "Small LCD font",
			fg_color = {255, 50, 25, 255},
			loader_alt_color = {0,0,0},
			center = true,
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}
