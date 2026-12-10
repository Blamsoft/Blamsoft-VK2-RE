-- VK-2 Viking Synthesizer Controller
-- Copyright 2015 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/note_states/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/audio_inputs/audio_in_osc1_frequency/*",
        "/audio_inputs/audio_in_osc1_linear_fm/*",
        "/audio_inputs/audio_in_osc1_shape/*",
        "/audio_inputs/audio_in_osc2_frequency/*",
        "/audio_inputs/audio_in_osc2_linear_fm/*",
        "/audio_inputs/audio_in_osc2_shape/*",
        "/audio_inputs/audio_in_osc3_frequency/*",
        "/audio_inputs/audio_in_osc3_linear_fm/*",
        "/audio_inputs/audio_in_osc3_shape/*",
        "/audio_inputs/audio_in_filter_frequency/*",
        "/audio_inputs/audio_in_filter_resonance/*",
        "/audio_inputs/audio_in_filter_signal_1/*",
        "/audio_inputs/audio_in_filter_signal_2/*",
        "/audio_inputs/audio_in_amp_control/*",
        "/audio_inputs/audio_in_amp_pan/*",
        "/audio_inputs/audio_in_amp_signal_1/*",
        "/audio_inputs/audio_in_amp_signal_2/*",
        "/audio_inputs/audio_in_general_1/*",
        "/audio_inputs/audio_in_general_2/*",
        "/audio_inputs/audio_in_general_3/*",
        "/audio_inputs/audio_in_general_4/*",
        "/audio_inputs/audio_in_general_5/*",
        "/audio_inputs/audio_in_general_6/*",
        "/audio_outputs/audio_out_osc1_sine/*",
        "/audio_outputs/audio_out_osc1_triangular/*",
        "/audio_outputs/audio_out_osc1_sawtooth/*",
        "/audio_outputs/audio_out_osc1_rectangular/*",
        "/audio_outputs/audio_out_osc1_variable/*",
        "/audio_outputs/audio_out_osc2_sine/*",
        "/audio_outputs/audio_out_osc2_triangular/*",
        "/audio_outputs/audio_out_osc2_sawtooth/*",
        "/audio_outputs/audio_out_osc2_rectangular/*",
        "/audio_outputs/audio_out_osc2_variable/*",
        "/audio_outputs/audio_out_osc3_sine/*",
        "/audio_outputs/audio_out_osc3_triangular/*",
        "/audio_outputs/audio_out_osc3_sawtooth/*",
        "/audio_outputs/audio_out_osc3_rectangular/*",
        "/audio_outputs/audio_out_osc3_variable/*",
        "/audio_outputs/audio_out_mixer_1/*",
        "/audio_outputs/audio_out_mixer_2/*",
        "/audio_outputs/audio_out_pink_noise/*",
        "/audio_outputs/audio_out_white_noise/*",
        "/audio_outputs/audio_out_filter_1/*",
        "/audio_outputs/audio_out_filter_2/*",
        "/audio_outputs/audio_out_amp_1/*",
        "/audio_outputs/audio_out_amp_2/*",
        "/audio_outputs/audio_out_mod_bus_1/*",
        "/audio_outputs/audio_out_mod_bus_2/*",
        "/cv_inputs/cv_in_osc1_frequency/*",
        "/cv_inputs/cv_in_osc1_linear_fm/*",
        "/cv_inputs/cv_in_osc1_shape/*",
        "/cv_inputs/cv_in_osc2_frequency/*",
        "/cv_inputs/cv_in_osc2_linear_fm/*",
        "/cv_inputs/cv_in_osc2_shape/*",
        "/cv_inputs/cv_in_osc3_frequency/*",
        "/cv_inputs/cv_in_osc3_linear_fm/*",
        "/cv_inputs/cv_in_osc3_shape/*",
        "/cv_inputs/cv_in_filter_frequency/*",
        "/cv_inputs/cv_in_filter_resonance/*",
        "/cv_inputs/cv_in_amp_control/*",
        "/cv_inputs/cv_in_amp_pan/*",
        "/cv_inputs/cv_in_amp_signal_1/*",
        "/cv_inputs/cv_in_amp_signal_2/*",
        "/cv_inputs/cv_in_gate/*",
        "/cv_inputs/cv_in_note/*",
        "/cv_inputs/cv_in_pw/*",
        "/cv_inputs/cv_in_mw/*",
        "/cv_inputs/cv_in_at/*",
        "/cv_inputs/cv_in_sust/*",
        "/cv_inputs/cv_in_general_1/*",
        "/cv_inputs/cv_in_general_2/*",
        "/cv_inputs/cv_in_general_3/*",
        "/cv_inputs/cv_in_general_4/*",
        "/cv_inputs/cv_in_general_5/*",
        "/cv_inputs/cv_in_general_6/*",
        "/cv_outputs/cv_out_osc1_sine/*",
        "/cv_outputs/cv_out_osc1_triangular/*",
        "/cv_outputs/cv_out_osc1_sawtooth/*",
        "/cv_outputs/cv_out_osc1_rectangular/*",
        "/cv_outputs/cv_out_osc1_variable/*",
        "/cv_outputs/cv_out_osc2_sine/*",
        "/cv_outputs/cv_out_osc2_triangular/*",
        "/cv_outputs/cv_out_osc2_sawtooth/*",
        "/cv_outputs/cv_out_osc2_rectangular/*",
        "/cv_outputs/cv_out_osc2_variable/*",
        "/cv_outputs/cv_out_osc3_sine/*",
        "/cv_outputs/cv_out_osc3_triangular/*",
        "/cv_outputs/cv_out_osc3_sawtooth/*",
        "/cv_outputs/cv_out_osc3_rectangular/*",
        "/cv_outputs/cv_out_osc3_variable/*",
        "/cv_outputs/cv_out_mixer_1/*",
        "/cv_outputs/cv_out_mixer_2/*",
        "/cv_outputs/cv_out_envelope_1/*",
        "/cv_outputs/cv_out_envelope_2/*",
        "/cv_outputs/cv_out_amp_1/*",
        "/cv_outputs/cv_out_amp_2/*",
        "/cv_outputs/cv_out_mod_bus_1/*",
        "/cv_outputs/cv_out_mod_bus_2/*",
        "/cv_outputs/cv_out_lfo_1_sine/*",
        "/cv_outputs/cv_out_lfo_1_tri/*",
        "/cv_outputs/cv_out_lfo_1_ramp/*",
        "/cv_outputs/cv_out_lfo_1_saw/*",
        "/cv_outputs/cv_out_lfo_1_sqr/*",
        "/cv_outputs/cv_out_lfo_1_sh_1/*",
        "/cv_outputs/cv_out_lfo_1_sh_2/*",
        "/cv_outputs/cv_out_lfo_2_sine/*",
        "/cv_outputs/cv_out_lfo_2_tri/*",
        "/cv_outputs/cv_out_lfo_2_ramp/*",
        "/cv_outputs/cv_out_lfo_2_saw/*",
        "/cv_outputs/cv_out_lfo_2_sqr/*",
        "/cv_outputs/cv_out_lfo_2_sh_1/*",
        "/cv_outputs/cv_out_lfo_2_sh_2/*",
	}
}

-- user_code
rtc_bindings = {
    { source = "/custom_properties/osc_mode", dest = "/global_rtc/sine_load_sample" },
	{ source = "/custom_properties/osc_mode", dest = "/global_rtc/sine_sample_progress" },
	{ source = "/custom_properties/sine_sample", dest = "/global_rtc/sine_sample_progress" },

    { source = "/custom_properties/osc_mode", dest = "/global_rtc/tri_load_sample" },
	{ source = "/custom_properties/osc_mode", dest = "/global_rtc/tri_sample_progress" },
	{ source = "/custom_properties/tri_sample", dest = "/global_rtc/tri_sample_progress" },

    { source = "/custom_properties/osc_mode", dest = "/global_rtc/saw_load_sample" },
	{ source = "/custom_properties/osc_mode", dest = "/global_rtc/saw_sample_progress" },
	{ source = "/custom_properties/saw_sample", dest = "/global_rtc/saw_sample_progress" },

    { source = "/custom_properties/osc_mode", dest = "/global_rtc/rect_load_sample" },
	{ source = "/custom_properties/osc_mode", dest = "/global_rtc/rect_sample_progress" },
	{ source = "/custom_properties/rect_sample", dest = "/global_rtc/rect_sample_progress" },

    { source = "/custom_properties/osc_mode", dest = "/global_rtc/var_load_sample" },
	{ source = "/custom_properties/osc_mode", dest = "/global_rtc/var_sample_progress" },
	{ source = "/custom_properties/var_sample", dest = "/global_rtc/var_sample_progress" },
}

global_rtc = {
	sine_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Clean Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Mini Sine.wav") end i = i + 1
        if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/921 Sine.wav") end i = i + 1

		jbox.store_property("/custom_properties/sine_sample", new_sample)
						
	end,
    sine_sample_progress = function (source_property_path, new_sample)
		if jbox.is_sample(new_sample) then
			local info = jbox.get_sample_info(new_sample)
			if info.state == 2 then -- 2 means fully loaded
				local osc_mode = jbox.load_property("/custom_properties/osc_mode");
				local new_no = jbox.make_native_object_ro("1", {new_sample, osc_mode})
				jbox.store_property("/custom_properties/sine_native_object", new_no);
			end
		end
    end,
    
	tri_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Clean Triangle.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Mini Triangle.wav") end i = i + 1
        if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/921 Triangle.wav") end i = i + 1

		jbox.store_property("/custom_properties/tri_sample", new_sample)
						
	end,
    tri_sample_progress = function (source_property_path, new_sample)
		if jbox.is_sample(new_sample) then
			local info = jbox.get_sample_info(new_sample)
			if info.state == 2 then -- 2 means fully loaded
				local osc_mode = jbox.load_property("/custom_properties/osc_mode");
				local new_no = jbox.make_native_object_ro("1", {new_sample, osc_mode})
				jbox.store_property("/custom_properties/tri_native_object", new_no);
			end
		end
    end,

	saw_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Clean Sawtooth.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Mini Sawtooth.wav") end i = i + 1
        if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/921 Sawtooth.wav") end i = i + 1

		jbox.store_property("/custom_properties/saw_sample", new_sample)
						
	end,
    saw_sample_progress = function (source_property_path, new_sample)
		if jbox.is_sample(new_sample) then
			local info = jbox.get_sample_info(new_sample)
			if info.state == 2 then -- 2 means fully loaded
				local osc_mode = jbox.load_property("/custom_properties/osc_mode");
				local new_no = jbox.make_native_object_ro("1", {new_sample, osc_mode})
				jbox.store_property("/custom_properties/saw_native_object", new_no);
			end
		end
    end,

	rect_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Clean Rectangular.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Mini Rectangular.wav") end i = i + 1
        if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/921 Rectangular.wav") end i = i + 1

		jbox.store_property("/custom_properties/rect_sample", new_sample)
						
	end,
    rect_sample_progress = function (source_property_path, new_sample)
		if jbox.is_sample(new_sample) then
			local info = jbox.get_sample_info(new_sample)
			if info.state == 2 then -- 2 means fully loaded
				local osc_mode = jbox.load_property("/custom_properties/osc_mode");
				local new_no = jbox.make_native_object_ro("1", {new_sample, osc_mode})
				jbox.store_property("/custom_properties/rect_native_object", new_no);
			end
		end
    end,

	var_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Clean Variable.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Analog Variable.wav") end i = i + 1
        if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Analog Variable.wav") end i = i + 1

		jbox.store_property("/custom_properties/var_sample", new_sample)
						
	end,
    var_sample_progress = function (source_property_path, new_sample)
		if jbox.is_sample(new_sample) then
			local info = jbox.get_sample_info(new_sample)
			if info.state == 2 then -- 2 means fully loaded
				local osc_mode = jbox.load_property("/custom_properties/osc_mode");
				local new_no = jbox.make_native_object_ro("1", {new_sample, osc_mode})
				jbox.store_property("/custom_properties/var_native_object", new_no);
			end
		end
    end,
}