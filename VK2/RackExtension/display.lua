-- VK-2 Viking Synthesizer Display Script
-- Copyright 2016 Blamsoft, Inc.
format_version = "1.0"

local bend_range_offsets = {
    bend_range_offset = 1,
}

local effects_offsets = {
    fx_chorus_enable_offset = 1,
    fx_distortion_enable_offset = 2,
    fx_phaser_enable_offset = 3,
    fx_delay_enable_offset = 4,
    fx_reverb_enable_offset = 5,
    fx_chorus_slot_offset = 6,
    fx_distortion_slot_offset = 7,
    fx_phaser_slot_offset = 8,
    fx_delay_slot_offset = 9,
    fx_reverb_slot_offset = 10,
}

local env1_mode_selection_offsets = {
    env1_mode_selection_offset = 1,
}

local env2_mode_selection_offsets = {
    env2_mode_selection_offset = 1,
}

local filters_hp_poles_offsets = {
    filters_hp_poles_offset = 1,
}

local filters_lp_poles_offsets = {
    filters_lp_poles_offset = 1,
}

local keyboard_mode_offsets = {
    keyboard_mode_offset = 1,
}

local lfo1_mode_offsets = {
    lfo1_mode_offset = 1,
}

local lfo2_mode_offsets = {
    lfo2_mode_offset = 1,
}

local polyphony_offsets = {
    polyphony_offset = 1,
}

local vk2_popup_button_offsets = {
    osc1_frequency_mod_1_selection_offset = 1,
    osc1_frequency_mod_2_selection_offset = 1,
    osc1_linear_fm_mod_selection_offset = 1,
    osc1_shape_mod_selection_offset = 1,
    osc2_frequency_mod_1_selection_offset = 1,
    osc2_frequency_mod_2_selection_offset = 1,
    osc2_linear_fm_mod_selection_offset = 1,
    osc2_shape_mod_selection_offset = 1,
    osc3_frequency_mod_1_selection_offset = 1,
    osc3_frequency_mod_2_selection_offset = 1,
    osc3_linear_fm_mod_selection_offset = 1,
    osc3_shape_mod_selection_offset = 1,
    filters_frequency_mod_1_selection_offset = 1,
    filters_frequency_mod_2_selection_offset = 1,
    filters_frequency_mod_3_selection_offset = 1,
    amp_control_mod_1_selection_offset = 1,
    amp_control_mod_2_selection_offset = 1,
    amp_pan_mod_selection_offset = 1,
    pitch_mod_selection_offset = 1,
    modbus1_source_selection_offset = 1,
    modbus1_scale_selection_offset = 1,
    modbus2_source_selection_offset = 1,
    modbus2_scale_selection_offset = 1,
}

local vk2_popup_button_stereo_offsets = {
    mix1_selection_offset = 1,
    mix2_selection_offset = 1,
    mix3_selection_offset = 1,
    mix4_selection_offset = 1,
    filters_signal_mod_selection_offset = 1,
    amp_signal_mod_selection_offset = 1,
}

local bend_range_constants = {
    bend_range_min = 0,
    bend_range_max = 24,
}

local effects_constants = {
    fx_chorus_enable_min = 0,
    fx_chorus_enable_max = 1,
    fx_distortion_enable_min = 0,
    fx_distortion_enable_max = 1,
    fx_phaser_enable_min = 0,
    fx_phaser_enable_max = 1,
    fx_delay_enable_min = 0,
    fx_delay_enable_max = 1,
    fx_reverb_enable_min = 0,
    fx_reverb_enable_max = 1,
    fx_chorus_slot_min = 0,
    fx_chorus_slot_max = 4,
    fx_distortion_slot_min = 0,
    fx_distortion_slot_max = 4,
    fx_phaser_slot_min = 0,
    fx_phaser_slot_max = 4,
    fx_delay_slot_min = 0,
    fx_delay_slot_max = 4,
    fx_reverb_slot_min = 0,
    fx_reverb_slot_max = 4,
}

local env1_mode_selection_constants = {
    env1_mode_selection_min = 0,
    env1_mode_selection_max = 10,
}

local env2_mode_selection_constants = {
    env2_mode_selection_min = 0,
    env2_mode_selection_max = 10,
}

local filters_hp_poles_constants = {
    filters_hp_poles_min = 0,
    filters_hp_poles_max = 3,
}

local filters_lp_poles_constants = {
    filters_lp_poles_min = 0,
    filters_lp_poles_max = 3,
}

local keyboard_mode_constants = {
    keyboard_mode_min = 0,
    keyboard_mode_max = 3,
}

local lfo1_mode_constants = {
    lfo1_mode_min = 0,
    lfo1_mode_max = 3,
}

local lfo2_mode_constants = {
    lfo2_mode_min = 0,
    lfo2_mode_max = 3,
}

local polyphony_constants = {
    polyphony_min = 0,
    polyphony_max = 6,
}

local vk2_popup_button_constants = {
    osc1_frequency_mod_1_selection_min = 0,
    osc1_frequency_mod_1_selection_max = 59,
    osc1_frequency_mod_2_selection_min = 0,
    osc1_frequency_mod_2_selection_max = 59,
    osc1_linear_fm_mod_selection_min = 0,
    osc1_linear_fm_mod_selection_max = 59,
    osc1_shape_mod_selection_min = 0,
    osc1_shape_mod_selection_max = 59,
    osc2_frequency_mod_1_selection_min = 0,
    osc2_frequency_mod_1_selection_max = 59,
    osc2_frequency_mod_2_selection_min = 0,
    osc2_frequency_mod_2_selection_max = 59,
    osc2_linear_fm_mod_selection_min = 0,
    osc2_linear_fm_mod_selection_max = 59,
    osc2_shape_mod_selection_min = 0,
    osc2_shape_mod_selection_max = 59,
    osc3_frequency_mod_1_selection_min = 0,
    osc3_frequency_mod_1_selection_max = 59,
    osc3_frequency_mod_2_selection_min = 0,
    osc3_frequency_mod_2_selection_max = 59,
    osc3_linear_fm_mod_selection_min = 0,
    osc3_linear_fm_mod_selection_max = 59,
    osc3_shape_mod_selection_min = 0,
    osc3_shape_mod_selection_max = 59,
    filters_frequency_mod_1_selection_min = 0,
    filters_frequency_mod_1_selection_max = 59,
    filters_frequency_mod_2_selection_min = 0,
    filters_frequency_mod_2_selection_max = 59,
    filters_frequency_mod_3_selection_min = 0,
    filters_frequency_mod_3_selection_max = 59,
    amp_control_mod_1_selection_min = 0,
    amp_control_mod_1_selection_max = 59,
    amp_control_mod_2_selection_min = 0,
    amp_control_mod_2_selection_max = 59,
    amp_pan_mod_selection_min = 0,
    amp_pan_mod_selection_max = 59,
    pitch_mod_selection_min = 0,
    pitch_mod_selection_max = 59,
    modbus1_source_selection_min = 0,
    modbus1_source_selection_max = 59,
    modbus1_scale_selection_min = 0,
    modbus1_scale_selection_max = 59,
    modbus2_source_selection_min = 0,
    modbus2_source_selection_max = 59,
    modbus2_scale_selection_min = 0,
    modbus2_scale_selection_max = 59,
}

local vk2_popup_button_stereo_constants = {
    mix1_selection_min = 0,
    mix1_selection_max = 56,
    mix2_selection_min = 0,
    mix2_selection_max = 56,
    mix3_selection_min = 0,
    mix3_selection_max = 56,
    mix4_selection_min = 0,
    mix4_selection_max = 56,
    filters_signal_mod_selection_min = 0,
    filters_signal_mod_selection_max = 56,
    amp_signal_mod_selection_min = 0,
    amp_signal_mod_selection_max = 56,
}

-- user_code
local red = {r=255, g=50, b=25, a=255}

