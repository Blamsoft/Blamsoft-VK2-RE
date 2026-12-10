#define VOICE_UPDATE_DIVIDER 64
#define FILTER_UPDATE_DIVIDER 4
#define AMP_LEVEL_UPDATE_DIVIDER 2
#define ENVELOPE_UPDATE_DIVIDER 2

const float4x32 cp3_pos_const_1 = {1.0f/0.84f, 1.0f/0.84f, 1.0f/0.84f, 1.0f/0.84f};

const float4x32 cp3_neg_const_1 = {0.02f, 0.02f, 0.02f, 0.02f};
const float4x32 cp3_neg_const_2 = {2.0f/(0.98f+0.833f), 2.0f/(0.98f+0.833f), 2.0f/(0.98f+0.833f), 2.0f/(0.98f+0.833f)};
const float4x32 cp3_neg_const_3 = {-1.0f+2.0f/(0.98f+0.833f), -1.0f+2.0f/(0.98f+0.833f), -1.0f+2.0f/(0.98f+0.833f), -1.0f+2.0f/(0.98f+0.833f)};

class voice_t {
private:
    bool filter_frequency_modulation_lf;
    bool filter_resonance_modulation_lf;
    bool amp_level_modulation_lf;
    int filter1_mode;
    int filter2_mode;
    my_rand_t *my_rand;
    float4x32 midi_nums;
    random_walk_t *jitter_walk[NUM_OSCILLATORS*UNISON_DENSITY_MAX];
    smooth_random_walk_t *drift_walk[NUM_OSCILLATORS*UNISON_DENSITY_MAX];
    bool held_prev;
    int midi_num_prev;
    TJBox_Float32 midi_num_glide;
    class routing_t *routing;
    TJBox_Float32 iir_new;
    TJBox_Float32 iir_old;
    float4x32 iir_old_vec;
    float4x32 iir_new_vec;
    class vcf_t *vcf1;
    class vcf_t *vcf2;
    TJBox_Float32 filters_frequency_value_prev;
    TJBox_Float32 filter1_frequency_value_total;
    TJBox_Float32 filter2_frequency_value_total;
    TJBox_Float32 filter1_frequency_value_total_filtered;
    TJBox_Float32 filter2_frequency_value_total_filtered;
    TJBox_Float32 filters_resonance_with_mod;
    TJBox_Float32 filters_resonance_with_mod_filtered;
    TJBox_Float32 cutoff_note_1;
    TJBox_Float32 cutoff_note_2;
    TJBox_Float32 cutoff_note_1_total_prev;
    TJBox_Float32 cutoff_note_2_total_prev;
    TJBox_Float32 amp_pan_filtered;
    envelope_t *envelopes[2];
    TJBox_Float32 glide_incr;
    TJBox_Float32 glide_diff;
    TJBox_Float32 glide_amount_value_prev;
    class oscillators_t *oscillators;
    // Oversampling
    circular_buffer_t *mixer_in_samples;
    circular_buffer_t *mixer_up_samples;
    circular_buffer_t *mixer_drive_samples;
    circular_buffer_t *mixer_out_samples;
    oversample_t *mixer_oversampler;
    circular_buffer_t *amp_in_samples;
    circular_buffer_t *amp_up_samples;
    circular_buffer_t *amp_drive_samples;
    circular_buffer_t *amp_out_samples;
    oversample_t *amp_oversampler;
    TJBox_Float32 amp_level;
    bool env1_gate_prev;
    bool env2_gate_prev;
	// functions
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// data
    int my_num;
    bool held;
 	bool is_on;
    bool is_fresh;
	int midi_num;
    bool cv_env;
	// Public Interface
	voice_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int my_num_init);
	void reset_waveform(void);
    
    void update_envelopes(void) {
        for (int i = 0; i < 2; i++) {
            envelopes[i]->update(held);
        }
    }
    
    void reset_envelopes(void) {
        for (int i = 0; i < 2; i++) {
            envelopes[i]->reset();
        }
    }
    
    void reset_midi_num(void) {
        midi_num_glide = -1;
    }
    
    void reset_oscillators(void) {
        oscillators->my_rand->reset();
        oscillators->my_rand->seed(my_num);
    }
    
    void reset_drift(void) {
        for (int i = 0; i < NUM_OSCILLATORS; i++) {
            for (int j = 0; j < UNISON_DENSITY_MAX; j++) {
                drift_walk[UNISON_DENSITY_MAX*i + j]->reset(i*my_num + j);
            }
        }
    }
    
    void reset_random(void) {
        my_rand->reset();
        my_rand->seed(my_num);
        for (int i = 0; i < 2; i++) {
            envelopes[i]->reset_random();
        }
    }
    
    inline float4x32 saturate(float4x32 input, TJBox_Float32 drive_value) {
        TJBox_Float32 gain = 0.01f + 0.04f*drive_value;
        float4x32 gain_vec = {gain, gain, 0.0, 0.0};
        TJBox_Float32 undo = 1.0f/tanh_lookup(gain);
        float4x32 undo_vec = {undo, undo, 0.0, 0.0};
        float4x32 output = zeros;
        input *= gain_vec;
        //output[0] = tanh_lookup(input[0]);
        //output[1] = tanh_lookup(input[1]);
        output = tanh_lookup_dual(input);
        output *= undo_vec;
        return output;
    }
    
    inline float4x32 soft_clip(float4x32 input, TJBox_Float32 drive_value) {
        TJBox_Float32 gain = 0.01f + 0.04f*drive_value;
        float4x32 gain_vec = {gain, gain, 0.0, 0.0};
        TJBox_Float32 undo;
        if (gain > 1.0f) {
            undo = 3.0f/2.0f;
        }
        else {
            undo = 1.0f/(gain - gain*gain*gain/3.0f);
        }
        float4x32 undo_vec = {undo, undo, 0.0, 0.0};
        float4x32 output = zeros;
        input *= gain_vec;
        for (int i = 0; i < 2; i++) {
            if (input[i] > 1.0f) {
                output[i] = 2.0f/3.0f;
            }
            else if (input[i] < -1.0f) {
                output[i] = -2.0f/3.0f;
            }
            else {
                output[i] = (input[i] - input[i]*input[i]*input[i]/3.0f);
            }
        }
        output *= undo_vec;
        return output;
    }
    
    inline float4x32 hard_clip(float4x32 input, TJBox_Float32 drive_value) {
        TJBox_Float32 gain = 0.01f + 0.04f*drive_value;
        float4x32 gain_vec = {gain, gain, 0.0, 0.0};
        TJBox_Float32 undo;
        if (gain > 1.0f) {
            undo = 1.0f;
        }
        else {
            undo = 1.0f/gain;
        }
        float4x32 undo_vec = {undo, undo, 0.0, 0.0};
        float4x32 output = zeros;
        input *= gain_vec;
        for (int i = 0; i < 2; i++) {
            if (input[i] > 1.0f) {
                output[i] = 1.0f;
            }
            else if (input[i] < -1.0f) {
                output[i] = -1.0f;
            }
            else {
                output[i] = input[i];
            }
        }
        output *= undo_vec;
        return output;
    }
    
    inline float4x32 cp3_pos(float4x32 input, TJBox_Float32 drive_value) {
        TJBox_Float32 gain = 0.01f + 0.04f*drive_value;
        float4x32 gain_vec = {gain, gain, 0.0, 0.0};
        TJBox_Float32 undo;
        if (gain > 1.0f) {
            undo = 1.0f;
        }
        else {
            undo = 1.0f/gain;
        }
        float4x32 undo_vec = {undo, undo, 0.0, 0.0};
        float4x32 output = zeros;
        input *= gain_vec;
        for (int i = 0; i < 2; i++) {
            if (input[i] > 1.0f) {
                output[i] = 1.0f - drive_value*0.003f*0.25f;
            }
            else if (input[i] < -1.0f) {
                output[i] = -0.84f - drive_value*0.003f*0.25f;
            }
            else {
                input[i] = 0.5f*(1.0f + input[i]);
                TJBox_Float32 nonlin = input[i] - 0.5f;
                output[i] = -0.84f + 1.68f*input[i] - drive_value*0.003f*nonlin*nonlin; // -0.84f + 1.68f*input[i] + drive_value*0.003f*(0.25f - nonlin*nonlin) - drive_value*0.003f*0.25f
            }
        }
        output *= cp3_pos_const_1;
        output *= undo_vec;
        return output;
    }
    
    inline float4x32 cp3_neg(float4x32 input, TJBox_Float32 drive_value) {
        TJBox_Float32 gain = 0.01f + 0.04f*drive_value;
        float4x32 gain_vec = {gain, gain, 0.0, 0.0};
        TJBox_Float32 undo;
        if (gain > 1.0f) {
            undo = 1.0f;
        }
        else {
            undo = 1.0f/gain;
        }
        float4x32 undo_vec = {undo, undo, 0.0, 0.0};
        float4x32 output = zeros;
        input *= gain_vec;
        for (int i = 0; i < 2; i++) {
            if (input[i] > 1.0f) {
                output[i] = 0.833f;
            }
            else if (input[i] < -1.0f) {
                output[i] = -1.0f;
            }
            else {
                input[i] = 0.5f*(1.0f + input[i]);
                output[i] = -0.98f + 1.813f*input[i];
            }
        }
        output -= cp3_neg_const_1;
        output *= cp3_neg_const_2;
        output += cp3_neg_const_3;
        output *= undo_vec;
        return output;
    }
    
    inline float4x32 tick(int my_counter) {
        if (!held && !is_on) {
            return zeros;
        }
        if (envelopes[ID_ENV1]->phase == 4 && envelopes[ID_ENV2]->phase == 4 && !held && !(my_num == 0 && properties->polyphony == POLYPHONY_MODULAR)) {
            routing->set_mixer(my_num, zeros);
            routing->set_filters(my_num, zeros);
            routing->set_amp(my_num, zeros);
            is_on = false;
            held_prev = false;
            return zeros;
        }
        if (!is_on || my_counter % VOICE_UPDATE_DIVIDER == 0) {
            // slow rate
            calc_filter_frequency_modulation_lf();
            calc_filter_resonance_modulation_lf();
            calc_amp_level_modulation_lf();
            
            if ((held && !held_prev) || midi_num != midi_num_prev) {
                routing->random[my_num] = my_rand->tick();
            }
            
            // glide
            if (properties->glide_amount_value != glide_amount_value_prev) {
                glide_incr = VOICE_UPDATE_DIVIDER*0.05f*expf(-0.5f*0.1f*properties->glide_amount_value);
                glide_amount_value_prev = properties->glide_amount_value;
            }
            if (midi_num_glide == -1 || properties->glide_amount_value == 0.0) {
                midi_num_glide = (TJBox_Float32)midi_num;
            }
            if (midi_num != midi_num_prev) {
                glide_diff = my_fabs(midi_num - midi_num_glide);
            }
            TJBox_Float32 my_glide_incr = glide_incr;
            TJBox_Float32 my_glide_diff = my_fabs(midi_num - midi_num_glide);
            if (my_glide_diff < my_glide_incr) {
                my_glide_incr = my_glide_diff;
            }
            if (midi_num_glide < midi_num) {
                midi_num_glide += my_glide_incr;
            }
            else {
                midi_num_glide -= my_glide_incr;
            }
            held_prev = held;
            midi_num_prev = midi_num;

            iir_new = 0.01f;
            iir_old = 1.0f - iir_new;
            float4x32 iir_new_vec_tmp = {iir_new, iir_new, iir_new, iir_new};
            iir_new_vec = iir_new_vec_tmp;
            iir_old_vec = ones - iir_new_vec;
            
            midi_nums[0] = midi_num_glide;
            midi_nums[1] = midi_num_glide;
            midi_nums[2] = midi_num_glide;
            
            // Filter Mode
            filter1_mode = FILTERS_LP_POLES_4;
            filter2_mode = FILTERS_LP_POLES_4;
            
            if (properties->filters_mode == FILTERS_MODE_HP_LP || properties->filters_mode == FILTERS_MODE_NOTCH) {
                if (properties->filters_hp_poles == FILTERS_HP_POLES_1) {
                    filter1_mode = FILTER_TYPE_LADDER_HIGHPASS_6;
                }
                else if (properties->filters_hp_poles == FILTERS_HP_POLES_2) {
                    filter1_mode = FILTER_TYPE_LADDER_HIGHPASS_12;
                }
                else if (properties->filters_hp_poles == FILTERS_HP_POLES_3) {
                    filter1_mode = FILTER_TYPE_LADDER_HIGHPASS_18;
                }
                else if (properties->filters_hp_poles == FILTERS_HP_POLES_4) {
                    filter1_mode = FILTER_TYPE_LADDER_HIGHPASS_24;
                }
                /*
                 else if (properties->filters_hp_poles == FILTERS_HP_POLES_SVF) {
                 filter1_mode = FILTER_TYPE_SVF_HIGHPASS_12;
                 }
                 else if (properties->filters_hp_poles == FILTERS_HP_POLES_S_K) {
                 filter1_mode = FILTER_TYPE_SK_HIGHPASS_6;
                 }
                 */
                if (properties->filters_lp_poles == FILTERS_LP_POLES_1) {
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_6;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_2) {
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_12;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_3) {
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_18;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_4) {
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_24;
                }
                /*
                 else if (properties->filters_lp_poles == FILTERS_LP_POLES_SVF) {
                 filter2_mode = FILTER_TYPE_SVF_LOWPASS_12;
                 }
                 else if (properties->filters_lp_poles == FILTERS_LP_POLES_S_K) {
                 filter2_mode = FILTER_TYPE_SK_LOWPASS_12;
                 }
                 */
            }
            else if (properties->filters_mode == FILTERS_MODE_DUAL_LP) {
                if (properties->filters_lp_poles == FILTERS_LP_POLES_1) {
                    filter1_mode = FILTER_TYPE_LADDER_LOWPASS_6;
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_6;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_2) {
                    filter1_mode = FILTER_TYPE_LADDER_LOWPASS_12;
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_12;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_3) {
                    filter1_mode = FILTER_TYPE_LADDER_LOWPASS_18;
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_18;
                }
                else if (properties->filters_lp_poles == FILTERS_LP_POLES_4) {
                    filter1_mode = FILTER_TYPE_LADDER_LOWPASS_24;
                    filter2_mode = FILTER_TYPE_LADDER_LOWPASS_24;
                }
                /*
                 else if (properties->filters_lp_poles == FILTERS_LP_POLES_SVF) {
                 filter1_mode = FILTER_TYPE_SVF_LOWPASS_12;
                 filter2_mode = FILTER_TYPE_SVF_LOWPASS_12;
                 }
                 else if (properties->filters_lp_poles == FILTERS_LP_POLES_S_K) {
                 filter1_mode = FILTER_TYPE_SK_LOWPASS_12;
                 filter2_mode = FILTER_TYPE_SK_LOWPASS_12;
                 }
                 */
            }
        }
        if (!is_on || my_counter % FILTER_UPDATE_DIVIDER == 0) {
            if (filter_frequency_modulation_lf) {
                filter_process_freqeuency();
            }
            if (filter_resonance_modulation_lf) {
                filter_process_resonance();
            }
        }
        if (!is_on || my_counter % AMP_LEVEL_UPDATE_DIVIDER == 0) {
            if (amp_level_modulation_lf) {
                amp_process_level();
            }
        }
        if (!is_on || my_counter % ENVELOPE_UPDATE_DIVIDER == 0) {
            // envelope slow rate
            TJBox_Float32 env1_tick = 0.0;
            bool env1_gate = false;
            if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_1) {
                env1_gate = properties->cv_in_general_1_value > 0.0f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_2) {
                env1_gate = properties->cv_in_general_2_value > 0.5f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_3) {
                env1_gate = properties->cv_in_general_3_value > 0.5f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_4) {
                env1_gate = properties->cv_in_general_4_value > 0.5f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_5) {
                env1_gate = properties->cv_in_general_5_value > 0.5f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env1_mode_selection == ENV1_MODE_SELECTION_CV_IN_6) {
                env1_gate = properties->cv_in_general_6_value > 0.5f;
                if (env1_gate == true && env1_gate_prev == false) {
                    update_envelopes();
                }
                env1_tick = envelopes[ID_ENV1]->tick(env1_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else {
                env1_tick = envelopes[ID_ENV1]->tick(held, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            env1_gate_prev = env1_gate;
            routing->set_env1(my_num, env1_tick);
            
            TJBox_Float32 env2_tick = 0.0;
            bool env2_gate = false;
            if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_1) {
                env2_gate = properties->cv_in_general_1_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_2) {
                env2_gate = properties->cv_in_general_2_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_3) {
                env2_gate = properties->cv_in_general_3_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_4) {
                env2_gate = properties->cv_in_general_4_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_5) {
                env2_gate = properties->cv_in_general_5_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else if (properties->env2_mode_selection == ENV2_MODE_SELECTION_CV_IN_6) {
                env2_gate = properties->cv_in_general_6_value > 0.5f;
                if (env2_gate == true && env2_gate_prev == false) {
                    update_envelopes();
                }
                env2_tick = envelopes[ID_ENV2]->tick(env2_gate, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            else {
                env2_tick = envelopes[ID_ENV2]->tick(held, ENVELOPE_UPDATE_DIVIDER, 1);
            }
            env2_gate_prev = env2_gate;
            routing->set_env2(my_num, env2_tick);
        }
        // fast rate
        
        // **** Oscillators ****
        if (!is_on) {
            oscillators->force_update = true;
        }
        
        routing->set_midi_num(my_num, midi_nums);
        oscillators->tick(jitter_walk, drift_walk, my_counter);
        
        // **** Mixer ****
        float4x32 my_mix = zeros;
        
        // Row 1
        float4x32 mix_1 = routing->get_matrix_output_stereo(properties->mix1_selection, 100, my_num);
        my_mix[0] += properties->mix1_amount_filtered*mix_1[0];
        my_mix[1] += properties->mix1_amount_filtered*mix_1[1];
        
        // Row 2
        float4x32 mix_2 = routing->get_matrix_output_stereo(properties->mix2_selection, 100, my_num);
        my_mix[0] += properties->mix2_amount_filtered*mix_2[0];
        my_mix[1] += properties->mix2_amount_filtered*mix_2[1];
        
        // Row 3
        float4x32 mix_3 = routing->get_matrix_output_stereo(properties->mix3_selection, 100, my_num);
        my_mix[0] += properties->mix3_amount_filtered*mix_3[0];
        my_mix[1] += properties->mix3_amount_filtered*mix_3[1];
        
        // Row 4
        float4x32 mix_4 = routing->get_matrix_output_stereo(properties->mix4_selection, 100, my_num);
        my_mix[0] += properties->mix4_amount_filtered*mix_4[0];
        my_mix[1] += properties->mix4_amount_filtered*mix_4[1];
        
        // Drive
        int mixer_oversample_factor;
        if (properties->drive_cpu == DRIVE_CPU_HIGH) {
            mixer_oversample_factor = 4;
        }
        else if (properties->drive_cpu == DRIVE_CPU_MEDIUM) {
            mixer_oversample_factor = 2;
        }
        else {
            mixer_oversample_factor = 1;
        }
        if (mixer_oversample_factor == 1) {
            float4x32 input_up = my_mix;
            float4x32 output_up = zeros;
            
            if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_SATURATION) {
                output_up = saturate(input_up, properties->mixer_drive_value);
            }
            else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_SOFT_CLIP) {
                output_up = soft_clip(input_up, properties->mixer_drive_value);
            }
            else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_CP_3_POSITIVE) {
                output_up = cp3_pos(input_up, properties->mixer_drive_value);
            }
            else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_CP_3_NEGATIVE) {
                output_up = cp3_neg(input_up, properties->mixer_drive_value);
            }
            
            my_mix = output_up;
        }
        else {
            mixer_in_samples->pushSample(my_mix);
            mixer_oversampler->upsample(mixer_in_samples, mixer_up_samples, mixer_oversample_factor);
            while (mixer_up_samples->offset() > 0) {
                float4x32 input_up = mixer_up_samples->popSample();
                float4x32 output_up = zeros;
                
                if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_SATURATION) {
                    output_up = saturate(input_up, properties->mixer_drive_value);
                }
                else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_SOFT_CLIP) {
                    output_up = soft_clip(input_up, properties->mixer_drive_value);
                }
                else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_CP_3_POSITIVE) {
                    output_up = cp3_pos(input_up, properties->mixer_drive_value);
                }
                else if (properties->mixer_drive_mode == MIXER_DRIVE_MODE_CP_3_NEGATIVE) {
                    output_up = cp3_neg(input_up, properties->mixer_drive_value);
                }
                
                mixer_drive_samples->pushSample(output_up);
            }
            mixer_oversampler->downsample(mixer_drive_samples, mixer_out_samples, mixer_oversample_factor);
            my_mix = mixer_out_samples->popSample();
        }
        
        routing->set_mixer(my_num, my_mix);
        
        // **** Filters ****
        if (!filter_frequency_modulation_lf) {
            filter_process_freqeuency();
        }
        if (!filter_resonance_modulation_lf) {
            filter_process_resonance();
        }
        
        if (!is_on) {
            // turning on
            filter1_frequency_value_total_filtered = filter1_frequency_value_total;
            filter2_frequency_value_total_filtered = filter2_frequency_value_total;
            filters_resonance_with_mod_filtered = filters_resonance_with_mod;
        }

        filter1_frequency_value_total_filtered = iir_old*filter1_frequency_value_total_filtered + iir_new*filter1_frequency_value_total;
        filter2_frequency_value_total_filtered = iir_old*filter2_frequency_value_total_filtered + iir_new*filter2_frequency_value_total;
        filters_resonance_with_mod_filtered = iir_old*filters_resonance_with_mod_filtered + iir_new*filters_resonance_with_mod;
        
        float4x32 filter_inputs = routing->get_filter_inputs();
        
        if (properties->filters_mode == FILTERS_MODE_HP_LP) {
            float4x32 self_res = small;
            float4x32 filters_signal = self_res + routing->get_matrix_output_stereo(properties->filters_signal_mod_selection, 100.0f, my_num);
          
            float4x32 f1_in = filters_signal + filter_inputs;
            
            float4x32 f1_out = vcf1->tick_simd(INTERNAL_SAMPLE_RATE, filter1_frequency_value_total_filtered, filter1_frequency_value_total_filtered, filters_resonance_with_mod_filtered, properties->filters_compensation, filter1_mode, FILTER_TYPE_LADDER_BYPASS, properties->filters_algorithm, properties->filters_drive_filtered, f1_in);

            float4x32 f2_in = f1_out;
           
            float4x32 f2_out = vcf2->tick_simd(INTERNAL_SAMPLE_RATE, filter2_frequency_value_total_filtered, filter2_frequency_value_total_filtered, filters_resonance_with_mod_filtered, properties->filters_compensation, filter2_mode, FILTER_TYPE_LADDER_BYPASS, properties->filters_algorithm, properties->filters_drive_filtered, f2_in);

            routing->set_filters(my_num, f2_out);
        }
        else {
            float4x32 self_res = small;
            float4x32 filters_signal = self_res + routing->get_matrix_output_stereo(properties->filters_signal_mod_selection, 100.0f, my_num);
            
            float4x32 f_in = filters_signal + filter_inputs;
            f_in[2] = f_in[0];
            f_in[3] = f_in[1];
          
            float4x32 f1_out = zeros;
            float4x32 f2_out = zeros;
            
            /*
            if ((filter1_mode == FILTER_TYPE_SVF_HIGHPASS_12 && filter2_mode != FILTER_TYPE_SVF_LOWPASS_12) || filter1_mode == FILTER_TYPE_SK_HIGHPASS_6) {
                f1_out = vcf1->tick_simd(INTERNAL_SAMPLE_RATE, filter1_frequency_value_total_filtered, filter1_frequency_value_total_filtered, filters_resonance_with_mod_filtered, properties->filters_compensation, filter1_mode, FILTER_TYPE_LADDER_BYPASS, properties->filters_algorithm, properties->filters_drive_filtered, f_in);
                f2_out = vcf2->tick_simd(INTERNAL_SAMPLE_RATE, filter2_frequency_value_total_filtered, filter2_frequency_value_total_filtered, filters_resonance_with_mod_filtered, properties->filters_compensation, filter2_mode, FILTER_TYPE_LADDER_BYPASS, properties->filters_algorithm, properties->filters_drive_filtered, f_in);
            }
            */
            float4x32 f_out = vcf1->tick_simd(INTERNAL_SAMPLE_RATE, filter1_frequency_value_total_filtered, filter2_frequency_value_total_filtered, filters_resonance_with_mod_filtered, properties->filters_compensation, filter1_mode, filter2_mode, properties->filters_algorithm, properties->filters_drive_filtered, f_in);
            f1_out[0] = f_out[0];
            f1_out[1] = f_out[1];
            f2_out[0] = f_out[2];
            f2_out[1] = f_out[3];
            
            if (properties->filters_mode == FILTERS_MODE_NOTCH) {
                float4x32 fader = {properties->filters_crossfade, properties->filters_crossfade, properties->filters_crossfade, properties->filters_crossfade};
                routing->set_filters(my_num, (ones - fader)*f2_out + fader*f1_out);
            }
            //else if (properties->unison_density_value > 1) {
            //    routing->set_filters(my_num, f1_out + f2_out);
            //}
            else {
                float4x32 f_out_panned = {f1_out[0], f2_out[1], 0.0, 0.0};
                routing->set_filters(my_num, f_out_panned);
            }
        }
        
        // **** Amp ****
        if (!amp_level_modulation_lf) {
            amp_process_level();
        }
        
        float4x32 amp_inputs = routing->get_amp_inputs();
        float4x32 amp_signal = routing->get_matrix_output_stereo(properties->amp_signal_mod_selection, 100.0f, my_num) + amp_inputs;
        
        // Drive
        int amp_oversample_factor;
        if (properties->drive_cpu == DRIVE_CPU_HIGH) {
            amp_oversample_factor = 4;
        }
        else if (properties->drive_cpu == DRIVE_CPU_MEDIUM) {
            amp_oversample_factor = 2;
        }
        else {
            amp_oversample_factor = 1;
        }
        if (amp_oversample_factor == 1) {
            float4x32 input_up = amp_signal;
            float4x32 output_up = zeros;
            
            if (properties->amp_drive_mode == AMP_DRIVE_MODE_SATURATION) {
                output_up = saturate(input_up, properties->amp_drive_value);
            }
            else if (properties->amp_drive_mode == AMP_DRIVE_MODE_SOFT_CLIP) {
                output_up = soft_clip(input_up, properties->amp_drive_value);
            }
            else if (properties->amp_drive_mode == MIXER_DRIVE_MODE_CP_3_POSITIVE) {
                output_up = cp3_pos(input_up, properties->amp_drive_value);
            }
            else if (properties->amp_drive_mode == MIXER_DRIVE_MODE_CP_3_NEGATIVE) {
                output_up = cp3_neg(input_up, properties->amp_drive_value);
            }
            
            amp_signal = output_up;
        }
        else {
            amp_in_samples->pushSample(amp_signal);
            amp_oversampler->upsample(amp_in_samples, amp_up_samples, amp_oversample_factor);
            while (amp_up_samples->offset() > 0) {
                float4x32 input_up = amp_up_samples->popSample();
                float4x32 output_up = zeros;
                
                if (properties->amp_drive_mode == AMP_DRIVE_MODE_SATURATION) {
                    output_up = saturate(input_up, properties->amp_drive_value);
                }
                else if (properties->amp_drive_mode == AMP_DRIVE_MODE_SOFT_CLIP) {
                    output_up = soft_clip(input_up, properties->amp_drive_value);
                }
                else if (properties->amp_drive_mode == MIXER_DRIVE_MODE_CP_3_POSITIVE) {
                    output_up = cp3_pos(input_up, properties->amp_drive_value);
                }
                else if (properties->amp_drive_mode == MIXER_DRIVE_MODE_CP_3_NEGATIVE) {
                    output_up = cp3_neg(input_up, properties->amp_drive_value);
                }
                
                amp_drive_samples->pushSample(output_up);
            }
            amp_oversampler->downsample(amp_drive_samples, amp_out_samples, amp_oversample_factor);
            amp_signal = amp_out_samples->popSample();
        }
    
        TJBox_Float32 amp_pan = clip_bi(routing->get_matrix_output(properties->amp_pan_mod_selection, properties->amp_pan_mod_amount_value, my_num)[0] + properties->audio_in_amp_pan_trim*amp_inputs[AMP_IN_PAN] + properties->cv_in_amp_pan_value);
        if (!is_on) {
            // turning on
            amp_pan_filtered = amp_pan;
        }
        amp_pan_filtered = iir_old*amp_pan_filtered + iir_new*amp_pan;
        amp_signal[0] *= (1.0f - amp_pan_filtered);
        amp_signal[1] *= (1.0f + amp_pan_filtered);
        
        amp_signal[0] *= amp_level;
        amp_signal[1] *= amp_level;
        
        routing->set_amp(my_num, amp_signal);
        
        is_fresh = false;
        is_on = true;
        
        return amp_signal;
    }
    
    inline void filter_process_freqeuency(void) {
        // Frequency
        if (properties->filters_frequency_value != filters_frequency_value_prev) {
            cutoff_note_2 = 69.0f + 12.0f*log10f(properties->filters_frequency_value/properties->master_tune_value)/0.30102999566398119521373889472449f;
            filters_frequency_value_prev = properties->filters_frequency_value;
        }
        TJBox_Float32 cutoff_note_2_total = cutoff_note_2;
        // Frequency Mod 1
        if (properties->filters_frequency_mod_1_selection == FILTERS_FREQUENCY_MOD_1_SELECTION_NOTE) {
            cutoff_note_2_total += 6.5f*0.01f*properties->filters_frequency_mod_1_amount_value + 127*0.5f*(routing->get_matrix_output(properties->filters_frequency_mod_1_selection, properties->filters_frequency_mod_1_amount_value, my_num))[0];
        }
        else {
            cutoff_note_2_total += 127*routing->get_matrix_output(properties->filters_frequency_mod_1_selection, properties->filters_frequency_mod_1_amount_value, my_num)[0];
        }
        // Frequency Mod 2
        if (properties->filters_frequency_mod_2_selection == FILTERS_FREQUENCY_MOD_2_SELECTION_NOTE) {
            cutoff_note_2_total += 6.5f*0.01f*properties->filters_frequency_mod_2_amount_value + 127*0.5f*(routing->get_matrix_output(properties->filters_frequency_mod_2_selection, properties->filters_frequency_mod_2_amount_value, my_num))[0];
        }
        else {
            cutoff_note_2_total += 127*routing->get_matrix_output(properties->filters_frequency_mod_2_selection, properties->filters_frequency_mod_2_amount_value, my_num)[0];
        }
        // Frequency Mod 3
        if (properties->filters_frequency_mod_3_selection == FILTERS_FREQUENCY_MOD_3_SELECTION_NOTE) {
            cutoff_note_2_total += 6.5f*0.01f*properties->filters_frequency_mod_3_amount_value + 127*0.5f*(routing->get_matrix_output(properties->filters_frequency_mod_3_selection, properties->filters_frequency_mod_3_amount_value, my_num))[0];
        }
        else {
            cutoff_note_2_total += 127*routing->get_matrix_output(properties->filters_frequency_mod_3_selection, properties->filters_frequency_mod_3_amount_value, my_num)[0];
        }
        float4x32 filter_inputs = routing->get_filter_inputs();
        cutoff_note_2_total += 127*properties->audio_in_filter_frequency_trim*filter_inputs[FILTER_IN_FREQUENCY];
        cutoff_note_2_total += 127*properties->cv_in_filter_frequency_value;
        
        // Modifier
        TJBox_Float32 cutoff_note_1_total = cutoff_note_2_total;
        if (properties->filters_mode == FILTERS_MODE_HP_LP) {
            cutoff_note_1_total -= 12*properties->filters_bandwidth_value;
            
        }
        else if (properties->filters_mode == FILTERS_MODE_DUAL_LP) {
            cutoff_note_1_total += 12*properties->filters_spacing_value;
        }
        
        if (cutoff_note_1_total != cutoff_note_1_total_prev) {
            filter1_frequency_value_total = midi_to_freq(cutoff_note_1_total);
            cutoff_note_1_total_prev = cutoff_note_1_total;
            if (filter1_frequency_value_total > 22e3) {
                filter1_frequency_value_total = 22e3;
            }
            else if (filter1_frequency_value_total < 20) {
                filter1_frequency_value_total = 20;
            }
        }
        if (cutoff_note_2_total != cutoff_note_2_total_prev) {
            filter2_frequency_value_total = midi_to_freq(cutoff_note_2_total);
            cutoff_note_2_total_prev = cutoff_note_2_total;
            if (filter2_frequency_value_total > 22e3) {
                filter2_frequency_value_total = 22e3;
            }
            else if (filter2_frequency_value_total < 20) {
                filter2_frequency_value_total = 20;
            }
        }
    }
    
    inline void filter_process_resonance(void) {
        // filters resonance
        float4x32 filter_inputs = routing->get_filter_inputs();
        filters_resonance_with_mod = properties->filters_resonance_filtered + properties->audio_in_filter_resonance_trim*filter_inputs[FILTER_IN_RESONANCE] + properties->cv_in_filter_resonance_value;
        if (filters_resonance_with_mod < 0.0f) {
            filters_resonance_with_mod = 0.0f;
        }
        else if (filters_resonance_with_mod > 1.0f) {
            filters_resonance_with_mod = 1.0f;
        }
    }
    
    inline void amp_process_level(void) {
        float4x32 amp_inputs = routing->get_amp_inputs();
        amp_level = 1.0f;
        
        if (properties->amp_control_mod_1_selection != AMP_CONTROL_MOD_1_SELECTION_OFF) {
            TJBox_Float32 matrix_output = routing->get_matrix_output(properties->amp_control_mod_1_selection, 100.0f, my_num)[0];
            if (properties->amp_control_mod_1_selection == AMP_CONTROL_MOD_1_SELECTION_EG_1 || properties->amp_control_mod_1_selection == AMP_CONTROL_MOD_1_SELECTION_EG_2) {
                matrix_output = -1.0f + 2.0f*matrix_output;
            }
            if (properties->amp_control_mod_1_amount_value > 0) {
                amp_level *= 1.0f - my_fabs(0.01f*properties->amp_control_mod_1_amount_value) + my_fabs(0.01f*properties->amp_control_mod_1_amount_value)*(0.5f + 0.5f*matrix_output);
            }
            else {
                amp_level *= 1.0f - my_fabs(0.01f*properties->amp_control_mod_1_amount_value) + my_fabs(0.01f*properties->amp_control_mod_1_amount_value)*(0.5f - 0.5f*matrix_output);
            }
        }
        if (properties->amp_control_mod_2_selection != AMP_CONTROL_MOD_2_SELECTION_OFF) {
            TJBox_Float32 matrix_output = routing->get_matrix_output(properties->amp_control_mod_2_selection, 100.0f, my_num)[0];
            if (properties->amp_control_mod_2_selection == AMP_CONTROL_MOD_2_SELECTION_EG_1 || properties->amp_control_mod_2_selection == AMP_CONTROL_MOD_2_SELECTION_EG_2) {
                matrix_output = -1.0f + 2.0f*matrix_output;
            }
            if (properties->amp_control_mod_2_amount_value > 0) {
                amp_level *= 1.0f - my_fabs(0.01f*properties->amp_control_mod_2_amount_value) + my_fabs(0.01f*properties->amp_control_mod_2_amount_value)*(0.5f + 0.5f*matrix_output);
            }
            else {
                amp_level *= 1.0f - my_fabs(0.01f*properties->amp_control_mod_2_amount_value) + my_fabs(0.01f*properties->amp_control_mod_2_amount_value)*(0.5f - 0.5f*matrix_output);
            }
        }
        if (properties->audio_in_amp_control_connected) {
            amp_level *= 1.0f - 0.5f*properties->audio_in_amp_control_trim + 0.5f*properties->audio_in_amp_control_trim*amp_inputs[AMP_IN_CONTROL];
        }
        if (properties->cv_in_amp_control_connected) {
            amp_level *= 1.0f - 0.5f*properties->cv_in_amp_control_trim + 0.5f*properties->cv_in_amp_control_trim*properties->cv_in_amp_control_value;
        }
        
        if (properties->amp_level_mode == AMP_LEVEL_MODE_LINEAR) {
            amp_level *= powf(10.0f, properties->amp_level_db_value/20.0f);
        }
        else {
            amp_level *= -AMP_LEVEL_DB_MIN;
            amp_level += AMP_LEVEL_DB_MIN;
            amp_level += properties->amp_level_db_value;
            amp_level = powf(10.0f, amp_level/20.0f);
        }
    }
    
    void calc_filter_frequency_modulation_lf(void) {
        filter_frequency_modulation_lf = false;
        
        if (oscillators->selection_lf(properties->filters_frequency_mod_1_selection) &&
            oscillators->selection_lf(properties->filters_frequency_mod_2_selection) &&
            oscillators->selection_lf(properties->filters_frequency_mod_3_selection) &&
            !properties->audio_in_filter_frequency_connected) {
            filter_frequency_modulation_lf = true;
        }
    }
    
    void calc_filter_resonance_modulation_lf(void) {
        filter_resonance_modulation_lf = false;
        
        if (!properties->audio_in_filter_resonance_connected) {
            filter_resonance_modulation_lf = true;
        }
    }
    
    void calc_amp_level_modulation_lf(void) {
        amp_level_modulation_lf = false;
        
        if (oscillators->selection_lf(properties->amp_control_mod_1_selection) &&
            oscillators->selection_lf(properties->amp_control_mod_2_selection) &&
            !properties->audio_in_amp_control_connected) {
            amp_level_modulation_lf = true;
        }
    }
};
