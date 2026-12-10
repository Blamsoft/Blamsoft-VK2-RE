#define OSC_UPDATE_DIVIDER 128
#define OSC_FREQUENCY_UPDATE_DIVIDER 4

#define my_fmax(a, b) (((a) > (b)) ? (a) : (b))
#define my_fmin(a, b) (((a) < (b)) ? (a) : (b))
#define midi_to_freq_sr(midi_num) (properties->master_tune_value*fastpow2((midi_num-69.0f)/12.0f)/INTERNAL_SAMPLE_RATE)
#define midi_to_freq(midi_num) (properties->master_tune_value*fastpow2((midi_num-69.0f)/12.0f))
#define my_sign(a) (((a) > 0) ? (1) : (-1))

class oscillators_t {
private:
    // data
    bool linear_fm_used;
    bool frequency_modulation_lf;
    float4x32 output[NUM_WAVES][2];
    float4x32 output_prev[NUM_WAVES][2];
    int oversample_factor;
    int oversample_factor_prev;
    oversample_t *oversampler;
    circular_buffer_t *in_samples;
    circular_buffer_t *up_samples;
    circular_buffer_t *calc_samples[NUM_WAVES][2];
    circular_buffer_t *out_samples[NUM_WAVES][2];
    bool wave_used_by_osc[NUM_WAVES][NUM_OSCILLATORS];
    bool wave_used_at_all[NUM_WAVES];
    routing_t *routing;
    int cross_fade_counter;
    TJBox_Float32 osc1_midi_num_with_mod_prev;
    TJBox_Float32 osc2_midi_num_with_mod_prev;
    TJBox_Float32 osc3_midi_num_with_mod_prev;
	class wavetables_t *wavetables;
    TJBox_Float32 osc1_unison_detune_prev;
    TJBox_Float32 osc2_unison_detune_prev;
    TJBox_Float32 osc3_unison_detune_prev;
    int osc1_unison_density_value_prev;
    int osc2_unison_density_value_prev;
    int osc3_unison_density_value_prev;
    TJBox_Float32 osc1_unison_spread_filtered_prev;
    TJBox_Float32 osc2_unison_spread_filtered_prev;
    TJBox_Float32 osc3_unison_spread_filtered_prev;
    TJBox_Float32 osc1_note;
    TJBox_Float32 osc2_note;
    TJBox_Float32 osc3_note;
    int osc1_octave_value_prev;
    int osc2_octave_value_prev;
    int osc3_octave_value_prev;
    int osc1_semi_value_prev;
    int osc2_semi_value_prev;
    int osc3_semi_value_prev;
    TJBox_Float32 osc1_fine_value_prev;
    TJBox_Float32 osc2_fine_value_prev;
    TJBox_Float32 osc3_fine_value_prev;
    int osc1_unison_tuning_prev;
    int osc2_unison_tuning_prev;
    int osc3_unison_tuning_prev;
    float4x32 x[UNISON_DENSITY_MAX];
    float4x32 midi_num_offsets[UNISON_DENSITY_MAX];
    float4x32 osc_note[UNISON_DENSITY_MAX];
    float4x32 osc_note_prev[UNISON_DENSITY_MAX];
    float4x32 frequencies[UNISON_DENSITY_MAX];
    float4x32 frequencies_with_sync[UNISON_DENSITY_MAX];
    float4x32 frequencies_filtered[UNISON_DENSITY_MAX];
    float4x32 spread_left_mult[UNISON_DENSITY_MAX];
    float4x32 spread_right_mult[UNISON_DENSITY_MAX];
    noise_t *noise;
    pink_filter_t *pink_filter;
    float4x32 sync_prev;
    float4x32 sync_x_prev;
    // functions
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// data
    my_rand_t *my_rand;
	bool force_update;
    int voice;
	// Public Interface
	oscillators_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int voice_init);
    
    inline void tick(random_walk_t **jitter_walk, smooth_random_walk_t **drift_walk, int my_counter) {
        if (my_counter % OSC_UPDATE_DIVIDER == 0 || force_update) {
            // slow rate
            calc_linear_fm_used();
            calc_wave_used();
            calc_frequency_modulation_lf();
            
            /*
            if (force_update) {
                // phase
                for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                    // OSC 1
                    x[uni][OSC1] = my_rand->tick();
                    x[uni][OSC2] = my_rand->tick();
                    x[uni][OSC3] = my_rand->tick();
                }
            }
            */
            
            // Density
            // OSC 1
            if (properties->unison_density_value != osc1_unison_density_value_prev) {
                if (properties->unison_density_value == 1) {
					for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
						midi_num_offsets[uni][OSC1] = 0.0;
					}
                }
                else if (properties->unison_density_value % 2) { // odd density
                    midi_num_offsets[0][OSC1] = 0.0;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC1] = +(uni+1.0f)/(properties->unison_density_value-1);
                        if (uni < UNISON_DENSITY_MAX-1) {
							midi_num_offsets[uni+1][OSC1] = -(uni+1.0f)/(properties->unison_density_value-1);
						}
					}
                }
                else { // even density
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC1] = +(uni+2.0f)/properties->unison_density_value;
                        midi_num_offsets[uni+1][OSC1] = -(uni+2.0f)/properties->unison_density_value;
                    }
                }
                osc1_unison_detune_prev = -1.0f;
                osc1_unison_spread_filtered_prev = -1.0f;
                osc1_unison_density_value_prev = properties->unison_density_value;
            }

            // OSC 2
            if (properties->unison_density_value != osc2_unison_density_value_prev) {
                if (properties->unison_density_value == 1) {
					for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
						midi_num_offsets[uni][OSC2] = 0.0;
					}
                }
                else if (properties->unison_density_value % 2) { // odd density
                    midi_num_offsets[0][OSC2] = 0.0;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC2] = +(uni+1.0f)/(properties->unison_density_value-1);
						if (uni < UNISON_DENSITY_MAX-1) {
							midi_num_offsets[uni+1][OSC2] = -(uni+1.0f)/(properties->unison_density_value-1);
						}
					}
                }
                else { // even density
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC2] = +(uni+2.0f)/properties->unison_density_value;
                        midi_num_offsets[uni+1][OSC2] = -(uni+2.0f)/properties->unison_density_value;
                    }
                }
                osc2_unison_detune_prev = -1.0f;
                osc2_unison_spread_filtered_prev = -1.0f;
                osc2_unison_density_value_prev = properties->unison_density_value;
            }
            
            // OSC 3
            if (properties->unison_density_value != osc3_unison_density_value_prev) {
                if (properties->unison_density_value == 1) {
					for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
						midi_num_offsets[uni][OSC3] = 0.0;
					}
                }
                else if (properties->unison_density_value % 2) { // odd density
                    midi_num_offsets[0][OSC3] = 0.0;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC3] = +(uni+1.0f)/(properties->unison_density_value-1);
                        if (uni < UNISON_DENSITY_MAX-1) {
							midi_num_offsets[uni+1][OSC3] = -(uni+1.0f)/(properties->unison_density_value-1);
						}
					}
                }
                else { // even density
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        midi_num_offsets[uni+0][OSC3] = +(uni+2.0f)/properties->unison_density_value;
                        midi_num_offsets[uni+1][OSC3] = -(uni+2.0f)/properties->unison_density_value;
                    }
                }
                osc3_unison_detune_prev = -1.0f;
                osc3_unison_spread_filtered_prev = -1.0f;
                osc3_unison_density_value_prev = properties->unison_density_value;
            }
            
            // Spread
            TJBox_Float32 osc1_unison_spread_filtered = properties->unison_spread_filtered;
            TJBox_Float32 osc2_unison_spread_filtered = properties->unison_spread_filtered;
            TJBox_Float32 osc3_unison_spread_filtered = properties->unison_spread_filtered;
            
            // OSC 1
            if (osc1_unison_spread_filtered != osc1_unison_spread_filtered_prev) {
                TJBox_Float32 pan_offsets[UNISON_DENSITY_MAX];
                if (properties->unison_density_value == 1) {
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                        pan_offsets[uni] = 0.0;
                    }
                }
                else if (properties->unison_density_value % 2) { // odd density
                    pan_offsets[0] = 0.0;
                    int sign = 1;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+1.0f)/(properties->unison_density_value-1);
                        if (uni < UNISON_DENSITY_MAX-1) {
                            pan_offsets[uni+1] = -sign*(uni+1.0f)/(properties->unison_density_value-1);
                        }
                        sign *= -1;
                    }
                }
                else { // even density
                    int sign = 1;
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+2.0f)/properties->unison_density_value;
                        pan_offsets[uni+1] = -sign*(uni+2.0f)/properties->unison_density_value;
                        sign *= -1;
                    }
                }
                for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                    spread_left_mult[uni][OSC1]  = 0.5f + 0.5f*osc1_unison_spread_filtered*pan_offsets[uni];
                    spread_right_mult[uni][OSC1] = 0.5f - 0.5f*osc1_unison_spread_filtered*pan_offsets[uni];
                    if (properties->unison_density_value > 2) {
                        spread_left_mult[uni][OSC1] /= (1.0f + 0.5f*osc1_unison_spread_filtered);
                        spread_right_mult[uni][OSC1] /= (1.0f + 0.5f*osc1_unison_spread_filtered);
                    }
                    else if (properties->unison_density_value > 1) {
                        spread_left_mult[uni][OSC1] /= (1.0f + 0.5f*osc1_unison_spread_filtered);
                        spread_right_mult[uni][OSC1] /= (1.0f + 0.5f*osc1_unison_spread_filtered);
                    }
                }
                osc1_unison_spread_filtered_prev = osc1_unison_spread_filtered;
            }
            
            // OSC 2
            if (osc2_unison_spread_filtered != osc2_unison_spread_filtered_prev) {
                TJBox_Float32 pan_offsets[UNISON_DENSITY_MAX];
                if (properties->unison_density_value == 1) {
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                        pan_offsets[uni] = 0.0;
                    }
                }
                else if (properties->unison_density_value % 2) { // odd density
                    pan_offsets[0] = 0.0;
                    int sign = 1;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+1.0f)/(properties->unison_density_value-1);
                        if (uni < UNISON_DENSITY_MAX-1) {
                            pan_offsets[uni+1] = -sign*(uni+1.0f)/(properties->unison_density_value-1);
                        }
                        sign *= -1;
                    }
                }
                else { // even density
                    int sign = 1;
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+2.0f)/properties->unison_density_value;
                        pan_offsets[uni+1] = -sign*(uni+2.0f)/properties->unison_density_value;
                        sign *= -1;
                    }
                }
                for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                    spread_left_mult[uni][OSC2]  = 0.5f + 0.5f*osc2_unison_spread_filtered*pan_offsets[uni];
                    spread_right_mult[uni][OSC2] = 0.5f - 0.5f*osc2_unison_spread_filtered*pan_offsets[uni];
                    if (properties->unison_density_value > 2) {
                        spread_left_mult[uni][OSC2] /= (1.0f + 0.5f*osc2_unison_spread_filtered);
                        spread_right_mult[uni][OSC2] /= (1.0f + 0.5f*osc2_unison_spread_filtered);
                    }
                    else if (properties->unison_density_value > 1) {
                        spread_left_mult[uni][OSC2] /= (1.0f + 0.5f*osc2_unison_spread_filtered);
                        spread_right_mult[uni][OSC2] /= (1.0f + 0.5f*osc2_unison_spread_filtered);
                    }
                }
                osc2_unison_spread_filtered_prev = osc2_unison_spread_filtered;
            }
            
            // OSC 3
            if (osc3_unison_spread_filtered != osc3_unison_spread_filtered_prev) {
                TJBox_Float32 pan_offsets[UNISON_DENSITY_MAX];
                if (properties->unison_density_value == 1) {
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                        pan_offsets[uni] = 0.0;
                    }
                }
                else if (properties->unison_density_value % 2) { // odd density
                    pan_offsets[0] = 0.0;
                    int sign = 1;
                    for (int uni = 1; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+1.0f)/(properties->unison_density_value-1);
                        if (uni < UNISON_DENSITY_MAX-1) {
                            pan_offsets[uni+1] = -sign*(uni+1.0f)/(properties->unison_density_value-1);
                        }
                        sign *= -1;
                    }
                }
                else { // even density
                    int sign = 1;
                    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni+=2) {
                        pan_offsets[uni+0] = +sign*(uni+2.0f)/properties->unison_density_value;
                        pan_offsets[uni+1] = -sign*(uni+2.0f)/properties->unison_density_value;
                        sign *= -1;
                    }
                }
                for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
                    spread_left_mult[uni][OSC3]  = 0.5f + 0.5f*osc3_unison_spread_filtered*pan_offsets[uni];
                    spread_right_mult[uni][OSC3] = 0.5f - 0.5f*osc3_unison_spread_filtered*pan_offsets[uni];
                    if (properties->unison_density_value > 2) {
                        spread_left_mult[uni][OSC3] /= (1.0f + 0.5f*osc3_unison_spread_filtered);
                        spread_right_mult[uni][OSC3] /= (1.0f + 0.5f*osc3_unison_spread_filtered);
                    }
                    else if (properties->unison_density_value > 1) {
                        spread_left_mult[uni][OSC3] /= (1.0f + 0.5f*osc3_unison_spread_filtered);
                        spread_right_mult[uni][OSC3] /= (1.0f + 0.5f*osc3_unison_spread_filtered);
                    }
                }
                osc3_unison_spread_filtered_prev = osc3_unison_spread_filtered;
            }
            
            // Position, Mods
            int osc1_note_pos = (int)osc1_note;
            if (osc1_note_pos < 0) {
                osc1_note_pos = 0;
            }
            else if (osc1_note_pos > 90) {
                osc1_note_pos = 90;
            }
            int osc2_note_pos = (int)osc2_note;
            if (osc2_note_pos < 0) {
                osc2_note_pos = 0;
            }
            else if (osc2_note_pos > 90) {
                osc2_note_pos = 90;
            }
            int osc3_note_pos = (int)osc3_note;
            if (osc3_note_pos < 0) {
                osc3_note_pos = 0;
            }
            else if (osc3_note_pos > 90) {
                osc3_note_pos = 90;
            }
            int positions[NUM_WAVES][NUM_OSCILLATORS];
            int mod1_selects[NUM_WAVES][NUM_OSCILLATORS];
            int mod2_selects[NUM_WAVES][NUM_OSCILLATORS];
            int mod1_amts[NUM_WAVES][NUM_OSCILLATORS];
            int mod2_amts[NUM_WAVES][NUM_OSCILLATORS];
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave < VK_1_WAVE) {
                    positions[wave][OSC1] = osc1_note_pos;
                    positions[wave][OSC2] = osc2_note_pos;
                    positions[wave][OSC3] = osc3_note_pos;
                }
                else {
                    float4x32 shape_input = routing->get_osc_shape_input();
                    positions[wave][OSC1] = (int)(255*clip(properties->osc1_shape_filtered + routing->get_matrix_output(properties->osc1_shape_mod_selection, properties->osc1_shape_mod_amount_value, voice)[0] + properties->audio_in_osc1_shape_trim*shape_input[OSC1] + properties->cv_in_osc1_shape_value) + 0.5f);
                    positions[wave][OSC2] = (int)(255*clip(properties->osc2_shape_filtered + routing->get_matrix_output(properties->osc2_shape_mod_selection, properties->osc2_shape_mod_amount_value, voice)[0] + properties->audio_in_osc2_shape_trim*shape_input[OSC2] + properties->cv_in_osc2_shape_value) + 0.5f);
                    positions[wave][OSC3] = (int)(255*clip(properties->osc3_shape_filtered + routing->get_matrix_output(properties->osc3_shape_mod_selection, properties->osc3_shape_mod_amount_value, voice)[0] + properties->audio_in_osc3_shape_trim*shape_input[OSC3] + properties->cv_in_osc3_shape_value) + 0.5f);
                }
                mod1_selects[wave][OSC1] = MOD_SELECT_OFF;
                mod1_selects[wave][OSC2] = MOD_SELECT_OFF;
                mod1_selects[wave][OSC3] = MOD_SELECT_OFF;
                mod1_amts[wave][OSC1] = 0;
                mod1_amts[wave][OSC2] = 0;
                mod1_amts[wave][OSC3] = 0;
                if (wave == RECT_WAVE) {
                    mod1_selects[wave][OSC1] = MOD_SELECT_PD;
                    mod1_selects[wave][OSC2] = MOD_SELECT_PD;
                    mod1_selects[wave][OSC3] = MOD_SELECT_PD;
                    float4x32 shape_input = routing->get_osc_shape_input();
                    mod1_amts[wave][OSC1] = (int)(MOD_AMT_MAX*clip(properties->osc1_shape_filtered + routing->get_matrix_output(properties->osc1_shape_mod_selection, properties->osc1_shape_mod_amount_value, voice)[0] + properties->audio_in_osc1_shape_trim*shape_input[OSC1] + properties->cv_in_osc1_shape_value) + 0.5f);
                    mod1_amts[wave][OSC2] = (int)(MOD_AMT_MAX*clip(properties->osc2_shape_filtered + routing->get_matrix_output(properties->osc2_shape_mod_selection, properties->osc2_shape_mod_amount_value, voice)[0] + properties->audio_in_osc2_shape_trim*shape_input[OSC2] + properties->cv_in_osc2_shape_value) + 0.5f);
                    mod1_amts[wave][OSC3] = (int)(MOD_AMT_MAX*clip(properties->osc3_shape_filtered + routing->get_matrix_output(properties->osc3_shape_mod_selection, properties->osc3_shape_mod_amount_value, voice)[0] + properties->audio_in_osc3_shape_trim*shape_input[OSC3] + properties->cv_in_osc3_shape_value) + 0.5f);
                }
                mod2_selects[wave][OSC1] = MOD_SELECT_OFF;
                mod2_selects[wave][OSC2] = MOD_SELECT_OFF;
                mod2_selects[wave][OSC3] = MOD_SELECT_OFF;
                mod2_amts[wave][OSC1] = 0;
                mod2_amts[wave][OSC2] = 0;
                mod2_amts[wave][OSC3] = 0;
                if (properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_HARD_SYNC && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    mod2_selects[wave][OSC2] = MOD_SELECT_HARD_SYNC;
                    mod2_amts[wave][OSC2] = (int)(0.125*MOD_AMT_MAX*frequencies[0][OSC2]/frequencies[0][OSC1] + 0.5f);
                }
                else if (properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_REVERSE_SYNC && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    mod2_selects[wave][OSC2] = MOD_SELECT_SOFT_SYNC;
                    mod2_amts[wave][OSC2] = (int)(0.125*MOD_AMT_MAX*frequencies[0][OSC2]/frequencies[0][OSC1] + 0.5f);
                }
                if (properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_HARD_SYNC && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    mod2_selects[wave][OSC3] = MOD_SELECT_HARD_SYNC;
                    mod2_amts[wave][OSC3] = (int)(0.125*MOD_AMT_MAX*frequencies[0][OSC3]/frequencies[0][OSC1] + 0.5f);
                }
                else if (properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_REVERSE_SYNC && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    mod2_selects[wave][OSC3] = MOD_SELECT_SOFT_SYNC;
                    mod2_amts[wave][OSC3] = (int)(0.125*MOD_AMT_MAX*frequencies[0][OSC3]/frequencies[0][OSC1] + 0.5f);
                }
            }
            int densities[NUM_OSCILLATORS] = {properties->unison_density_value, properties->unison_density_value, properties->unison_density_value};
            
            bool cross_fade = wavetables->load_waveforms(voice, densities, frequencies_with_sync, wave_used_by_osc, positions, mod1_selects, mod2_selects, mod1_amts, mod2_amts);
            if (cross_fade && !force_update) {
                WriteDebug("cross fade! positions = %d, %d, %d mod1_amt = %d, %d, %d mod2_amt = %d, %d, %d\n", positions[SINE_WAVE][OSC1], positions[SINE_WAVE][OSC2], positions[SINE_WAVE][OSC3], mod1_amts[SINE_WAVE][OSC1], mod1_amts[SINE_WAVE][OSC2], mod1_amts[SINE_WAVE][OSC3], mod2_amts[SINE_WAVE][OSC1], mod2_amts[SINE_WAVE][OSC2], mod2_amts[SINE_WAVE][OSC3]);
                cross_fade_counter = 0;
            }

            oversample_factor = 1;
            if (properties->osc1_linear_fm_mod_selection != OSC1_LINEAR_FM_MOD_SELECTION_OFF ||
                properties->osc2_linear_fm_mod_selection != OSC2_LINEAR_FM_MOD_SELECTION_OFF ||
                properties->osc3_linear_fm_mod_selection != OSC3_LINEAR_FM_MOD_SELECTION_OFF ||
                properties->audio_in_osc1_linear_fm_connected ||
                properties->audio_in_osc2_linear_fm_connected ||
                properties->audio_in_osc3_linear_fm_connected) {
                if (properties->osc_cpu == OSC_CPU_HIGH) {
                    oversample_factor = 4;
                }
                else if (properties->osc_cpu == OSC_CPU_MEDIUM) {
                    oversample_factor = 2;
                }
                else {
                    oversample_factor = 1;
                }
            }
            if (oversample_factor != oversample_factor_prev) {
                force_update = true;
                oversample_factor_prev = oversample_factor;
            }
        }
        if (my_counter % OSC_FREQUENCY_UPDATE_DIVIDER == 0 || force_update) {
            if (frequency_modulation_lf) {
                osc_process_freqeuency();
            }
        }

        // fast rate
        if (!frequency_modulation_lf) {
            osc_process_freqeuency();
        }
                
        // Oscillator 1
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            osc1_note = osc_note[uni][OSC1];
            float offset_mult = ((float)uni)/((float)properties->unison_density_value);
            osc1_note += 0.003f*properties->osc_jitter*jitter_walk[UNISON_DENSITY_MAX*OSC1 + uni]->tick(INTERNAL_SAMPLE_RATE, (0.98f  + offset_mult*0.04f)*3000.0f);
            osc1_note += 0.004f*properties->osc_drift*drift_walk[UNISON_DENSITY_MAX*OSC1 + uni]->tick(INTERNAL_SAMPLE_RATE, 2.6f + offset_mult*0.4f);
            if (osc1_note != osc_note_prev[uni][OSC1] || force_update) {
                if (osc1_note > 135) {
                    osc1_note = 135;
                }
                frequencies[uni][OSC1] = midi_to_freq_sr(osc1_note)/oversample_factor;
                frequencies_with_sync[uni][OSC1] = frequencies[uni][OSC1];
                osc_note_prev[uni][OSC1] = osc1_note;
            }
            if (force_update) {
                frequencies_filtered[uni][OSC1] = frequencies[uni][OSC1];
            }
        }
        
        // Oscillator 2
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            osc2_note = osc_note[uni][OSC2];
            float offset_mult = ((float)uni)/((float)properties->unison_density_value);
            osc2_note += 0.003f*properties->osc_jitter*jitter_walk[UNISON_DENSITY_MAX*OSC2 + uni]->tick(INTERNAL_SAMPLE_RATE, (1.02f + offset_mult*0.04f)*3000.0f);
            osc1_note += 0.004f*properties->osc_drift*drift_walk[UNISON_DENSITY_MAX*OSC2 + uni]->tick(INTERNAL_SAMPLE_RATE, 3.0f + offset_mult*0.4f);
            if (osc2_note != osc_note_prev[uni][OSC2] || force_update) {
                if (osc2_note > 135) {
                    osc2_note = 135;
                }
                frequencies[uni][OSC2] = midi_to_freq_sr(osc2_note)/oversample_factor;
                frequencies_with_sync[uni][OSC2] = frequencies[uni][OSC2];
                if ((properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_HARD_SYNC || properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_REVERSE_SYNC) && frequencies[uni][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    frequencies_with_sync[uni][OSC2] = frequencies[uni][OSC1];
                }
                osc_note_prev[uni][OSC2] = osc2_note;
            }
            if (force_update) {
                frequencies_filtered[uni][OSC2] = frequencies[uni][OSC2];
            }
        }
        
        // Oscillator 3
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            osc3_note = osc_note[uni][OSC3];
            float offset_mult = ((float)uni)/((float)properties->unison_density_value);
            osc3_note += 0.003f*properties->osc_jitter*jitter_walk[UNISON_DENSITY_MAX*OSC3 + uni]->tick(INTERNAL_SAMPLE_RATE, (0.94f + offset_mult*0.04f)*3000.0f);
            osc1_note += 0.004f*properties->osc_drift*drift_walk[UNISON_DENSITY_MAX*OSC3 + uni]->tick(INTERNAL_SAMPLE_RATE, 3.4f + offset_mult*0.4f);
            if (osc3_note != osc_note_prev[uni][OSC3] || force_update) {
                if (osc3_note > 135) {
                    osc3_note = 135;
                }
                frequencies[uni][OSC3] = midi_to_freq_sr(osc3_note)/oversample_factor;
                frequencies_with_sync[uni][OSC3] = frequencies[uni][OSC3];
                if ((properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_HARD_SYNC || properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_REVERSE_SYNC) && frequencies[uni][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                    frequencies_with_sync[uni][OSC3] = frequencies[uni][OSC1];
                }
                osc_note_prev[uni][OSC3] = osc3_note;
            }
            if (force_update) {
                frequencies_filtered[uni][OSC3] = frequencies[uni][OSC3];
            }
        }
        
        // Linear FM
        float4x32 fm_phase = zeros;
        
        if (linear_fm_used) {
            fm_phase[OSC1] = 8.0f*(routing->get_matrix_output(properties->osc1_linear_fm_mod_selection, properties->osc1_linear_fm_mod_amount_value, voice))[0];
            fm_phase[OSC2] = 8.0f*(routing->get_matrix_output(properties->osc2_linear_fm_mod_selection, properties->osc2_linear_fm_mod_amount_value, voice))[0];
            fm_phase[OSC3] = 8.0f*(routing->get_matrix_output(properties->osc3_linear_fm_mod_selection, properties->osc3_linear_fm_mod_amount_value, voice))[0];
            if (properties->osc1_linear_fm_mod_selection == OSC1_LINEAR_FM_MOD_SELECTION_OSC1_SINE ||
                properties->osc1_linear_fm_mod_selection == OSC1_LINEAR_FM_MOD_SELECTION_OSC1_TRI ||
                properties->osc1_linear_fm_mod_selection == OSC1_LINEAR_FM_MOD_SELECTION_OSC1_SAW ||
                properties->osc1_linear_fm_mod_selection == OSC1_LINEAR_FM_MOD_SELECTION_OSC1_RECT ||
                properties->osc1_linear_fm_mod_selection == OSC1_LINEAR_FM_MOD_SELECTION_OSC1_VK_1) {
                fm_phase[OSC1] *= 0.068f;
            }
            if (properties->osc2_linear_fm_mod_selection == OSC2_LINEAR_FM_MOD_SELECTION_OSC2_SINE ||
                properties->osc2_linear_fm_mod_selection == OSC2_LINEAR_FM_MOD_SELECTION_OSC2_TRI ||
                properties->osc2_linear_fm_mod_selection == OSC2_LINEAR_FM_MOD_SELECTION_OSC2_SAW ||
                properties->osc2_linear_fm_mod_selection == OSC2_LINEAR_FM_MOD_SELECTION_OSC2_RECT ||
                properties->osc2_linear_fm_mod_selection == OSC2_LINEAR_FM_MOD_SELECTION_OSC2_VK_1) {
                fm_phase[OSC2] *= 0.068f;
            }
            if (properties->osc3_linear_fm_mod_selection == OSC3_LINEAR_FM_MOD_SELECTION_OSC3_SINE ||
                properties->osc3_linear_fm_mod_selection == OSC3_LINEAR_FM_MOD_SELECTION_OSC3_TRI ||
                properties->osc3_linear_fm_mod_selection == OSC3_LINEAR_FM_MOD_SELECTION_OSC3_SAW ||
                properties->osc3_linear_fm_mod_selection == OSC3_LINEAR_FM_MOD_SELECTION_OSC3_RECT ||
                properties->osc3_linear_fm_mod_selection == OSC3_LINEAR_FM_MOD_SELECTION_OSC3_VK_1) {
                fm_phase[OSC3] *= 0.068f;
            }
            
            // Self FM with Sync
            if ((properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_HARD_SYNC || properties->osc2_hard_sync == OSC2_HARD_SYNC_OSC_1_REVERSE_SYNC) && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                fm_phase[OSC2] *= frequencies[0][OSC1]/frequencies[0][OSC2];
            }
            if ((properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_HARD_SYNC || properties->osc3_hard_sync == OSC3_HARD_SYNC_OSC_1_REVERSE_SYNC) && frequencies[0][OSC1] > 8.0f/INTERNAL_SAMPLE_RATE) {
                fm_phase[OSC3] *= frequencies[0][OSC1]/frequencies[0][OSC3];
            }
            
            // FM Inputs
            float4x32 fm_input = routing->get_osc_fm_input();
            fm_phase[OSC1] += 8.0f*properties->audio_in_osc1_linear_fm_trim*fm_input[OSC1];
            fm_phase[OSC2] += 8.0f*properties->audio_in_osc2_linear_fm_trim*fm_input[OSC2];
            fm_phase[OSC3] += 8.0f*properties->audio_in_osc3_linear_fm_trim*fm_input[OSC3];
            fm_phase[OSC1] += 8.0f*properties->cv_in_osc1_linear_fm_value;
            fm_phase[OSC2] += 8.0f*properties->cv_in_osc2_linear_fm_value;
            fm_phase[OSC3] += 8.0f*properties->cv_in_osc3_linear_fm_value;
            
            if (fm_phase[OSC1] < -32.0f) {
                fm_phase[OSC1] = -32.0f;
            }
            else if (fm_phase[OSC1] > 32.0f) {
                fm_phase[OSC1] = 32.0f;
            }
            if (fm_phase[OSC2] < -32.0f) {
                fm_phase[OSC2] = -32.0f;
            }
            else if (fm_phase[OSC2] > 32.0f) {
                fm_phase[OSC2] = 32.0f;
            }
            if (fm_phase[OSC3] < -32.0f) {
                fm_phase[OSC3] = -32.0f;
            }
            else if (fm_phase[OSC3] > 32.0f) {
                fm_phase[OSC3] = 32.0f;
            }
        }
        
        if (oversample_factor == 1) {
            if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
                for (int wave = 0; wave < NUM_WAVES; wave++) {
                    if (wave_used_at_all[wave]) {
                        output[wave][0] = zeros;
                        output[wave][1] = zeros;
                    }
                }
                wavetables->waveforms_tick_no_incr(wave_used_at_all, wave_used_by_osc, voice, output, x, fm_phase, properties->unison_density_value, spread_left_mult, spread_right_mult);
                TJBox_Float32 cross_fader = (TJBox_Float32)cross_fade_counter/OSC_UPDATE_DIVIDER;
                float4x32 cross_fader_vec = {cross_fader, cross_fader, cross_fader, cross_fader};
                for (int wave = 0; wave < NUM_WAVES; wave++) {
                    if (wave_used_at_all[wave]) {
                        output_prev[wave][0] = zeros;
                        output_prev[wave][1] = zeros;
                    }
                }
                wavetables->waveforms_prev_tick(wave_used_at_all, wave_used_by_osc, voice, output_prev, x, fm_phase, frequencies_with_sync, frequencies_filtered, properties->unison_density_value, spread_left_mult, spread_right_mult);
                for (int wave = 0; wave < NUM_WAVES; wave++) {
                    if (wave_used_at_all[wave]) {
                        output[wave][0] = cross_fader_vec*output[wave][0] + (ones - cross_fader_vec)*output_prev[wave][0];
                        output[wave][1] = cross_fader_vec*output[wave][1] + (ones - cross_fader_vec)*output_prev[wave][1];
                    }
                }
            }
            else {
                for (int wave = 0; wave < NUM_WAVES; wave++) {
                    if (wave_used_at_all[wave]) {
                        output[wave][0] = zeros;
                        output[wave][1] = zeros;
                    }
                }
                wavetables->waveforms_tick(wave_used_at_all, wave_used_by_osc, voice, output, x, fm_phase, frequencies_with_sync, frequencies_filtered, properties->unison_density_value, spread_left_mult, spread_right_mult);
            }
        }
        else {
            in_samples->pushSample(fm_phase);
            oversampler->upsample(in_samples, up_samples, oversample_factor);
            while (up_samples->offset() > 0) {
                fm_phase = up_samples->popSample();
                if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
                    for (int wave = 0; wave < NUM_WAVES; wave++) {
                        if (wave_used_at_all[wave]) {
                            output[wave][0] = zeros;
                            output[wave][1] = zeros;
                        }
                    }
                    wavetables->waveforms_tick_no_incr(wave_used_at_all, wave_used_by_osc, voice, output, x, fm_phase, properties->unison_density_value, spread_left_mult, spread_right_mult);
                    TJBox_Float32 cross_fader = (TJBox_Float32)cross_fade_counter/OSC_UPDATE_DIVIDER;
                    float4x32 cross_fader_vec = {cross_fader, cross_fader, cross_fader, cross_fader};
                    for (int wave = 0; wave < NUM_WAVES; wave++) {
                        if (wave_used_at_all[wave]) {
                            output_prev[wave][0] = zeros;
                            output_prev[wave][1] = zeros;
                        }
                    }
                    wavetables->waveforms_prev_tick(wave_used_at_all, wave_used_by_osc, voice, output_prev, x, fm_phase, frequencies_with_sync, frequencies_filtered, properties->unison_density_value, spread_left_mult, spread_right_mult);
                    for (int wave = 0; wave < NUM_WAVES; wave++) {
                        if (wave_used_at_all[wave]) {
                            output[wave][0] = cross_fader_vec*output[wave][0] + (ones - cross_fader_vec)*output_prev[wave][0];
                            output[wave][1] = cross_fader_vec*output[wave][1] + (ones - cross_fader_vec)*output_prev[wave][1];
                        }
                    }
                }
                else {
                    for (int wave = 0; wave < NUM_WAVES; wave++) {
                        if (wave_used_at_all[wave]) {
                            output[wave][0] = zeros;
                            output[wave][1] = zeros;
                        }
                    }
                    wavetables->waveforms_tick(wave_used_at_all, wave_used_by_osc, voice, output, x, fm_phase, frequencies_with_sync, frequencies_filtered, properties->unison_density_value, spread_left_mult, spread_right_mult);
                }
                
                for (int wave = 0; wave < NUM_WAVES; wave++) {
                    if (wave_used_at_all[wave]) {
                        calc_samples[wave][0]->pushSample(output[wave][0]);
                        calc_samples[wave][1]->pushSample(output[wave][1]);
                    }
                }
            }
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave_used_at_all[wave]) {
                    oversampler->downsample(calc_samples[wave][0], out_samples[wave][0], oversample_factor);
                    oversampler->downsample(calc_samples[wave][1], out_samples[wave][1], oversample_factor);
                    output[wave][0] = out_samples[wave][0]->popSample();
                    output[wave][1] = out_samples[wave][1]->popSample();
                }
            }
        }
        if (cross_fade_counter < OSC_UPDATE_DIVIDER) {
            cross_fade_counter++;
        }
        
        float4x32 unison_normalizer_vec = ones;
        if (properties->unison_density_value == 2) {
            float4x32 unison_normalizer_vec_tmp = {0.4f, 0.4f, 0.4f, 0.4f};
            unison_normalizer_vec = unison_normalizer_vec_tmp;
        }
        else if (properties->unison_density_value == 3) {
            float4x32 unison_normalizer_vec_tmp = {0.36f, 0.36f, 0.36f, 0.36f};
            unison_normalizer_vec = unison_normalizer_vec_tmp;
        }
        else if (properties->unison_density_value == 4) {
            float4x32 unison_normalizer_vec_tmp = {0.32f, 0.32f, 0.32f, 0.32f};
            unison_normalizer_vec = unison_normalizer_vec_tmp;
        }
        
        for (int wave = 0; wave < NUM_WAVES; wave++) {
            if (wave_used_at_all[wave]) {
                output[wave][0] *= eights*unison_normalizer_vec;
                output[wave][1] *= eights*unison_normalizer_vec;
            }
        }
        
        routing->set_osc_output(voice, output);
        
        // Noise
        TJBox_Float32 pink_noise_sample = pink_filter->tick(noise->tick());
        float4x32 pink_noise_vec = {pink_noise_sample, pink_noise_sample, pink_noise_sample, pink_noise_sample};
        routing->set_pink_noise(voice, pink_noise_vec);

        TJBox_Float32 white_noise_sample = noise->tick();
        float4x32 white_noise_vec = {white_noise_sample, white_noise_sample, white_noise_sample, white_noise_sample};
        routing->set_white_noise(voice, white_noise_vec);

		if (outputs) {
		}
        
        force_update = false;
    }

    inline void osc_process_freqeuency(void) {
        TJBox_Float32 osc1_midi_num_diff = 0.0;
        TJBox_Float32 osc2_midi_num_diff = 0.0;
        TJBox_Float32 osc3_midi_num_diff = 0.0;
        if (properties->osc1_frequency_mod_1_selection != OSC1_FREQUENCY_MOD_1_SELECTION_NOTE && properties->osc1_frequency_mod_2_selection != OSC1_FREQUENCY_MOD_2_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
            osc1_midi_num_diff = 48;
        }
        if (properties->osc2_frequency_mod_1_selection != OSC2_FREQUENCY_MOD_1_SELECTION_NOTE && properties->osc2_frequency_mod_2_selection != OSC2_FREQUENCY_MOD_2_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
            osc2_midi_num_diff = 48;
        }
        if (properties->osc3_frequency_mod_1_selection != OSC3_FREQUENCY_MOD_1_SELECTION_NOTE && properties->osc3_frequency_mod_2_selection != OSC3_FREQUENCY_MOD_2_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
            osc3_midi_num_diff = 48;
        }
        bool osc1_frequency_mod_1_selection_note = false;
        int osc1_sync_time = properties->osc1_sync_time;
        if (properties->osc1_range == OSC1_RANGE_SYNC) {
            osc1_sync_time = (int)(0.5f + osc1_sync_time + OSC1_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc1_frequency_mod_1_selection, properties->osc1_frequency_mod_1_amount_value, voice))[0]);
            osc1_sync_time = (int)(0.5f + osc1_sync_time + OSC1_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc1_frequency_mod_2_selection, properties->osc1_frequency_mod_2_amount_value, voice))[0]);
            if (osc1_sync_time > OSC1_SYNC_TIME_MAX) {
                osc1_sync_time = OSC1_SYNC_TIME_MAX;
            }
            else if (osc1_sync_time < OSC1_SYNC_TIME_MIN) {
                osc1_sync_time = OSC1_SYNC_TIME_MIN;
            }
        }
        else {
            if (properties->osc1_frequency_mod_1_selection == OSC1_FREQUENCY_MOD_1_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc1_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc1_frequency_mod_1_selection, properties->osc1_frequency_mod_1_amount_value, voice))[OSC1]);
                osc1_frequency_mod_1_selection_note = true;
            }
            else if (properties->osc1_frequency_mod_1_selection == OSC1_FREQUENCY_MOD_1_SELECTION_NOTE) {
                osc1_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc1_frequency_mod_1_selection, properties->osc1_frequency_mod_1_amount_value, voice))[OSC1];
            }
            else {
                osc1_midi_num_diff += 48*(routing->get_matrix_output(properties->osc1_frequency_mod_1_selection, properties->osc1_frequency_mod_1_amount_value, voice))[0];
            }
            if (properties->osc1_frequency_mod_2_selection == OSC1_FREQUENCY_MOD_2_SELECTION_NOTE && !osc1_frequency_mod_1_selection_note && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc1_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc1_frequency_mod_2_selection, properties->osc1_frequency_mod_2_amount_value, voice))[OSC1]);
            }
            else if (properties->osc1_frequency_mod_2_selection == OSC1_FREQUENCY_MOD_2_SELECTION_NOTE) {
                osc1_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc1_frequency_mod_2_selection, properties->osc1_frequency_mod_2_amount_value, voice))[OSC1];
            }
            else {
                osc1_midi_num_diff += 48*(routing->get_matrix_output(properties->osc1_frequency_mod_2_selection, properties->osc1_frequency_mod_2_amount_value, voice))[0];
            }
        }
        bool osc2_frequency_mod_1_selection_note = false;
        int osc2_sync_time = properties->osc2_sync_time;
        if (properties->osc2_range == OSC2_RANGE_SYNC) {
            osc2_sync_time = (int)(0.5f + osc2_sync_time + OSC2_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc2_frequency_mod_1_selection, properties->osc2_frequency_mod_1_amount_value, voice))[0]);
            osc2_sync_time = (int)(0.5f + osc2_sync_time + OSC2_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc2_frequency_mod_2_selection, properties->osc2_frequency_mod_2_amount_value, voice))[0]);
            if (osc2_sync_time > OSC2_SYNC_TIME_MAX) {
                osc2_sync_time = OSC2_SYNC_TIME_MAX;
            }
            else if (osc2_sync_time < OSC2_SYNC_TIME_MIN) {
                osc2_sync_time = OSC2_SYNC_TIME_MIN;
            }
        }
        else {
            if (properties->osc2_frequency_mod_1_selection == OSC2_FREQUENCY_MOD_1_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc2_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc2_frequency_mod_1_selection, properties->osc2_frequency_mod_1_amount_value, voice))[OSC2]);
                osc2_frequency_mod_1_selection_note = true;
            }
            else if (properties->osc2_frequency_mod_1_selection == OSC2_FREQUENCY_MOD_1_SELECTION_NOTE) {
                osc2_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc2_frequency_mod_1_selection, properties->osc2_frequency_mod_1_amount_value, voice))[OSC2];
            }
            else {
                osc2_midi_num_diff += 48*(routing->get_matrix_output(properties->osc2_frequency_mod_1_selection, properties->osc2_frequency_mod_1_amount_value, voice))[0];
            }
            if (properties->osc2_frequency_mod_2_selection == OSC2_FREQUENCY_MOD_2_SELECTION_NOTE && !osc2_frequency_mod_1_selection_note && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc2_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc2_frequency_mod_2_selection, properties->osc2_frequency_mod_2_amount_value, voice))[OSC2]);
            }
            else if (properties->osc2_frequency_mod_2_selection == OSC2_FREQUENCY_MOD_2_SELECTION_NOTE) {
                osc2_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc2_frequency_mod_2_selection, properties->osc2_frequency_mod_2_amount_value, voice))[OSC2];
            }
            else {
                osc2_midi_num_diff += 48*(routing->get_matrix_output(properties->osc2_frequency_mod_2_selection, properties->osc2_frequency_mod_2_amount_value, voice))[0];
            }
        }
        bool osc3_frequency_mod_1_selection_note = false;
        int osc3_sync_time = properties->osc3_sync_time;
        if (properties->osc3_range == OSC3_RANGE_SYNC) {
            osc3_sync_time = (int)(0.5f + osc3_sync_time + OSC3_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc3_frequency_mod_1_selection, properties->osc3_frequency_mod_1_amount_value, voice))[0]);
            osc3_sync_time = (int)(0.5f + osc3_sync_time + OSC3_SYNC_TIME_MAX*(routing->get_matrix_output(properties->osc3_frequency_mod_2_selection, properties->osc3_frequency_mod_2_amount_value, voice))[0]);
            if (osc3_sync_time > OSC2_SYNC_TIME_MAX) {
                osc3_sync_time = OSC2_SYNC_TIME_MAX;
            }
            else if (osc3_sync_time < OSC3_SYNC_TIME_MIN) {
                osc3_sync_time = OSC3_SYNC_TIME_MIN;
            }
        }
        else {
            if (properties->osc3_frequency_mod_1_selection == OSC3_FREQUENCY_MOD_1_SELECTION_NOTE && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc3_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc3_frequency_mod_1_selection, properties->osc3_frequency_mod_1_amount_value, voice))[OSC3]);
                osc3_frequency_mod_1_selection_note = true;
            }
            else if (properties->osc3_frequency_mod_1_selection == OSC3_FREQUENCY_MOD_1_SELECTION_NOTE) {
                osc3_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc3_frequency_mod_1_selection, properties->osc3_frequency_mod_1_amount_value, voice))[OSC3];
            }
            else {
                osc3_midi_num_diff += 48*(routing->get_matrix_output(properties->osc3_frequency_mod_1_selection, properties->osc3_frequency_mod_1_amount_value, voice))[0];
            }
            if (properties->osc3_frequency_mod_2_selection == OSC3_FREQUENCY_MOD_2_SELECTION_NOTE && !osc3_frequency_mod_1_selection_note && properties->pitch_mod_selection != PITCH_MOD_SELECTION_NOTE) {
                osc3_midi_num_diff += 127*(0.5f + 0.5f*(routing->get_matrix_output(properties->osc3_frequency_mod_2_selection, properties->osc3_frequency_mod_2_amount_value, voice))[OSC3]);
            }
            else if (properties->osc3_frequency_mod_2_selection == OSC3_FREQUENCY_MOD_2_SELECTION_NOTE) {
                osc3_midi_num_diff += 0.5f*127*(routing->get_matrix_output(properties->osc3_frequency_mod_2_selection, properties->osc3_frequency_mod_2_amount_value, voice))[OSC3];
            }
            else {
                osc3_midi_num_diff += 48*(routing->get_matrix_output(properties->osc3_frequency_mod_2_selection, properties->osc3_frequency_mod_2_amount_value, voice))[0];
            }
        }
        if (properties->pitch_mod_selection == PITCH_MOD_SELECTION_NOTE && !osc1_frequency_mod_1_selection_note && !osc2_frequency_mod_1_selection_note && !osc3_frequency_mod_1_selection_note) {
            float4x32 mod = routing->get_matrix_output(properties->pitch_mod_selection, properties->pitch_mod_amount_value, voice);
            osc1_midi_num_diff += 127*(0.5f + 0.5f*mod[OSC1]);
            osc2_midi_num_diff += 127*(0.5f + 0.5f*mod[OSC2]);
            osc3_midi_num_diff += 127*(0.5f + 0.5f*mod[OSC3]);
        }
        else {
            TJBox_Float32 mod = 48*(routing->get_matrix_output(properties->pitch_mod_selection, properties->pitch_mod_amount_value, voice))[0];
            osc1_midi_num_diff += mod;
            osc2_midi_num_diff += mod;
            osc3_midi_num_diff += mod;
        }
        
        float4x32 freq_input = routing->get_osc_frequency_input();
        osc1_midi_num_diff += 48*properties->audio_in_osc1_frequency_trim*freq_input[OSC1];
        osc2_midi_num_diff += 48*properties->audio_in_osc2_frequency_trim*freq_input[OSC2];
        osc3_midi_num_diff += 48*properties->audio_in_osc3_frequency_trim*freq_input[OSC3];
        osc1_midi_num_diff += 48*properties->cv_in_osc1_frequency_value;
        osc2_midi_num_diff += 48*properties->cv_in_osc2_frequency_value;
        osc3_midi_num_diff += 48*properties->cv_in_osc3_frequency_value;
        
        osc1_midi_num_diff -= 48;
        osc2_midi_num_diff -= 48;
        osc3_midi_num_diff -= 48;
        osc1_midi_num_diff *= properties->osc1_tracking_value;
        osc2_midi_num_diff *= properties->osc2_tracking_value;
        osc3_midi_num_diff *= properties->osc3_tracking_value;
        TJBox_Float32 osc1_midi_num = 48 + osc1_midi_num_diff;
        TJBox_Float32 osc2_midi_num = 48 + osc2_midi_num_diff;
        TJBox_Float32 osc3_midi_num = 48 + osc3_midi_num_diff;
        TJBox_Float32 midi_num_global_mod = 2.0f*(properties->pitch_bend_with_cv_filtered - 0.5f)*properties->bend_range;
        TJBox_Float32 osc1_midi_num_with_mod = osc1_midi_num + midi_num_global_mod;
        TJBox_Float32 osc2_midi_num_with_mod = osc2_midi_num + midi_num_global_mod;
        TJBox_Float32 osc3_midi_num_with_mod = osc3_midi_num + midi_num_global_mod;
        
        TJBox_Float32 osc1_fine_value = -0.5f + properties->osc1_fine;
        TJBox_Float32 osc2_fine_value = -0.5f + properties->osc2_fine;
        TJBox_Float32 osc3_fine_value = -0.5f + properties->osc3_fine;
        
        TJBox_Float32 osc1_unison_detune = properties->unison_detune;
        TJBox_Float32 osc2_unison_detune = properties->unison_detune;
        TJBox_Float32 osc3_unison_detune = properties->unison_detune;
        
        // Oscillator 1
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            TJBox_Float32 midi_num_offset = midi_num_offsets[uni][OSC1];
            int octave = properties->osc1_range-4;
            TJBox_Float32 semi = (TJBox_Float32)properties->osc1_semi_value;
            TJBox_Float32 fine = osc1_fine_value;
            if (properties->osc1_range == OSC1_RANGE_LOW) {
                octave += -(6 - properties->osc1_low_octave);
                semi = properties->osc1_low_semitones_value;
                fine = 0.0;
            }
            else if (properties->osc1_range == OSC1_RANGE_SYNC) {
                x[uni][OSC1] = get_synced_x(OSC1, uni, osc1_sync_time, properties->osc1_sync_fine);
            }
            osc1_note = osc1_midi_num_with_mod + 12*octave + semi + fine + 0.75f*midi_num_offset*2.4f*osc1_unison_detune*osc1_unison_detune*osc1_unison_detune;
            osc_note[uni][OSC1] = osc1_note;
        }
        
        // Oscillator 2
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            TJBox_Float32 midi_num_offset = midi_num_offset = midi_num_offsets[uni][OSC2];
            int octave = properties->osc2_range-4;
            TJBox_Float32 semi = (TJBox_Float32)properties->osc2_semi_value;
            TJBox_Float32 fine = osc2_fine_value;
            if (properties->osc2_range == OSC2_RANGE_LOW) {
                octave += -(6 - properties->osc2_low_octave);
                semi = properties->osc2_low_semitones_value;
                fine = 0.0;
            }
            else if (properties->osc2_range == OSC2_RANGE_SYNC) {
                x[uni][OSC2] = get_synced_x(OSC2, uni, osc2_sync_time, properties->osc2_sync_fine);
            }
            osc2_note = osc2_midi_num_with_mod + 12*octave + semi + fine + 0.75f*midi_num_offset*2.4f*osc2_unison_detune*osc2_unison_detune*osc2_unison_detune;
            osc_note[uni][OSC2] = osc2_note;
        }
        
        // Oscillator 3
        for (int uni = 0; uni < properties->unison_density_value; uni++) {
            TJBox_Float32 midi_num_offset = midi_num_offset = midi_num_offsets[uni][OSC3];
            int octave = properties->osc3_range-4;
            TJBox_Float32 semi = (TJBox_Float32)properties->osc3_semi_value;
            TJBox_Float32 fine = osc3_fine_value;
            if (properties->osc3_range == OSC3_RANGE_LOW) {
                octave += -(6 - properties->osc3_low_octave);
                semi = properties->osc3_low_semitones_value;
                fine = 0.0;
            }
            else if (properties->osc3_range == OSC3_RANGE_SYNC) {
                x[uni][OSC3] = get_synced_x(OSC3, uni, osc3_sync_time, properties->osc3_sync_fine);
            }
            osc3_note = osc3_midi_num_with_mod + 12*octave + semi + fine + 0.75f*midi_num_offset*2.4f*osc3_unison_detune*osc3_unison_detune*osc3_unison_detune;
            osc_note[uni][OSC3] = osc3_note;
        }
    }
    
    TJBox_Float32 get_synced_x(int osc, int uni, int synced_setting, TJBox_Float32 fine) {
        if (uni > 0) {
            return sync_x_prev[osc];
        }
        TJBox_Float32 freq = properties->tempo/60/4;
        switch (synced_setting) {
            case OSC1_SYNC_TIME_32_4 :
                freq /= 32.0f/4;
                break;
            case OSC1_SYNC_TIME_16_4 :
                freq /= 16.0f/4;
                break;
            case OSC1_SYNC_TIME_12_4 :
                freq /= 12.0f/4;
                break;
            case OSC1_SYNC_TIME_8_4 :
                freq /= 8.0f/4;
                break;
            case OSC1_SYNC_TIME_7_4 :
                freq /= 7.0f/4;
                break;
            case OSC1_SYNC_TIME_3_2 :
                freq /= 3.0f/2;
                break;
            case OSC1_SYNC_TIME_5_4 :
                freq /= 5.0f/4;
                break;
            case OSC1_SYNC_TIME_4_4 :
                freq /= 4.0f/4;
                break;
            case OSC1_SYNC_TIME_3_4 :
                freq /= 3.0f/4;
                break;
            case OSC1_SYNC_TIME_1_2 :
                freq /= 1.0f/2;
                break;
            case OSC1_SYNC_TIME_3_8 :
                freq /= 3.0f/8;
                break;
            case OSC1_SYNC_TIME_1_4 :
                freq /= 1.0f/4;
                break;
            case OSC1_SYNC_TIME_3_16 :
                freq /= 3.0f/16;
                break;
            case OSC1_SYNC_TIME_1_4T :
                freq /= 1.0f/6;
                break;
            case OSC1_SYNC_TIME_1_8 :
                freq /= 1.0f/8;
                break;
            case OSC1_SYNC_TIME_3_32 :
                freq /= 3.0f/32;
                break;
            case OSC1_SYNC_TIME_1_8T :
                freq /= 1.0f/12;
                break;
            case OSC1_SYNC_TIME_1_16 :
                freq /= 1.0f/16;
                break;
            case OSC1_SYNC_TIME_1_16T :
                freq /= 1.0f/24;
                break;
            case OSC1_SYNC_TIME_1_32 :
                freq /= 1.0f/32;
                break;
            case OSC1_SYNC_TIME_1_64 :
                freq /= 1.0f/64;
                break;
            case OSC1_SYNC_TIME_1_128 :
                freq /= 1.0f/128;
                break;
        }
        fine = 2.0f*(fine - 0.5f);
        freq *= fastpow2(fine);
        TJBox_Float32 beat = properties->play_pos/4/240/16;
        TJBox_Float32 divider = properties->tempo/60/freq;
        TJBox_Float32 sync_new = fmodf(beat, divider);
        TJBox_Float32 x_new;
        if (sync_new != sync_prev[osc]) {
            x_new = sync_new/divider;
        }
        else {
            x_new = sync_x_prev[osc] + freq/INTERNAL_SAMPLE_RATE;
        }
        sync_prev[osc] = sync_new;
        sync_x_prev[osc] = x_new;
        return x_new;
    }
    
    void calc_frequency_modulation_lf(void) {
        frequency_modulation_lf = false;
        
        if (selection_lf(properties->osc1_frequency_mod_1_selection) &&
            selection_lf(properties->osc1_frequency_mod_2_selection) &&
            selection_lf(properties->osc2_frequency_mod_1_selection) &&
            selection_lf(properties->osc2_frequency_mod_2_selection) &&
            selection_lf(properties->osc3_frequency_mod_2_selection) &&
            selection_lf(properties->pitch_mod_selection) &&
            !properties->audio_in_osc1_frequency_connected &&
            !properties->audio_in_osc2_frequency_connected &&
            !properties->audio_in_osc3_frequency_connected) {
            frequency_modulation_lf = true;
        }
    }
    
    bool selection_lf(int value) {
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_OFF)         {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_NOTE)        {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_VELOCITY)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_A_TOUCH)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_P_WHEEL)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CONSTANT)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_RANDOM)      {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SINE)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_TRI)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_RAMP)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SAW)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SQR)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SH_1)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SH_2)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SINE)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_TRI)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_RAMP)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SAW)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SQR)    {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SH_1)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SH_2)   {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_EG_1)        {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_EG_2)        {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_1)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_2)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_3)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_4)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_5)     {return true;}
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_6)     {return true;}
        
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 || value == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW) {
            if (properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW ||
                properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) {
                return false;
            }
            else {
                return selection_lf(properties->modbus1_source_selection);
            }
        }
        
        if (value == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 || value == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) {
            if (properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW ||
                properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) {
                return false;
            }
            else {
                return selection_lf(properties->modbus2_source_selection);
            }
        }
     
        return false;
    }
    
    void calc_linear_fm_used(void) {
        linear_fm_used = false;
        
        linear_fm_used |= properties->osc1_linear_fm_mod_selection != OSC1_LINEAR_FM_MOD_SELECTION_OFF;
        linear_fm_used |= properties->osc2_linear_fm_mod_selection != OSC2_LINEAR_FM_MOD_SELECTION_OFF;
        linear_fm_used |= properties->osc3_linear_fm_mod_selection != OSC3_LINEAR_FM_MOD_SELECTION_OFF;
        
        linear_fm_used |= properties->cv_in_osc1_linear_fm_connected;
        linear_fm_used |= properties->cv_in_osc2_linear_fm_connected;
        linear_fm_used |= properties->cv_in_osc3_linear_fm_connected;
        
        linear_fm_used |= properties->audio_in_osc1_linear_fm_connected;
        linear_fm_used |= properties->audio_in_osc2_linear_fm_connected;
        linear_fm_used |= properties->audio_in_osc3_linear_fm_connected;
    }
    
    void calc_wave_used(void) {
        // ********** OSC 1 **********
        wave_used_by_osc[SINE_WAVE][OSC1] = false;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc1_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc1_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc1_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc1_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc2_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc2_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc2_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc2_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc3_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc3_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc3_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->osc3_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->mix1_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->mix2_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->mix3_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->mix4_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->filters_frequency_mod_1_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->filters_frequency_mod_2_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->filters_frequency_mod_3_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->filters_signal_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->amp_control_mod_1_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->amp_control_mod_2_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->amp_pan_mod_selection            == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->amp_signal_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->modbus1_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->modbus1_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->modbus2_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->modbus2_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->pitch_mod_selection              == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC1] |= properties->audio_out_osc1_sine_connected || properties->cv_out_osc1_sine_connected;
        
        wave_used_by_osc[TRI_WAVE][OSC1] = false;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc1_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc1_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc1_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc1_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc2_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc2_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc2_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc2_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc3_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc3_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc3_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->osc3_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->mix1_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->mix2_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->mix3_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->mix4_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->filters_frequency_mod_1_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->filters_frequency_mod_2_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->filters_frequency_mod_3_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->filters_signal_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->amp_control_mod_1_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->amp_control_mod_2_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->amp_pan_mod_selection            == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->amp_signal_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->modbus1_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->modbus1_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->modbus2_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->modbus2_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->pitch_mod_selection              == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC1] |= properties->audio_out_osc1_triangular_connected || properties->cv_out_osc1_triangular_connected;
        
        wave_used_by_osc[SAW_WAVE][OSC1] = false;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc1_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc1_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc1_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc1_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc2_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc2_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc2_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc2_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc3_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc3_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc3_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->osc3_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->mix1_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->mix2_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->mix3_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->mix4_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->filters_frequency_mod_1_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->filters_frequency_mod_2_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->filters_frequency_mod_3_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->filters_signal_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->amp_control_mod_1_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->amp_control_mod_2_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->amp_pan_mod_selection            == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->amp_signal_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->modbus1_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->modbus1_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->modbus2_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->modbus2_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->pitch_mod_selection              == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC1] |= properties->audio_out_osc1_sawtooth_connected || properties->cv_out_osc1_sawtooth_connected;
        
        wave_used_by_osc[RECT_WAVE][OSC1] = false;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc1_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc1_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc1_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc1_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc2_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc2_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc2_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc2_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc3_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc3_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc3_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->osc3_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->mix1_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->mix2_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->mix3_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->mix4_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->filters_frequency_mod_1_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->filters_frequency_mod_2_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->filters_frequency_mod_3_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->filters_signal_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->amp_control_mod_1_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->amp_control_mod_2_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->amp_pan_mod_selection            == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->amp_signal_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->modbus1_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->modbus1_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->modbus2_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->modbus2_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->pitch_mod_selection              == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC1] |= properties->audio_out_osc1_rectangular_connected || properties->cv_out_osc1_rectangular_connected;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] = false;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc1_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc1_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc1_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc1_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc2_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc2_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc2_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc2_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc3_frequency_mod_1_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc3_frequency_mod_2_selection   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc3_linear_fm_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->osc3_shape_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->mix1_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->mix2_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->mix3_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->mix4_selection                   == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->filters_frequency_mod_1_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->filters_frequency_mod_2_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->filters_frequency_mod_3_selection== OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->filters_signal_mod_selection     == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->amp_control_mod_1_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->amp_control_mod_2_selection      == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->amp_pan_mod_selection            == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->amp_signal_mod_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->modbus1_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->modbus1_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->modbus2_source_selection         == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->modbus2_scale_selection          == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->pitch_mod_selection              == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC1] |= properties->audio_out_osc1_variable_connected || properties->cv_out_osc1_variable_connected;
        
        // ********** OSC 2 **********
        wave_used_by_osc[SINE_WAVE][OSC2] = false;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc1_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc1_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc1_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc1_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc2_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc2_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc2_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc2_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc3_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc3_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc3_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->osc3_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->mix1_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->mix2_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->mix3_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->mix4_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->filters_frequency_mod_1_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->filters_frequency_mod_2_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->filters_frequency_mod_3_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->filters_signal_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->amp_control_mod_1_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->amp_control_mod_2_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->amp_pan_mod_selection            == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->amp_signal_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->modbus1_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->modbus1_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->modbus2_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->modbus2_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->pitch_mod_selection              == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC2] |= properties->audio_out_osc2_sine_connected || properties->cv_out_osc2_sine_connected;
        
        wave_used_by_osc[TRI_WAVE][OSC2] = false;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc1_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc1_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc1_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc1_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc2_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc2_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc2_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc2_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc3_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc3_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc3_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->osc3_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->mix1_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->mix2_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->mix3_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->mix4_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->filters_frequency_mod_1_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->filters_frequency_mod_2_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->filters_frequency_mod_3_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->filters_signal_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->amp_control_mod_1_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->amp_control_mod_2_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->amp_pan_mod_selection            == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->amp_signal_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->modbus1_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->modbus1_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->modbus2_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->modbus2_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->pitch_mod_selection              == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC2] |= properties->audio_out_osc2_triangular_connected || properties->cv_out_osc2_triangular_connected;
        
        wave_used_by_osc[SAW_WAVE][OSC2] = false;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc1_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc1_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc1_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc1_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc2_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc2_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc2_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc2_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc3_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc3_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc3_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->osc3_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->mix1_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->mix2_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->mix3_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->mix4_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->filters_frequency_mod_1_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->filters_frequency_mod_2_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->filters_frequency_mod_3_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->filters_signal_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->amp_control_mod_1_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->amp_control_mod_2_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->amp_pan_mod_selection            == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->amp_signal_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->modbus1_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->modbus1_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->modbus2_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->modbus2_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->pitch_mod_selection              == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC2] |= properties->audio_out_osc2_sawtooth_connected || properties->cv_out_osc2_sawtooth_connected;
        
        wave_used_by_osc[RECT_WAVE][OSC2] = false;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc1_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc1_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc1_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc1_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc2_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc2_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc2_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc2_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc3_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc3_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc3_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->osc3_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->mix1_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->mix2_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->mix3_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->mix4_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->filters_frequency_mod_1_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->filters_frequency_mod_2_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->filters_frequency_mod_3_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->filters_signal_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->amp_control_mod_1_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->amp_control_mod_2_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->amp_pan_mod_selection            == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->amp_signal_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->modbus1_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->modbus1_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->modbus2_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->modbus2_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->pitch_mod_selection              == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC2] |= properties->audio_out_osc2_rectangular_connected || properties->cv_out_osc2_rectangular_connected;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] = false;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc1_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc1_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc1_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc1_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc2_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc2_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc2_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc2_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc3_frequency_mod_1_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc3_frequency_mod_2_selection   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc3_linear_fm_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->osc3_shape_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->mix1_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->mix2_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->mix3_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->mix4_selection                   == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->filters_frequency_mod_1_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->filters_frequency_mod_2_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->filters_frequency_mod_3_selection== OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->filters_signal_mod_selection     == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->amp_control_mod_1_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->amp_control_mod_2_selection      == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->amp_pan_mod_selection            == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->amp_signal_mod_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->modbus1_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->modbus1_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->modbus2_source_selection         == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->modbus2_scale_selection          == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->pitch_mod_selection              == OSC2_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC2] |= properties->audio_out_osc2_variable_connected || properties->cv_out_osc2_variable_connected;
        
        // ********** OSC 3 **********
        wave_used_by_osc[SINE_WAVE][OSC3] = false;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc1_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc1_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc1_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc1_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc2_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc2_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc2_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc2_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc3_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc3_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc3_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->osc3_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->mix1_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->mix2_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->mix3_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->mix4_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->filters_frequency_mod_1_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->filters_frequency_mod_2_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->filters_frequency_mod_3_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->filters_signal_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->amp_control_mod_1_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->amp_control_mod_2_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->amp_pan_mod_selection            == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->amp_signal_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->modbus1_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->modbus1_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->modbus2_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->modbus2_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->pitch_mod_selection              == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SINE;
        
        wave_used_by_osc[SINE_WAVE][OSC3] |= properties->audio_out_osc3_sine_connected || properties->cv_out_osc3_sine_connected;
        
        wave_used_by_osc[TRI_WAVE][OSC3] = false;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc1_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc1_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc1_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc1_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc2_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc2_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc2_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc2_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc3_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc3_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc3_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->osc3_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->mix1_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->mix2_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->mix3_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->mix4_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->filters_frequency_mod_1_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->filters_frequency_mod_2_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->filters_frequency_mod_3_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->filters_signal_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->amp_control_mod_1_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->amp_control_mod_2_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->amp_pan_mod_selection            == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->amp_signal_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->modbus1_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->modbus1_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->modbus2_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->modbus2_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->pitch_mod_selection              == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_TRI;
        
        wave_used_by_osc[TRI_WAVE][OSC3] |= properties->audio_out_osc3_triangular_connected || properties->cv_out_osc3_triangular_connected;
        
        wave_used_by_osc[SAW_WAVE][OSC3] = false;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc1_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc1_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc1_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc1_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc2_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc2_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc2_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc2_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc3_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc3_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc3_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->osc3_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->mix1_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->mix2_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->mix3_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->mix4_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->filters_frequency_mod_1_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->filters_frequency_mod_2_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->filters_frequency_mod_3_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->filters_signal_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->amp_control_mod_1_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->amp_control_mod_2_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->amp_pan_mod_selection            == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->amp_signal_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->modbus1_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->modbus1_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->modbus2_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->modbus2_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->pitch_mod_selection              == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_SAW;
        
        wave_used_by_osc[SAW_WAVE][OSC3] |= properties->audio_out_osc3_sawtooth_connected || properties->cv_out_osc3_sawtooth_connected;
        
        wave_used_by_osc[RECT_WAVE][OSC3] = false;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc1_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc1_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc1_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc1_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc2_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc2_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc2_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc2_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc3_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc3_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc3_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->osc3_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->mix1_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->mix2_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->mix3_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->mix4_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->filters_frequency_mod_1_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->filters_frequency_mod_2_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->filters_frequency_mod_3_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->filters_signal_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->amp_control_mod_1_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->amp_control_mod_2_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->amp_pan_mod_selection            == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->amp_signal_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->modbus1_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->modbus1_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->modbus2_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->modbus2_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->pitch_mod_selection              == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_RECT;
        
        wave_used_by_osc[RECT_WAVE][OSC3] |= properties->audio_out_osc3_rectangular_connected || properties->cv_out_osc3_rectangular_connected;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] = false;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc1_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc1_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc1_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc1_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc2_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc2_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc2_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc2_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc3_frequency_mod_1_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc3_frequency_mod_2_selection   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc3_linear_fm_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->osc3_shape_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->mix1_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->mix2_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->mix3_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->mix4_selection                   == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->filters_frequency_mod_1_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->filters_frequency_mod_2_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->filters_frequency_mod_3_selection== OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->filters_signal_mod_selection     == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->amp_control_mod_1_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->amp_control_mod_2_selection      == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->amp_pan_mod_selection            == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->amp_signal_mod_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->modbus1_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->modbus1_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->modbus2_source_selection         == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->modbus2_scale_selection          == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->pitch_mod_selection              == OSC3_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1;
        
        wave_used_by_osc[VK_1_WAVE][OSC3] |= properties->audio_out_osc3_variable_connected || properties->cv_out_osc3_variable_connected;
        
        wave_used_at_all[SINE_WAVE] = wave_used_by_osc[SINE_WAVE][OSC1] || wave_used_by_osc[SINE_WAVE][OSC2] || wave_used_by_osc[SINE_WAVE][OSC3];
        wave_used_at_all[TRI_WAVE]  = wave_used_by_osc[TRI_WAVE][OSC1]  || wave_used_by_osc[TRI_WAVE][OSC2]  || wave_used_by_osc[TRI_WAVE][OSC3];
        wave_used_at_all[SAW_WAVE]  = wave_used_by_osc[SAW_WAVE][OSC1]  || wave_used_by_osc[SAW_WAVE][OSC2]  || wave_used_by_osc[SAW_WAVE][OSC3];
        wave_used_at_all[RECT_WAVE] = wave_used_by_osc[RECT_WAVE][OSC1] || wave_used_by_osc[RECT_WAVE][OSC2] || wave_used_by_osc[RECT_WAVE][OSC3];
        wave_used_at_all[VK_1_WAVE] = wave_used_by_osc[VK_1_WAVE][OSC1] || wave_used_by_osc[VK_1_WAVE][OSC2] || wave_used_by_osc[VK_1_WAVE][OSC3];
    }
};