function draw_effects_item(display_properties, position, name, enabled)
    local x_pixel = math.floor(display_properties.width/2) + 1.5
    local y_pixel = math.floor(10 + position*(display_properties.height-22)/4) + 0.5
    --local x_pixel = display_properties.width/2
    --local y_pixel = 12 + position*(display_properties.height-25)/5
    local pts = {
        --{x=x_pixel-21, y=y_pixel-6},
        --{x=x_pixel-21, y=y_pixel+7},
        --{x=x_pixel+19, y=y_pixel+7},
        --{x=x_pixel+19, y=y_pixel-6},
    }
    -- corner 1
    local x_radius = 3.5
    local y_radius = 3
    for theta = 0,math.pi/2,0.1 do
        pts[#pts+1] = {x=19-x_radius+x_pixel+x_radius*math.cos(theta), y=7-y_radius+y_pixel+y_radius*math.sin(theta)}
    end
    -- corner 2
    for theta = math.pi/2,math.pi,0.1 do
        pts[#pts+1] = {x=-21+x_radius+x_pixel+x_radius*math.cos(theta), y=7-y_radius+y_pixel+y_radius*math.sin(theta)}
    end
    -- corner 3
    for theta = math.pi,3*math.pi/2,0.1 do
        pts[#pts+1] = {x=-21+x_radius+x_pixel+x_radius*math.cos(theta), y=-6+y_radius+y_pixel+y_radius*math.sin(theta)}
    end
    -- corner 4
    for theta = 3*math.pi/2,2*math.pi,0.1 do
        pts[#pts+1] = {x=19-x_radius+x_pixel+x_radius*math.cos(theta), y=-6+y_radius+y_pixel+y_radius*math.sin(theta)}
    end
    if (enabled > 0) then
        jbox_display.draw_rect({left=x_pixel-20, top=y_pixel-6, right=x_pixel+20, bottom=y_pixel+7}, {r=red.r, g=red.g, b=red.b, a=60})
        jbox_display.draw_lines(pts, red, "closed", 1.2, "butt", "bevel")
        jbox_display.draw_text({left=x_pixel-20, top=y_pixel-6, right=x_pixel+20, bottom=y_pixel+6}, "center", name, "Small LCD font", red)
    else
        local gray = {r=125, g=125, b=125}
        jbox_display.draw_lines(pts, gray, "closed", 1.2, "butt", "bevel")
        jbox_display.draw_text({left=x_pixel-20, top=y_pixel-6, right=x_pixel+20, bottom=y_pixel+6}, "center", name, "Small LCD font", gray)
    end
end

function display_effects(property_values, display_properties, dirty_rect)
    for i = 0,4 do
        if (property_values[effects_offsets.fx_distortion_slot_offset] == i) then
            draw_effects_item(display_properties, i, "Dist", property_values[effects_offsets.fx_distortion_enable_offset])
        end
        if (property_values[effects_offsets.fx_chorus_slot_offset] == i) then
            draw_effects_item(display_properties, i, "Chorus", property_values[effects_offsets.fx_chorus_enable_offset])
        end
        if (property_values[effects_offsets.fx_reverb_slot_offset] == i) then
            draw_effects_item(display_properties, i, "Reverb", property_values[effects_offsets.fx_reverb_enable_offset])
        end
        if (property_values[effects_offsets.fx_delay_slot_offset] == i) then
            draw_effects_item(display_properties, i, "Delay", property_values[effects_offsets.fx_delay_enable_offset])
        end
        if (property_values[effects_offsets.fx_phaser_slot_offset] == i) then
            draw_effects_item(display_properties, i, "Phaser", property_values[effects_offsets.fx_phaser_enable_offset])
        end
    end
end

function update_effects(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
    local my_slot = 4
    for position = 0,4 do
        local y_bottom_pixel = math.floor(10 + position*(display_properties.height-22)/4) + 0.5 + 8
        if (gesture_info.current_point.y < y_bottom_pixel) then
            my_slot = position
            break
        end
    end
    if (my_slot ~= custom_data.slot) then
        -- current offset
        local current_offset = 0
        if (property_values[effects_offsets.fx_distortion_slot_offset] == custom_data.slot) then
            current_offset = effects_offsets.fx_distortion_slot_offset
        end
        if (property_values[effects_offsets.fx_chorus_slot_offset] == custom_data.slot) then
            current_offset = effects_offsets.fx_chorus_slot_offset
        end
        if (property_values[effects_offsets.fx_delay_slot_offset] == custom_data.slot) then
            current_offset = effects_offsets.fx_delay_slot_offset
        end
        if (property_values[effects_offsets.fx_reverb_slot_offset] == custom_data.slot) then
            current_offset = effects_offsets.fx_reverb_slot_offset
        end
        if (property_values[effects_offsets.fx_phaser_slot_offset] == custom_data.slot) then
            current_offset = effects_offsets.fx_phaser_slot_offset
        end
        -- new offset
        local new_offset = 0
        if (property_values[effects_offsets.fx_distortion_slot_offset] == my_slot) then
            new_offset = effects_offsets.fx_distortion_slot_offset
        end
        if (property_values[effects_offsets.fx_chorus_slot_offset] == my_slot) then
            new_offset = effects_offsets.fx_chorus_slot_offset
        end
        if (property_values[effects_offsets.fx_delay_slot_offset] == my_slot) then
            new_offset = effects_offsets.fx_delay_slot_offset
        end
        if (property_values[effects_offsets.fx_reverb_slot_offset] == my_slot) then
            new_offset = effects_offsets.fx_reverb_slot_offset
        end
        if (property_values[effects_offsets.fx_phaser_slot_offset] == my_slot) then
            new_offset = effects_offsets.fx_phaser_slot_offset
        end
        -- swap
        changes[current_offset] = my_slot
        changes[new_offset] = custom_data.slot
        custom_data.slot = my_slot
        custom_data.order_change = true
    end
    local undo_string = "Change Effects Ordering"
    return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function release_effects(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
    local undo_string = "Change Effects Ordering"
    if (custom_data.order_change == false) then
        if (property_values[effects_offsets.fx_distortion_slot_offset] == custom_data.slot) then
            changes[effects_offsets.fx_distortion_enable_offset] = math.mod(property_values[effects_offsets.fx_distortion_enable_offset]+1, 2)
            undo_string = "Change Distortion Effect Enable"
        end
        if (property_values[effects_offsets.fx_chorus_slot_offset] == custom_data.slot) then
            changes[effects_offsets.fx_chorus_enable_offset] = math.mod(property_values[effects_offsets.fx_chorus_enable_offset]+1, 2)
            undo_string = "Change Chorus Effect Enable"
        end
        if (property_values[effects_offsets.fx_delay_slot_offset] == custom_data.slot) then
            changes[effects_offsets.fx_delay_enable_offset] = math.mod(property_values[effects_offsets.fx_delay_enable_offset]+1, 2)
            undo_string = "Change Delay Effect Enable"
        end
        if (property_values[effects_offsets.fx_reverb_slot_offset] == custom_data.slot) then
            changes[effects_offsets.fx_reverb_enable_offset] = math.mod(property_values[effects_offsets.fx_reverb_enable_offset]+1, 2)
            undo_string = "Change Reverb Effect Enable"
        end
        if (property_values[effects_offsets.fx_phaser_slot_offset] == custom_data.slot) then
            changes[effects_offsets.fx_phaser_enable_offset] = math.mod(property_values[effects_offsets.fx_phaser_enable_offset]+1, 2)
            undo_string = "Change Phaser Effect Enable"
        end
    end
    return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function recognize_gesture_effects(property_values, display_properties, gesture_start_point)
    local my_slot = 4
    for position = 0,4 do
        local y_bottom_pixel = math.floor(10 + position*(display_properties.height-22)/4) + 0.5 + 8
        if (gesture_start_point.y < y_bottom_pixel) then
            my_slot = position
            break
        end
    end
    local gesture_definition = {
        custom_data = {
            slot = my_slot,
            order_change = false,
        },
        handlers = {
            on_update = "update_effects",
            on_release = "release_effects",
        }
    }
    return gesture_definition
end

function display_vk2_popup_button(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	jbox_display.draw_text({left=0, top=top, right=width, bottom=height}, "center", selection_name(property_values[1]), "Small LCD font", red)
end

function display_vk2_popup_button_stereo(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	jbox_display.draw_text({left=0, top=top, right=width, bottom=height}, "center", selection_name_stereo(property_values[1]), "Small LCD font", red)
end

function vk2_popup_button_items(source_select)
	local osc1_items = {
		{name="Sine", checked=source_select==9},
		{name="Triangular", checked=source_select==10},
		{name="Sawtooth", checked=source_select==11},
		{name="Rectangular", checked=source_select==12},
		{name="VK-1", checked=source_select==13},
	}

	local osc2_items = {
		{name="Sine", checked=source_select==15},
		{name="Triangular", checked=source_select==16},
		{name="Sawtooth", checked=source_select==17},
		{name="Rectangular", checked=source_select==18},
		{name="VK-1", checked=source_select==19},
	}

	local osc3_items = {
		{name="Sine", checked=source_select==21},
		{name="Triangular", checked=source_select==22},
		{name="Sawtooth", checked=source_select==23},
		{name="Rectangular", checked=source_select==24},
		{name="VK-1", checked=source_select==25},
	}

	local lfo1_items = {
		{name="Sine", checked=source_select==32},
		{name="Triangular", checked=source_select==33},
		{name="Ramp", checked=source_select==34},
		{name="Sawtooth", checked=source_select==35},
		{name="Square", checked=source_select==36},
		{name="S+H 1", checked=source_select==37},
		{name="S+H 2", checked=source_select==38},
	}

	local lfo2_items = {
		{name="Sine", checked=source_select==40},
		{name="Triangular", checked=source_select==41},
		{name="Ramp", checked=source_select==42},
		{name="Sawtooth", checked=source_select==43},
		{name="Square", checked=source_select==44},
		{name="S+H 1", checked=source_select==45},
		{name="S+H 2", checked=source_select==46},
	}

	local cv_in_items = {
		{name="CV Input 1", checked=source_select==54},
		{name="CV Input 2", checked=source_select==55},
		{name="CV Input 3", checked=source_select==56},
		{name="CV Input 4", checked=source_select==57},
		{name="CV Input 5", checked=source_select==58},
		{name="CV Input 6", checked=source_select==59},
	}

	local audio_in_items = {
		{name="Audio Input 1", checked=source_select==61},
		{name="Audio Input 2", checked=source_select==62},
		{name="Audio Input 3", checked=source_select==63},
		{name="Audio Input 4", checked=source_select==64},
		{name="Audio Input 5", checked=source_select==65},
		{name="Audio Input 6", checked=source_select==66},
	}

	local my_items = {
		{name="Off", checked=source_select==0},
		{name="Note", checked=source_select==1},
		{name="Velocity", checked=source_select==2},
		{name="Aftertouch", checked=source_select==3},
		{name="Mod Wheel", checked=source_select==4},
		{name="Pitch Wheel", checked=source_select==5},
		{name="Constant", checked=source_select==6},
		{name="Random", checked=source_select==7},
		{name="Oscillator 1", items=osc1_items},
		{name="Oscillator 2", items=osc2_items},
		{name="Oscillator 3", items=osc3_items},
		{name="Mixer", checked=source_select==26},
		{name="Filters", checked=source_select==27},
		{name="Amp", checked=source_select==28},
		{name="Pink Noise", checked=source_select==29},
		{name="White Noise", checked=source_select==30},
		{name="LFO 1", items=lfo1_items},
		{name="LFO 2", items=lfo2_items},
		{name="Envelope 1", checked=source_select==47},
		{name="Envelope 2", checked=source_select==48},
		{name="Mod Bus 1", checked=source_select==49},
		{name="Mod Bus 1*MW", checked=source_select==50},
		{name="Mod Bus 2", checked=source_select==51},
		{name="Mod Bus 2*MW", checked=source_select==52},
		{name="CV Inputs", items=cv_in_items},
		{name="Audio Inputs", items=audio_in_items},
	}
	return my_items
end

function vk2_popup_button_items_stereo(source_select)
	local osc1_items = {
		{name="Sine", checked=source_select==9},
		{name="Triangular", checked=source_select==10},
		{name="Sawtooth", checked=source_select==11},
		{name="Rectangular", checked=source_select==12},
		{name="VK-1", checked=source_select==13},
	}

	local osc2_items = {
		{name="Sine", checked=source_select==15},
		{name="Triangular", checked=source_select==16},
		{name="Sawtooth", checked=source_select==17},
		{name="Rectangular", checked=source_select==18},
		{name="VK-1", checked=source_select==19},
	}

	local osc3_items = {
		{name="Sine", checked=source_select==21},
		{name="Triangular", checked=source_select==22},
		{name="Sawtooth", checked=source_select==23},
		{name="Rectangular", checked=source_select==24},
		{name="VK-1", checked=source_select==25},
	}

	local lfo1_items = {
		{name="Sine", checked=source_select==32},
		{name="Triangular", checked=source_select==33},
		{name="Ramp", checked=source_select==34},
		{name="Sawtooth", checked=source_select==35},
		{name="Square", checked=source_select==36},
		{name="S+H 1", checked=source_select==37},
		{name="S+H 2", checked=source_select==38},
	}

	local lfo2_items = {
		{name="Sine", checked=source_select==40},
		{name="Triangular", checked=source_select==41},
		{name="Ramp", checked=source_select==42},
		{name="Sawtooth", checked=source_select==43},
		{name="Square", checked=source_select==44},
		{name="S+H 1", checked=source_select==45},
		{name="S+H 2", checked=source_select==46},
	}

	local cv_in_items = {
		{name="CV Input 1", checked=source_select==54},
		{name="CV Input 2", checked=source_select==55},
		{name="CV Input 3", checked=source_select==56},
		{name="CV Input 4", checked=source_select==57},
		{name="CV Input 5", checked=source_select==58},
		{name="CV Input 6", checked=source_select==59},
	}

	local audio_in_items = {
		{name="Audio Input 1-2", checked=source_select==61},
		{name="Audio Input 3-4", checked=source_select==62},
		{name="Audio Input 5-6", checked=source_select==63},
	}

	local my_items = {
		{name="Off", checked=source_select==0},
		{name="Note", checked=source_select==1},
		{name="Velocity", checked=source_select==2},
		{name="Aftertouch", checked=source_select==3},
		{name="Mod Wheel", checked=source_select==4},
		{name="Pitch Wheel", checked=source_select==5},
		{name="Constant", checked=source_select==6},
		{name="Random", checked=source_select==7},
		{name="Oscillator 1", items=osc1_items},
		{name="Oscillator 2", items=osc2_items},
		{name="Oscillator 3", items=osc3_items},
		{name="Mixer", checked=source_select==26},
		{name="Filters", checked=source_select==27},
		{name="Amp", checked=source_select==28},
		{name="Pink Noise", checked=source_select==29},
		{name="White Noise", checked=source_select==30},
		{name="LFO 1", items=lfo1_items},
		{name="LFO 2", items=lfo2_items},
		{name="Envelope 1", checked=source_select==47},
		{name="Envelope 2", checked=source_select==48},
		{name="Mod Bus 1", checked=source_select==49},
		{name="Mod Bus 1*MW", checked=source_select==50},
		{name="Mod Bus 2", checked=source_select==51},
		{name="Mod Bus 2*MW", checked=source_select==52},
		{name="CV Inputs", items=cv_in_items},
		{name="Audio Inputs", items=audio_in_items},
	}
	return my_items
end

function selection_name(selection)
    local i = 0
	if (selection == i) then return "                                        Off" end i = i + 1
	if (selection == i) then return "Note" end i = i + 1
	if (selection == i) then return "Velocity" end i = i + 1
	if (selection == i) then return "A. Touch" end i = i + 1
	if (selection == i) then return "M. Wheel" end i = i + 1
	if (selection == i) then return "P. Wheel" end i = i + 1
	if (selection == i) then return "Constant" end i = i + 1
	if (selection == i) then return "Random" end i = i + 1
	if (selection == i) then return "OSC1 Sine" end i = i + 1
	if (selection == i) then return "OSC1 Tri" end i = i + 1
	if (selection == i) then return "OSC1 Saw" end i = i + 1
	if (selection == i) then return "OSC1 Rect" end i = i + 1
	if (selection == i) then return "OSC1 VK-1" end i = i + 1
	if (selection == i) then return "OSC2 Sine" end i = i + 1
	if (selection == i) then return "OSC2 Tri" end i = i + 1
	if (selection == i) then return "OSC2 Saw" end i = i + 1
	if (selection == i) then return "OSC2 Rect" end i = i + 1
	if (selection == i) then return "OSC2 VK-1" end i = i + 1
	if (selection == i) then return "OSC3 Sine" end i = i + 1
	if (selection == i) then return "OSC3 Tri" end i = i + 1
	if (selection == i) then return "OSC3 Saw" end i = i + 1
	if (selection == i) then return "OSC3 Rect" end i = i + 1
	if (selection == i) then return "OSC3 VK-1" end i = i + 1
	if (selection == i) then return "Mixer" end i = i + 1
	if (selection == i) then return "Filters" end i = i + 1
	if (selection == i) then return "Amp" end i = i + 1
	if (selection == i) then return "P. Noise" end i = i + 1
	if (selection == i) then return "W. Noise" end i = i + 1
	if (selection == i) then return "LFO1 Sine" end i = i + 1
	if (selection == i) then return "LFO1 Tri" end i = i + 1
	if (selection == i) then return "LFO1 Ramp" end i = i + 1
	if (selection == i) then return "LFO1 Saw" end i = i + 1
	if (selection == i) then return "LFO1 Sqr" end i = i + 1
	if (selection == i) then return "LFO1 SH 1" end i = i + 1
	if (selection == i) then return "LFO1 SH 2" end i = i + 1
	if (selection == i) then return "LFO2 Sine" end i = i + 1
	if (selection == i) then return "LFO2 Tri" end i = i + 1
	if (selection == i) then return "LFO2 Ramp" end i = i + 1
	if (selection == i) then return "LFO2 Saw" end i = i + 1
	if (selection == i) then return "LFO2 Sqr" end i = i + 1
	if (selection == i) then return "LFO2 SH 1" end i = i + 1
	if (selection == i) then return "LFO2 SH 2" end i = i + 1
	if (selection == i) then return "EG 1" end i = i + 1
	if (selection == i) then return "EG 2" end i = i + 1
	if (selection == i) then return "Mod Bus 1" end i = i + 1
	if (selection == i) then return "MB 1*MW" end i = i + 1
	if (selection == i) then return "Mod Bus 2" end i = i + 1
	if (selection == i) then return "MB 2*MW" end i = i + 1
	if (selection == i) then return "CV In 1" end i = i + 1
	if (selection == i) then return "CV In 2" end i = i + 1
	if (selection == i) then return "CV In 3" end i = i + 1
	if (selection == i) then return "CV In 4" end i = i + 1
	if (selection == i) then return "CV In 5" end i = i + 1
	if (selection == i) then return "CV In 6" end i = i + 1
	if (selection == i) then return "Audio In 1" end i = i + 1
	if (selection == i) then return "Audio In 2" end i = i + 1
	if (selection == i) then return "Audio In 3" end i = i + 1
	if (selection == i) then return "Audio In 4" end i = i + 1
	if (selection == i) then return "Audio In 5" end i = i + 1
	if (selection == i) then return "Audio In 6" end i = i + 1
end

function selection_name_stereo(selection)
    local i = 0
	if (selection == i) then return "                                        Off" end i = i + 1
	if (selection == i) then return "Note" end i = i + 1
	if (selection == i) then return "Velocity" end i = i + 1
	if (selection == i) then return "A. Touch" end i = i + 1
	if (selection == i) then return "M. Wheel" end i = i + 1
	if (selection == i) then return "P. Wheel" end i = i + 1
	if (selection == i) then return "Constant" end i = i + 1
	if (selection == i) then return "Random" end i = i + 1
	if (selection == i) then return "OSC1 Sine" end i = i + 1
	if (selection == i) then return "OSC1 Tri" end i = i + 1
	if (selection == i) then return "OSC1 Saw" end i = i + 1
	if (selection == i) then return "OSC1 Rect" end i = i + 1
	if (selection == i) then return "OSC1 VK-1" end i = i + 1
	if (selection == i) then return "OSC2 Sine" end i = i + 1
	if (selection == i) then return "OSC2 Tri" end i = i + 1
	if (selection == i) then return "OSC2 Saw" end i = i + 1
	if (selection == i) then return "OSC2 Rect" end i = i + 1
	if (selection == i) then return "OSC2 VK-1" end i = i + 1
	if (selection == i) then return "OSC3 Sine" end i = i + 1
	if (selection == i) then return "OSC3 Tri" end i = i + 1
	if (selection == i) then return "OSC3 Saw" end i = i + 1
	if (selection == i) then return "OSC3 Rect" end i = i + 1
	if (selection == i) then return "OSC3 VK-1" end i = i + 1
	if (selection == i) then return "Mixer" end i = i + 1
	if (selection == i) then return "Filters" end i = i + 1
	if (selection == i) then return "Amp" end i = i + 1
	if (selection == i) then return "P. Noise" end i = i + 1
	if (selection == i) then return "W. Noise" end i = i + 1
	if (selection == i) then return "LFO1 Sine" end i = i + 1
	if (selection == i) then return "LFO1 Tri" end i = i + 1
	if (selection == i) then return "LFO1 Ramp" end i = i + 1
	if (selection == i) then return "LFO1 Saw" end i = i + 1
	if (selection == i) then return "LFO1 Sqr" end i = i + 1
	if (selection == i) then return "LFO1 SH 1" end i = i + 1
	if (selection == i) then return "LFO1 SH 2" end i = i + 1
	if (selection == i) then return "LFO2 Sine" end i = i + 1
	if (selection == i) then return "LFO2 Tri" end i = i + 1
	if (selection == i) then return "LFO2 Ramp" end i = i + 1
	if (selection == i) then return "LFO2 Saw" end i = i + 1
	if (selection == i) then return "LFO2 Sqr" end i = i + 1
	if (selection == i) then return "LFO2 SH 1" end i = i + 1
	if (selection == i) then return "LFO2 SH 2" end i = i + 1
	if (selection == i) then return "EG 1" end i = i + 1
	if (selection == i) then return "EG 2" end i = i + 1
	if (selection == i) then return "Mod Bus 1" end i = i + 1
	if (selection == i) then return "MB 1*MW" end i = i + 1
	if (selection == i) then return "Mod Bus 2" end i = i + 1
	if (selection == i) then return "MB 2*MW" end i = i + 1
	if (selection == i) then return "CV In 1" end i = i + 1
	if (selection == i) then return "CV In 2" end i = i + 1
	if (selection == i) then return "CV In 3" end i = i + 1
	if (selection == i) then return "CV In 4" end i = i + 1
	if (selection == i) then return "CV In 5" end i = i + 1
	if (selection == i) then return "CV In 6" end i = i + 1
	if (selection == i) then return "Aud In 1-2" end i = i + 1
	if (selection == i) then return "Aud In 3-4" end i = i + 1
	if (selection == i) then return "Aud In 5-6" end i = i + 1
end

-- %GENERATE_HDGUI%
function recognize_gesture_osc1_frequency_mod_1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc1_frequency_mod_1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_1_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc1_frequency_mod_1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc1_frequency_mod_1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 1 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc1_frequency_mod_1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 1
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 1 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_1_Frequency_Mod_1_Selection_undo_string = "Change OSC 1 Frequency Mod 1 Selection"

function recognize_gesture_osc1_frequency_mod_2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc1_frequency_mod_2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_1_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc1_frequency_mod_2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc1_frequency_mod_2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 1 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc1_frequency_mod_2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 1 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_1_Frequency_Mod_2_Selection_undo_string = "Change OSC 1 Frequency Mod 2 Selection"

function recognize_gesture_osc1_linear_fm_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc1_linear_fm_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_1_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc1_linear_fm_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc1_linear_fm_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 1 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc1_linear_fm_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 1 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_1_Linear_FM_Mod_Selection_undo_string = "Change OSC 1 Linear FM Mod Selection"

function recognize_gesture_osc1_shape_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc1_shape_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_1_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc1_shape_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc1_shape_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 1 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc1_shape_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 1 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_1_Shape_Mod_Selection_undo_string = "Change OSC 1 Shape Mod Selection"

function recognize_gesture_osc2_frequency_mod_1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc2_frequency_mod_1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_2_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc2_frequency_mod_1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc2_frequency_mod_1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 2 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc2_frequency_mod_1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 1
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 2 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_2_Frequency_Mod_1_Selection_undo_string = "Change OSC 2 Frequency Mod 1 Selection"

function recognize_gesture_osc2_frequency_mod_2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc2_frequency_mod_2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_2_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc2_frequency_mod_2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc2_frequency_mod_2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 2 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc2_frequency_mod_2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 2 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_2_Frequency_Mod_2_Selection_undo_string = "Change OSC 2 Frequency Mod 2 Selection"

function recognize_gesture_osc2_linear_fm_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc2_linear_fm_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_2_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc2_linear_fm_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc2_linear_fm_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 2 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc2_linear_fm_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 2 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_2_Linear_FM_Mod_Selection_undo_string = "Change OSC 2 Linear FM Mod Selection"

function recognize_gesture_osc2_shape_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc2_shape_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_2_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc2_shape_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc2_shape_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 2 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc2_shape_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 2 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_2_Shape_Mod_Selection_undo_string = "Change OSC 2 Shape Mod Selection"

function recognize_gesture_osc3_frequency_mod_1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc3_frequency_mod_1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_3_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc3_frequency_mod_1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc3_frequency_mod_1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 3 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc3_frequency_mod_1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 1
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 3 Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_3_Frequency_Mod_1_Selection_undo_string = "Change OSC 3 Frequency Mod 1 Selection"

function recognize_gesture_osc3_frequency_mod_2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc3_frequency_mod_2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_3_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc3_frequency_mod_2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc3_frequency_mod_2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 3 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc3_frequency_mod_2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 3 Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_3_Frequency_Mod_2_Selection_undo_string = "Change OSC 3 Frequency Mod 2 Selection"

function recognize_gesture_osc3_linear_fm_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc3_linear_fm_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_3_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc3_linear_fm_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc3_linear_fm_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 3 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc3_linear_fm_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 3 Linear FM Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_3_Linear_FM_Mod_Selection_undo_string = "Change OSC 3 Linear FM Mod Selection"

function recognize_gesture_osc3_shape_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "osc3_shape_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Oscillator_3_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "osc3_shape_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function osc3_shape_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change OSC 3 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function osc3_shape_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change OSC 3 Shape Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Oscillator_3_Shape_Mod_Selection_undo_string = "Change OSC 3 Shape Mod Selection"

function recognize_gesture_mix1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "mix1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Mixer_Mix_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "mix1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function mix1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Mix 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function mix1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 10
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Mix 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Mixer_Mix_1_Selection_undo_string = "Change Mix 1 Selection"

function recognize_gesture_mix2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "mix2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Mixer_Mix_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "mix2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function mix2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Mix 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function mix2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 15
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Mix 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Mixer_Mix_2_Selection_undo_string = "Change Mix 2 Selection"

function recognize_gesture_mix3_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "mix3_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Mixer_Mix_3_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "mix3_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function mix3_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Mix 3 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function mix3_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 20
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Mix 3 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Mixer_Mix_3_Selection_undo_string = "Change Mix 3 Selection"

function recognize_gesture_mix4_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "mix4_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Mixer_Mix_4_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "mix4_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function mix4_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Mix 4 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function mix4_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 27
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Mix 4 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Mixer_Mix_4_Selection_undo_string = "Change Mix 4 Selection"

function display_filters_lp_poles(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", filters_lp_poles_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_filters_lp_poles(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_lp_poles_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = filters_lp_poles_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_lp_poles_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_lp_poles_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Filters LP Poles")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_lp_poles_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 3
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters LP Poles")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_lp_poles_name(selection)
    local i = 0
    if (selection == i) then return "1" end i = i + 1
    if (selection == i) then return "2" end i = i + 1
    if (selection == i) then return "3" end i = i + 1
    if (selection == i) then return "4" end i = i + 1
end

function filters_lp_poles_items(source_select)
    local my_items = {
        {name="1", checked=source_select==0},
        {name="2", checked=source_select==1},
        {name="3", checked=source_select==2},
        {name="4", checked=source_select==3},
    }
    return my_items
end

function display_filters_hp_poles(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", filters_hp_poles_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_filters_hp_poles(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_hp_poles_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = filters_hp_poles_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_hp_poles_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_hp_poles_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Filters HP Poles")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_hp_poles_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters HP Poles")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_hp_poles_name(selection)
    local i = 0
    if (selection == i) then return "1" end i = i + 1
    if (selection == i) then return "2" end i = i + 1
    if (selection == i) then return "3" end i = i + 1
    if (selection == i) then return "4" end i = i + 1
end

function filters_hp_poles_items(source_select)
    local my_items = {
        {name="1", checked=source_select==0},
        {name="2", checked=source_select==1},
        {name="3", checked=source_select==2},
        {name="4", checked=source_select==3},
    }
    return my_items
end

function recognize_gesture_filters_frequency_mod_1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_frequency_mod_1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Filters_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_frequency_mod_1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_frequency_mod_1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Filters Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_frequency_mod_1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 42
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters Frequency Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Filters_Frequency_Mod_1_Selection_undo_string = "Change Filters Frequency Mod 1 Selection"

function recognize_gesture_filters_frequency_mod_2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_frequency_mod_2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Filters_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_frequency_mod_2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_frequency_mod_2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Filters Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_frequency_mod_2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters Frequency Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Filters_Frequency_Mod_2_Selection_undo_string = "Change Filters Frequency Mod 2 Selection"

function recognize_gesture_filters_frequency_mod_3_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_frequency_mod_3_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Filters_Frequency_Mod_3_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_frequency_mod_3_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_frequency_mod_3_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Filters Frequency Mod 3 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_frequency_mod_3_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters Frequency Mod 3 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Filters_Frequency_Mod_3_Selection_undo_string = "Change Filters Frequency Mod 3 Selection"

function recognize_gesture_filters_signal_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "filters_signal_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Filters_Signal_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "filters_signal_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function filters_signal_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Filters Signal Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function filters_signal_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 23
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Filters Signal Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Filters_Signal_Mod_Selection_undo_string = "Change Filters Signal Mod Selection"

function display_env1_mode_selection(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", env1_mode_selection_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_env1_mode_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "env1_mode_selection_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = env1_mode_selection_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "env1_mode_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function env1_mode_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Envelope 1 Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function env1_mode_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Envelope 1 Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function env1_mode_selection_name(selection)
    local i = 0
    if (selection == i) then return "Legato" end i = i + 1
    if (selection == i) then return "Retrig" end i = i + 1
    if (selection == i) then return "Loop AD" end i = i + 1
    if (selection == i) then return "Loop ADR" end i = i + 1
    if (selection == i) then return "Loop S" end i = i + 1
    if (selection == i) then return "CV In 1" end i = i + 1
    if (selection == i) then return "CV In 2" end i = i + 1
    if (selection == i) then return "CV In 3" end i = i + 1
    if (selection == i) then return "CV In 4" end i = i + 1
    if (selection == i) then return "CV In 5" end i = i + 1
    if (selection == i) then return "CV In 6" end i = i + 1
end

function env1_mode_selection_items(source_select)
    local my_items = {
        {name="Legato", checked=source_select==0},
        {name="Retrig", checked=source_select==1},
        {name="Loop AD", checked=source_select==2},
        {name="Loop ADR", checked=source_select==3},
        {name="Loop S", checked=source_select==4},
        {name="CV Input 1", checked=source_select==5},
        {name="CV Input 2", checked=source_select==6},
        {name="CV Input 3", checked=source_select==7},
        {name="CV Input 4", checked=source_select==8},
        {name="CV Input 5", checked=source_select==9},
        {name="CV Input 6", checked=source_select==10},
    }
    return my_items
end

function display_env2_mode_selection(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", env2_mode_selection_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_env2_mode_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "env2_mode_selection_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = env2_mode_selection_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "env2_mode_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function env2_mode_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Envelope 2 Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function env2_mode_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Envelope 2 Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function env2_mode_selection_name(selection)
    local i = 0
    if (selection == i) then return "Legato" end i = i + 1
    if (selection == i) then return "Retrig" end i = i + 1
    if (selection == i) then return "Loop AD" end i = i + 1
    if (selection == i) then return "Loop ADR" end i = i + 1
    if (selection == i) then return "Loop S" end i = i + 1
    if (selection == i) then return "CV In 1" end i = i + 1
    if (selection == i) then return "CV In 2" end i = i + 1
    if (selection == i) then return "CV In 3" end i = i + 1
    if (selection == i) then return "CV In 4" end i = i + 1
    if (selection == i) then return "CV In 5" end i = i + 1
    if (selection == i) then return "CV In 6" end i = i + 1
end

function env2_mode_selection_items(source_select)
    local my_items = {
        {name="Legato", checked=source_select==0},
        {name="Retrig", checked=source_select==1},
        {name="Loop AD", checked=source_select==2},
        {name="Loop ADR", checked=source_select==3},
        {name="Loop S", checked=source_select==4},
        {name="CV Input 1", checked=source_select==5},
        {name="CV Input 2", checked=source_select==6},
        {name="CV Input 3", checked=source_select==7},
        {name="CV Input 4", checked=source_select==8},
        {name="CV Input 5", checked=source_select==9},
        {name="CV Input 6", checked=source_select==10},
    }
    return my_items
end

function recognize_gesture_amp_control_mod_1_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "amp_control_mod_1_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Amplifier_Control_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "amp_control_mod_1_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function amp_control_mod_1_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Amp Control Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function amp_control_mod_1_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 43
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Amp Control Mod 1 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Amplifier_Control_Mod_1_Selection_undo_string = "Change Amp Control Mod 1 Selection"

function recognize_gesture_amp_control_mod_2_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "amp_control_mod_2_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Amplifier_Control_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "amp_control_mod_2_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function amp_control_mod_2_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Amp Control Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function amp_control_mod_2_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Amp Control Mod 2 Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Amplifier_Control_Mod_2_Selection_undo_string = "Change Amp Control Mod 2 Selection"

function recognize_gesture_amp_pan_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "amp_pan_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Amplifier_Pan_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "amp_pan_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function amp_pan_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Amp Pan Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function amp_pan_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Amp Pan Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Amplifier_Pan_Mod_Selection_undo_string = "Change Amp Pan Mod Selection"

function recognize_gesture_amp_signal_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "amp_signal_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Amplifier_Signal_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items_stereo(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "amp_signal_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function amp_signal_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Amp Signal Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function amp_signal_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 24
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Amp Signal Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Amplifier_Signal_Mod_Selection_undo_string = "Change Amp Signal Mod Selection"

function display_bend_range(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", bend_range_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_bend_range(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "bend_range_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = bend_range_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "bend_range_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function bend_range_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Bend Range")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function bend_range_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 2
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Bend Range")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function bend_range_name(selection)
    local i = 0
    if (selection == i) then return "0" end i = i + 1
    if (selection == i) then return "1" end i = i + 1
    if (selection == i) then return "2" end i = i + 1
    if (selection == i) then return "3" end i = i + 1
    if (selection == i) then return "4" end i = i + 1
    if (selection == i) then return "5" end i = i + 1
    if (selection == i) then return "6" end i = i + 1
    if (selection == i) then return "7" end i = i + 1
    if (selection == i) then return "8" end i = i + 1
    if (selection == i) then return "9" end i = i + 1
    if (selection == i) then return "10" end i = i + 1
    if (selection == i) then return "11" end i = i + 1
    if (selection == i) then return "12" end i = i + 1
    if (selection == i) then return "13" end i = i + 1
    if (selection == i) then return "14" end i = i + 1
    if (selection == i) then return "15" end i = i + 1
    if (selection == i) then return "16" end i = i + 1
    if (selection == i) then return "17" end i = i + 1
    if (selection == i) then return "18" end i = i + 1
    if (selection == i) then return "19" end i = i + 1
    if (selection == i) then return "20" end i = i + 1
    if (selection == i) then return "21" end i = i + 1
    if (selection == i) then return "22" end i = i + 1
    if (selection == i) then return "23" end i = i + 1
    if (selection == i) then return "24" end i = i + 1
end

function bend_range_items(source_select)
    local my_items = {
        {name="0", checked=source_select==0},
        {name="1", checked=source_select==1},
        {name="2", checked=source_select==2},
        {name="3", checked=source_select==3},
        {name="4", checked=source_select==4},
        {name="5", checked=source_select==5},
        {name="6", checked=source_select==6},
        {name="7", checked=source_select==7},
        {name="8", checked=source_select==8},
        {name="9", checked=source_select==9},
        {name="10", checked=source_select==10},
        {name="11", checked=source_select==11},
        {name="12", checked=source_select==12},
        {name="13", checked=source_select==13},
        {name="14", checked=source_select==14},
        {name="15", checked=source_select==15},
        {name="16", checked=source_select==16},
        {name="17", checked=source_select==17},
        {name="18", checked=source_select==18},
        {name="19", checked=source_select==19},
        {name="20", checked=source_select==20},
        {name="21", checked=source_select==21},
        {name="22", checked=source_select==22},
        {name="23", checked=source_select==23},
        {name="24", checked=source_select==24},
    }
    return my_items
end

function recognize_gesture_pitch_mod_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "pitch_mod_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Performance_Pitch_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "pitch_mod_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function pitch_mod_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Pitch Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function pitch_mod_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 44
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Pitch Mod Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Performance_Pitch_Mod_Selection_undo_string = "Change Pitch Mod Selection"

function display_polyphony(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", polyphony_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_polyphony(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "polyphony_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = polyphony_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "polyphony_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function polyphony_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Polyphony")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function polyphony_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 4
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Polyphony")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function polyphony_name(selection)
    local i = 0
    if (selection == i) then return "Mono" end i = i + 1
    if (selection == i) then return "Modular" end i = i + 1
    if (selection == i) then return "2 Voice" end i = i + 1
    if (selection == i) then return "3 Voice" end i = i + 1
    if (selection == i) then return "4 Voice" end i = i + 1
    if (selection == i) then return "5 Voice" end i = i + 1
    if (selection == i) then return "6 Voice" end i = i + 1
end

function polyphony_items(source_select)
    local my_items = {
        {name="Mono", checked=source_select==0},
        {name="Modular", checked=source_select==1},
        {name="2 Voice", checked=source_select==2},
        {name="3 Voice", checked=source_select==3},
        {name="4 Voice", checked=source_select==4},
        {name="5 Voice", checked=source_select==5},
        {name="6 Voice", checked=source_select==6},
    }
    return my_items
end

function display_keyboard_mode(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", keyboard_mode_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_keyboard_mode(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "keyboard_mode_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = keyboard_mode_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "keyboard_mode_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function keyboard_mode_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change Kebyoard Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function keyboard_mode_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Kebyoard Mode")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function keyboard_mode_name(selection)
    local i = 0
    if (selection == i) then return "Last" end i = i + 1
    if (selection == i) then return "Lowest" end i = i + 1
    if (selection == i) then return "Highest" end i = i + 1
    if (selection == i) then return "Single" end i = i + 1
end

function keyboard_mode_items(source_select)
    local my_items = {
        {name="Last", checked=source_select==0},
        {name="Lowest", checked=source_select==1},
        {name="Highest", checked=source_select==2},
        {name="Single", checked=source_select==3},
    }
    return my_items
end

function recognize_gesture_modbus1_source_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "modbus1_source_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Modulation_Buses_Source_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "modbus1_source_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function modbus1_source_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Modulation Bus 1 Source Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function modbus1_source_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 29
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Modulation Bus 1 Source Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Modulation_Buses_Source_1_Selection_undo_string = "Change Modulation Bus 1 Source Selection"

function recognize_gesture_modbus1_scale_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "modbus1_scale_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Modulation_Buses_Scale_1_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "modbus1_scale_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function modbus1_scale_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Modulation Bus 1 Scale Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function modbus1_scale_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 4
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Modulation Bus 1 Scale Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Modulation_Buses_Scale_1_Selection_undo_string = "Change Modulation Bus 1 Scale Selection"

function recognize_gesture_modbus2_source_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "modbus2_source_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Modulation_Buses_Source_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "modbus2_source_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function modbus2_source_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Modulation Bus 2 Source Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function modbus2_source_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Modulation Bus 2 Source Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Modulation_Buses_Source_2_Selection_undo_string = "Change Modulation Bus 2 Source Selection"

function recognize_gesture_modbus2_scale_selection(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "modbus2_scale_selection_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_Modulation_Buses_Scale_2_Selection_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = vk2_popup_button_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "modbus2_scale_selection_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function modbus2_scale_selection_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change Modulation Bus 2 Scale Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function modbus2_scale_selection_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change Modulation Bus 2 Scale Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

local Modulation_Buses_Scale_2_Selection_undo_string = "Change Modulation Bus 2 Scale Selection"

function display_lfo1_mode(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", lfo1_mode_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_lfo1_mode(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "lfo1_mode_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = lfo1_mode_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "lfo1_mode_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function lfo1_mode_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change LFO 1 Mode Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function lfo1_mode_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change LFO 1 Mode Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function lfo1_mode_name(selection)
    local i = 0
    if (selection == i) then return "Free" end i = i + 1
    if (selection == i) then return "Reset" end i = i + 1
    if (selection == i) then return "One Shot" end i = i + 1
    if (selection == i) then return "Sync" end i = i + 1
end

function lfo1_mode_items(source_select)
    local my_items = {
        {name="Free", checked=source_select==0},
        {name="Reset", checked=source_select==1},
        {name="One Shot", checked=source_select==2},
        {name="Sync", checked=source_select==3},
    }
    return my_items
end

function display_lfo2_mode(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", lfo2_mode_name(property_values[1]), "Small LCD font", red)
end

function recognize_gesture_lfo2_mode(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "lfo2_mode_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = lfo2_mode_items(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "lfo2_mode_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end

function lfo2_mode_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change LFO 2 Mode Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function lfo2_mode_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = 0
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change LFO 2 Mode Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function lfo2_mode_name(selection)
    local i = 0
    if (selection == i) then return "Free" end i = i + 1
    if (selection == i) then return "Reset" end i = i + 1
    if (selection == i) then return "One Shot" end i = i + 1
    if (selection == i) then return "Sync" end i = i + 1
end

function lfo2_mode_items(source_select)
    local my_items = {
        {name="Free", checked=source_select==0},
        {name="Reset", checked=source_select==1},
        {name="One Shot", checked=source_select==2},
        {name="Sync", checked=source_select==3},
    }
    return my_items
end

-- %END_GENERATE_HDGUI%

-- %GENERATE_DRAG%
-- Drag to source

function recognize_gesture_Amplifier_Control_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Amplifier_Control_Mod_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Amplifier_Control_Mod_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 312.161624533775 - 47/2
    local new_y = gesture_info.current_point.y - 46.5691788526434 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Amplifier_Control_Mod_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Amplifier_Control_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Amplifier_Control_Mod_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Amplifier_Control_Mod_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 312.161624533775 - 47/2
    local new_y = gesture_info.current_point.y - 7.7615298087739 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Amplifier_Control_Mod_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Amplifier_Pan_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Amplifier_Pan_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Amplifier_Pan_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 312.161624533775 - 47/2
    local new_y = gesture_info.current_point.y - -31.0461192350956 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Amplifier_Pan_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Amplifier_Signal_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Amplifier_Signal_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Amplifier_Signal_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 312.161624533775 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Amplifier_Signal_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Envelope_1_Mode_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Envelope_1_Mode_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Envelope_1_Mode_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 128.895565685868 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Envelope_1_Mode_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Envelope_2_Mode_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Envelope_2_Mode_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Envelope_2_Mode_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 214.82594280978 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Envelope_2_Mode_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Filters_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Filters_Frequency_Mod_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Filters_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 54.6829672606714 - 47/2
    local new_y = gesture_info.current_point.y - -31.0461192350956 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Filters_Frequency_Mod_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Filters_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Filters_Frequency_Mod_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Filters_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 54.6829672606714 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Filters_Frequency_Mod_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Filters_Frequency_Mod_3_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Filters_Frequency_Mod_3_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Filters_Frequency_Mod_3_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 54.6829672606714 - 47/2
    local new_y = gesture_info.current_point.y - -108.661417322835 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Filters_Frequency_Mod_3_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Filters_Signal_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Filters_Signal_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Filters_Signal_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 54.6829672606714 - 47/2
    local new_y = gesture_info.current_point.y - -147.469066366704 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Filters_Signal_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_LFOs_Mode_1_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_LFOs_Mode_1_drag",
        }
    }
    return gesture_definition
end

function update_LFOs_Mode_1_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 279.664318276005 - 47/2
    local new_y = gesture_info.current_point.y - -221.979752530934 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = LFOs_Mode_1_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_LFOs_Mode_2_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_LFOs_Mode_2_drag",
        }
    }
    return gesture_definition
end

function update_LFOs_Mode_2_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 279.664318276005 - 47/2
    local new_y = gesture_info.current_point.y - -279.41507311586 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = LFOs_Mode_2_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Mixer_Mix_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Mixer_Mix_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Mixer_Mix_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -42.9651885619561 - 47/2
    local new_y = gesture_info.current_point.y - 221.203599550056 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Mixer_Mix_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Mixer_Mix_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Mixer_Mix_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Mixer_Mix_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -42.9651885619561 - 47/2
    local new_y = gesture_info.current_point.y - 143.588301462317 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Mixer_Mix_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Mixer_Mix_3_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Mixer_Mix_3_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Mixer_Mix_3_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -42.9651885619561 - 47/2
    local new_y = gesture_info.current_point.y - 65.9730033745782 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Mixer_Mix_3_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Mixer_Mix_4_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Mixer_Mix_4_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Mixer_Mix_4_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -42.9651885619561 - 47/2
    local new_y = gesture_info.current_point.y - -11.6422947131609 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Mixer_Mix_4_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Modulation_Buses_Scale_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Modulation_Buses_Scale_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Modulation_Buses_Scale_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 153.893493576461 - 47/2
    local new_y = gesture_info.current_point.y - -221.979752530934 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Modulation_Buses_Scale_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Modulation_Buses_Scale_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Modulation_Buses_Scale_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Modulation_Buses_Scale_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 153.893493576461 - 47/2
    local new_y = gesture_info.current_point.y - -279.41507311586 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Modulation_Buses_Scale_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Modulation_Buses_Source_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Modulation_Buses_Source_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Modulation_Buses_Source_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 44.5275590551181 - 47/2
    local new_y = gesture_info.current_point.y - -221.979752530934 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Modulation_Buses_Source_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Modulation_Buses_Source_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Modulation_Buses_Source_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Modulation_Buses_Source_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + 44.5275590551181 - 47/2
    local new_y = gesture_info.current_point.y - -279.41507311586 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Modulation_Buses_Source_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_1_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_1_Frequency_Mod_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_1_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -289.507252382926 - 47/2
    local new_y = gesture_info.current_point.y - -31.0461192350956 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_1_Frequency_Mod_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_1_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_1_Frequency_Mod_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_1_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -289.507252382926 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_1_Frequency_Mod_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_1_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_1_Linear_FM_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_1_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -289.507252382926 - 47/2
    local new_y = gesture_info.current_point.y - -108.661417322835 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_1_Linear_FM_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_1_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_1_Shape_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_1_Shape_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -289.507252382926 - 47/2
    local new_y = gesture_info.current_point.y - -147.469066366704 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_1_Shape_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_2_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_2_Frequency_Mod_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_2_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -203.108164111065 - 47/2
    local new_y = gesture_info.current_point.y - -31.0461192350956 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_2_Frequency_Mod_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_2_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_2_Frequency_Mod_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_2_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -203.108164111065 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_2_Frequency_Mod_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_2_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_2_Linear_FM_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_2_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -203.108164111065 - 47/2
    local new_y = gesture_info.current_point.y - -108.661417322835 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_2_Linear_FM_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_2_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_2_Shape_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_2_Shape_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -203.108164111065 - 47/2
    local new_y = gesture_info.current_point.y - -147.469066366704 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_2_Shape_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_3_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_3_Frequency_Mod_1_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_3_Frequency_Mod_1_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -117.177786987153 - 47/2
    local new_y = gesture_info.current_point.y - -31.0461192350956 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_3_Frequency_Mod_1_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_3_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_3_Frequency_Mod_2_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_3_Frequency_Mod_2_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -117.177786987153 - 47/2
    local new_y = gesture_info.current_point.y - -69.8537682789651 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_3_Frequency_Mod_2_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_3_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_3_Linear_FM_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_3_Linear_FM_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -117.177786987153 - 47/2
    local new_y = gesture_info.current_point.y - -108.661417322835 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_3_Linear_FM_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Oscillator_3_Shape_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Oscillator_3_Shape_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Oscillator_3_Shape_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -117.177786987153 - 47/2
    local new_y = gesture_info.current_point.y - -147.469066366704 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Oscillator_3_Shape_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Performance_Keyboard_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Performance_Keyboard_drag",
        }
    }
    return gesture_definition
end

function update_Performance_Keyboard_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -139.832159138002 - 47/2
    local new_y = gesture_info.current_point.y - -262.339707536558 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Performance_Keyboard_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Performance_Pitch_Mod_Selection_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Performance_Pitch_Mod_Selection_drag",
        }
    }
    return gesture_definition
end

function update_Performance_Pitch_Mod_Selection_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -139.832159138002 - 47/2
    local new_y = gesture_info.current_point.y - -221.979752530934 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Performance_Pitch_Mod_Selection_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end


function recognize_gesture_Performance_Poly_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_Performance_Poly_drag",
        }
    }
    return gesture_definition
end

function update_Performance_Poly_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + -228.887277248239 - 47/2
    local new_y = gesture_info.current_point.y - -262.339707536558 - 14/2
    local source = 0

	if (new_x-20/2 < -280.445503522586 and new_x+20/2 > -280.445503522586) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- M. Wheel
            source = 4
        end
    end

	if (new_x-20/2 < -319.504765851637 and new_x+20/2 > -319.504765851637) then
        if (new_y-60/2 < 0 - -239.055118110236 and new_y+60/2 > 0 - -239.055118110236) then
			-- P. Wheel
            source = 5
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC1 Sine
            source = 8
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC1 Tri
            source = 9
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC1 Saw
            source = 10
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC1 Rect
            source = 11
        end
    end

	if (new_x-80/2 < -301.225031081641 and new_x+80/2 > -301.225031081641) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC1 VK-1
            source = 12
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC2 Sine
            source = 13
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC2 Tri
            source = 14
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC2 Saw
            source = 15
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC2 Rect
            source = 16
        end
    end

	if (new_x-80/2 < -214.82594280978 and new_x+80/2 > -214.82594280978) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC2 VK-1
            source = 17
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 271.782902137233 and new_y+60/2 > 0 - 271.782902137233) then
			-- OSC3 Sine
            source = 18
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 211.782902137233 and new_y+60/2 > 0 - 211.782902137233) then
			-- OSC3 Tri
            source = 19
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 151.782902137233 and new_y+60/2 > 0 - 151.782902137233) then
			-- OSC3 Saw
            source = 20
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 91.7829021372328 and new_y+60/2 > 0 - 91.7829021372328) then
			-- OSC3 Rect
            source = 21
        end
    end

	if (new_x-80/2 < -128.895565685868 and new_x+80/2 > -128.895565685868) then
        if (new_y-60/2 < 0 - 31.7829021372328 and new_y+60/2 > 0 - 31.7829021372328) then
			-- OSC3 VK-1
            source = 22
        end
    end

	if (new_x-80/2 < -42.9651885619561 and new_x+80/2 > -42.9651885619561) then
        if (new_y-460/2 < 0 - 65.8998875140607 and new_y+460/2 > 0 - 65.8998875140607) then
			-- Mixer
            source = 23
        end
    end

	if (new_x-80/2 < 42.9651885619561 and new_x+80/2 > 42.9651885619561) then
        if (new_y-300/2 < 0 - 157.305961754781 and new_y+300/2 > 0 - 157.305961754781) then
			-- Filters
            source = 24
        end
    end

	if (new_x-80/2 < 300.44384583506 and new_x+80/2 > 300.44384583506) then
        if (new_y-220/2 < 0 - 193.712035995501 and new_y+220/2 > 0 - 193.712035995501) then
			-- Amp
            source = 25
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sine
            source = 28
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Tri
            source = 29
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Ramp
            source = 30
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Saw
            source = 31
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 Sqr
            source = 32
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 1
            source = 33
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -221.979752530934 and new_y+40/2 > 0 - -221.979752530934) then
			-- LFO1 SH 2
            source = 34
        end
    end

	if (new_x-20/2 < 207.169498549523 and new_x+20/2 > 207.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sine
            source = 35
        end
    end

	if (new_x-20/2 < 227.169498549523 and new_x+20/2 > 227.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Tri
            source = 36
        end
    end

	if (new_x-20/2 < 247.169498549523 and new_x+20/2 > 247.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Ramp
            source = 37
        end
    end

	if (new_x-20/2 < 267.169498549523 and new_x+20/2 > 267.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Saw
            source = 38
        end
    end

	if (new_x-20/2 < 287.169498549523 and new_x+20/2 > 287.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 Sqr
            source = 39
        end
    end

	if (new_x-20/2 < 307.169498549523 and new_x+20/2 > 307.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 1
            source = 40
        end
    end

	if (new_x-20/2 < 327.169498549523 and new_x+20/2 > 327.169498549523) then
        if (new_y-40/2 < 0 - -279.41507311586 and new_y+40/2 > 0 - -279.41507311586) then
			-- LFO2 SH 2
            source = 41
        end
    end

	if (new_x-80/2 < 128.895565685868 and new_x+80/2 > 128.895565685868) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 1
            source = 42
        end
    end

	if (new_x-80/2 < 214.82594280978 and new_x+80/2 > 214.82594280978) then
        if (new_y-330/2 < 0 - 130.989876265467 and new_y+330/2 > 0 - 130.989876265467) then
			-- EG 2
            source = 43
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -221.979752530934 and new_y+50/2 > 0 - -221.979752530934) then
			-- Mod Bus 1
            source = 44
        end
    end

	if (new_x-170/2 < 99.2105263157895 and new_x+170/2 > 99.2105263157895) then
        if (new_y-50/2 < 0 - -279.41507311586 and new_y+50/2 > 0 - -279.41507311586) then
			-- Mod Bus 2
            source = 46
        end
    end

	local changes = {}
	changes[1] = source
    local undo_string = Performance_Poly_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

-- %END_GENERATE_DRAG%

-- splash
