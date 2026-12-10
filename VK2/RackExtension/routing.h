#define my_fabs(a) (((a) < 0) ? -(a) : (a))
#define sign(a) (((a) < 0) ? -1 : 1)

const float4x32 one_twenty_sevens = {127.0f, 127.0f, 127.0f, 127.0f};

class routing_t {
private:
    // data
    float4x32 osc_frequency_input;
    float4x32 osc_fm_input;
    float4x32 osc_shape_input;
    float4x32 filter_inputs;
    float4x32 amp_inputs;
    float4x32 general_1_4_inputs;
    float4x32 general_5_6_inputs;
    float4x32 mixer[NUM_VOICES];
    float4x32 filters[NUM_VOICES];
    float4x32 amp[NUM_VOICES];
    float4x32 note[NUM_VOICES];
    float4x32 pink_noise[NUM_VOICES];
    float4x32 white_noise[NUM_VOICES];
    float4x32 osc_output[NUM_VOICES][NUM_WAVES][2];
    TJBox_Float32 lfo_waveform[NUM_LFOS][NUM_LFO_WAVES];
    float4x32 env_storage[NUM_VOICES];
    class lfos_t *lfos;
    // GUI Interface
    class data_t const *const properties;
public:
	// data
    int cur_voice;
    int velocity[NUM_VOICES];
    TJBox_Float32 random[NUM_VOICES];
    TJBox_Float32 note_number[NUM_VOICES];
    // Public Interface
	routing_t(data_t const *const properties_init, lfos_t *lfos_init);
    
	inline void set_env1(int voice, TJBox_Float32 env1_value) {
        env1_value = 0.5f*(env1_value + 1.0f);
        env1_value = (1.0f - properties->env1_velocity_sensitivity_filtered)*env1_value + properties->env1_velocity_sensitivity_filtered*(velocity[voice]/127.0f)*env1_value;
		env_storage[voice][0] = env1_value;
	}

    inline void set_env2(int voice, TJBox_Float32 env2_value) {
        env2_value = 0.5f*(env2_value + 1.0f);
        env2_value = (1.0f - properties->env2_velocity_sensitivity_filtered)*env2_value + properties->env2_velocity_sensitivity_filtered*(velocity[voice]/127.0f)*env2_value;
        env_storage[voice][1] = env2_value;
    }
    
    inline void set_osc_frequency_input(float4x32 value) {
        osc_frequency_input = value;
    }
    
    inline float4x32 get_osc_frequency_input(void) {
        return osc_frequency_input;
    }
    
    inline void set_osc_fm_input(float4x32 value) {
        osc_fm_input = value;
    }
    
    inline float4x32 get_osc_fm_input(void) {
        return osc_fm_input;
    }
    
    inline void set_osc_shape_input(float4x32 value) {
        osc_shape_input = value;
    }
    
    inline float4x32 get_osc_shape_input(void) {
        return osc_shape_input;
    }
    
    inline void set_filter_inputs(float4x32 value) {
        filter_inputs = value;
    }
    
    inline float4x32 get_filter_inputs(void) {
        return filter_inputs;
    }
    
    inline void set_amp_inputs(float4x32 value) {
        amp_inputs = value;
    }
    
    inline float4x32 get_amp_inputs(void) {
        return amp_inputs;
    }
    
    inline void set_general_1_4_inputs(float4x32 value) {
        general_1_4_inputs = value;
    }
    
    inline float4x32 get_general_1_4_inputs(void) {
        return general_1_4_inputs;
    }
    
    inline void set_general_5_6_inputs(float4x32 value) {
        general_5_6_inputs = value;
    }
    
    inline float4x32 get_general_5_6_inputs(void) {
        return general_5_6_inputs;
    }
    
    inline void set_osc_output(int voice, float4x32 osc_output_value[NUM_WAVES][2]) {
        for (int wave = 0; wave < NUM_WAVES; wave++) {
            osc_output[voice][wave][0] = osc_output_value[wave][0];
            osc_output[voice][wave][1] = osc_output_value[wave][1];
        }
    }
    
    inline void set_midi_num(int voice, float4x32 midi_nums_value) {
        note[voice] = midi_nums_value;
        note[voice] = -ones + twos*note[voice]/one_twenty_sevens;
    }
    
    inline void set_mixer(int voice, float4x32 mixer_value) {
        mixer[voice] = mixer_value;
    }
    
    inline void set_filters(int voice, float4x32 filters_value) {
        filters[voice] = filters_value;
    }
    
    inline void set_amp(int voice, float4x32 amp_value) {
        amp[voice] = amp_value;
    }
    
    inline void set_pink_noise(int voice, float4x32 pink_noise_value) {
        pink_noise[voice] = pink_noise_value;
    }
    
    inline void set_white_noise(int voice, float4x32 white_noise_value) {
        white_noise[voice] = white_noise_value;
    }
    
    inline float4x32 get_osc_output(int wave, int voice) {
        const float4x32 my_half = {0.5f, 0.5f, 0.5f, 0.5f};
        return my_half*osc_output[voice][wave][0] + my_half*osc_output[voice][wave][1];
    }
    
    /*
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
     -- ui_selector_text = "Mod Bus 2"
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
     */
    
    inline float4x32 get_matrix_output(int selection, TJBox_Float32 amount_value, int voice) {
        float4x32 output = zeros;
        
        switch (selection) {
            case OSC1_FREQUENCY_MOD_1_SELECTION_OFF:
                return zeros;
            case OSC1_FREQUENCY_MOD_1_SELECTION_NOTE:
                output = note[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_VELOCITY:
                output[0] = -1.0f + 2.0f*velocity[voice]/127.0f;
                output[1] = -1.0f + 2.0f*velocity[voice]/127.0f;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_A_TOUCH:
                output[0] = properties->aftertouch_with_cv_filtered;
                output[1] = properties->aftertouch_with_cv_filtered;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL:
                output[0] = properties->mod_wheel_with_cv_filtered;
                output[1] = properties->mod_wheel_with_cv_filtered;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_P_WHEEL:
                output[0] = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
                output[1] = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CONSTANT:
                output[0] = 1.0f;
                output[1] = 1.0f;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_RANDOM:
                output[0] = -1.0f + 2.0f*random[voice];
                output[1] = -1.0f + 2.0f*random[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE:
                output[0] = osc_output[voice][SINE_WAVE][0][OSC1];
                output[1] = osc_output[voice][SINE_WAVE][1][OSC1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SINE:
                output[0] = osc_output[voice][SINE_WAVE][0][OSC2];
                output[1] = osc_output[voice][SINE_WAVE][1][OSC2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SINE:
                output[0] = osc_output[voice][SINE_WAVE][0][OSC3];
                output[1] = osc_output[voice][SINE_WAVE][1][OSC3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI:
                output[0] = osc_output[voice][TRI_WAVE][0][OSC1];
                output[1] = osc_output[voice][TRI_WAVE][1][OSC1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_TRI:
                output[0] = osc_output[voice][TRI_WAVE][0][OSC2];
                output[1] = osc_output[voice][TRI_WAVE][1][OSC2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_TRI:
                output[0] = osc_output[voice][TRI_WAVE][0][OSC3];
                output[1] = osc_output[voice][TRI_WAVE][1][OSC3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW:
                output[0] = osc_output[voice][SAW_WAVE][0][OSC1];
                output[1] = osc_output[voice][SAW_WAVE][1][OSC1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SAW:
                output[0] = osc_output[voice][SAW_WAVE][0][OSC2];
                output[1] = osc_output[voice][SAW_WAVE][1][OSC2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SAW:
                output[0] = osc_output[voice][SAW_WAVE][0][OSC3];
                output[1] = osc_output[voice][SAW_WAVE][1][OSC3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT:
                output[0] = osc_output[voice][RECT_WAVE][0][OSC1];
                output[1] = osc_output[voice][RECT_WAVE][1][OSC1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_RECT:
                output[0] = osc_output[voice][RECT_WAVE][0][OSC2];
                output[1] = osc_output[voice][RECT_WAVE][1][OSC2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_RECT:
                output[0] = osc_output[voice][RECT_WAVE][0][OSC3];
                output[1] = osc_output[voice][RECT_WAVE][1][OSC3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1:
                output[0] = osc_output[voice][VK_1_WAVE][0][OSC1];
                output[1] = osc_output[voice][VK_1_WAVE][1][OSC1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1:
                output[0] = osc_output[voice][VK_1_WAVE][0][OSC2];
                output[1] = osc_output[voice][VK_1_WAVE][1][OSC2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1:
                output[0] = osc_output[voice][VK_1_WAVE][0][OSC3];
                output[1] = osc_output[voice][VK_1_WAVE][1][OSC3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_MIXER:
                output = mixer[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_FILTERS:
                output = filters[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AMP:
                output = amp[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_P_NOISE:
                output = pink_noise[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_W_NOISE:
                output = white_noise[voice];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SINE:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_SINE_WAVE];
                output[1] = lfo_waveform[0][LFO_SINE_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_TRI:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_TRI_WAVE];
                output[1] = lfo_waveform[0][LFO_TRI_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SAW:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_SAW_WAVE];
                output[1] = lfo_waveform[0][LFO_SAW_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_RAMP:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_RAMP_WAVE];
                output[1] = lfo_waveform[0][LFO_RAMP_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SQR:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_SQUARE_WAVE];
                output[1] = lfo_waveform[0][LFO_SQUARE_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SH_1:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_SH_WAVE];
                output[1] = lfo_waveform[0][LFO_SH_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO1_SH_2:
                lfos->waveform_sample(lfo_waveform, 0);
                output[0] = lfo_waveform[0][LFO_SH_SMOOTH_WAVE];
                output[1] = lfo_waveform[0][LFO_SH_SMOOTH_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SINE:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_SINE_WAVE];
                output[1] = lfo_waveform[1][LFO_SINE_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_TRI:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_TRI_WAVE];
                output[1] = lfo_waveform[1][LFO_TRI_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SAW:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_SAW_WAVE];
                output[1] = lfo_waveform[1][LFO_SAW_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_RAMP:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_RAMP_WAVE];
                output[1] = lfo_waveform[1][LFO_RAMP_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SQR:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_SQUARE_WAVE];
                output[1] = lfo_waveform[1][LFO_SQUARE_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SH_1:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_SH_WAVE];
                output[1] = lfo_waveform[1][LFO_SH_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_LFO2_SH_2:
                lfos->waveform_sample(lfo_waveform, 1);
                output[0] = lfo_waveform[1][LFO_SH_SMOOTH_WAVE];
                output[1] = lfo_waveform[1][LFO_SH_SMOOTH_WAVE];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_EG_1:
                output[0] = env_storage[voice][0];
                output[1] = env_storage[voice][0];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_EG_2:
                output[0] = env_storage[voice][1];
                output[1] = env_storage[voice][1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1:
                    // self recursion
                if (properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                    properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW ||
                    // mutual recursion with sources
                    ((properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                      properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) &&
                     (properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                      properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW)) ||
                    // mutual recursion with source and scale
                    ((properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                      properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) &&
                     (properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                      properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW))) {
                    output = get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_CONSTANT, 100.0f, voice);
                }
                else if (properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OFF || properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1) {
                    output = get_matrix_output(properties->modbus1_source_selection, 100.0f, voice);
                }
                else {
                    TJBox_Float32 scale_value = 0.0;
                        // self recursion
                    if (properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW ||
                        // mutual recursion
                        ((properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                          properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW) &&
                         (properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                          properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW))) {
                        scale_value = 1.0f;
                    }
                    else if (properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_A_TOUCH ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1 ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SINE ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_TRI ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SAW ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_RECT ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1 ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SINE ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_TRI ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SAW ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_RECT ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1 ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_EG_1 ||
                        properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_EG_2) {
                        scale_value = get_matrix_output(properties->modbus1_scale_selection, 100.0f, voice)[0];
                    }
                    else {
                        scale_value = 0.5f + 0.5f*get_matrix_output(properties->modbus1_scale_selection, 100.0f, voice)[0];
                    }
                    if (properties->modbus1_scale_amount_value > 0.0) {
                        output = get_matrix_output(properties->modbus1_source_selection, 100.0f - properties->modbus1_scale_amount_value + properties->modbus1_scale_amount_value*scale_value, voice);
                    }
                    else {
                        output = get_matrix_output(properties->modbus1_source_selection, 100.0f + properties->modbus1_scale_amount_value - properties->modbus1_scale_amount_value*(1.0f - scale_value), voice);
                    }
                }
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW:
                output = get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL, 100.0f, voice)*get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1, 100.0f, voice);
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2:
                    // self recursion
                if (properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                    properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW  ||
                    // mutual recursion with sources
                    ((properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                      properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW) &&
                     (properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                      properties->modbus1_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW)) ||
                    // mutual recursion with source and scale
                    ((properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                      properties->modbus2_source_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW) &&
                     (properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                      properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW))) {
                    output = get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_CONSTANT, 100.0f, voice);
                }
                else if (properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OFF || properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2) {
                    output = get_matrix_output(properties->modbus2_source_selection, 100.0f, voice);
                }
                else {
                    TJBox_Float32 scale_value = 0.0;
                        // self recursion
                    if (properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW  ||
                        // mutual recusions
                        ((properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1 ||
                          properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_1TIMESMW) &&
                         (properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2 ||
                          properties->modbus1_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW))) {
                        scale_value = 1.0f;
                    }
                    else if (properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_A_TOUCH ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SINE ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_TRI ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_SAW ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_RECT ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC1_VK_1 ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SINE ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_TRI ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_SAW ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_RECT ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC2_VK_1 ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SINE ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_TRI ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_SAW ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_RECT ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_OSC3_VK_1 ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_EG_1 ||
                        properties->modbus2_scale_selection == OSC1_FREQUENCY_MOD_1_SELECTION_EG_2) {
                        scale_value = get_matrix_output(properties->modbus2_scale_selection, 100.0f, voice)[0];
                    }
                    else {
                        scale_value = 0.5f + 0.5f*get_matrix_output(properties->modbus2_scale_selection, 100.0f, voice)[0];
                    }
                    if (properties->modbus2_scale_amount_value > 0.0) {
                        output = get_matrix_output(properties->modbus2_source_selection, 100.0f - properties->modbus2_scale_amount_value + properties->modbus2_scale_amount_value*scale_value, voice);
                    }
                    else {
                        output = get_matrix_output(properties->modbus2_source_selection, 100.0f + properties->modbus2_scale_amount_value - properties->modbus2_scale_amount_value*(1.0f - scale_value), voice);
                    }
                }
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2TIMESMW:
                output = get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_M_WHEEL, 100.0f, voice)*get_matrix_output(OSC1_FREQUENCY_MOD_1_SELECTION_MOD_BUS_2, 100.0f, voice);
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_1:
                output[0] = properties->cv_in_general_1_value;
                output[1] = properties->cv_in_general_1_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_2:
                output[0] = properties->cv_in_general_2_value;
                output[1] = properties->cv_in_general_2_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_3:
                output[0] = properties->cv_in_general_3_value;
                output[1] = properties->cv_in_general_3_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_4:
                output[0] = properties->cv_in_general_4_value;
                output[1] = properties->cv_in_general_4_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_5:
                output[0] = properties->cv_in_general_5_value;
                output[1] = properties->cv_in_general_5_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_CV_IN_6:
                output[0] = properties->cv_in_general_6_value;
                output[1] = properties->cv_in_general_6_value;
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_1:
                output[0] = general_1_4_inputs[IN_1];
                output[1] = general_1_4_inputs[IN_1];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_2:
                output[0] = general_1_4_inputs[IN_2];
                output[1] = general_1_4_inputs[IN_2];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_3:
                output[0] = general_1_4_inputs[IN_3];
                output[1] = general_1_4_inputs[IN_3];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_4:
                output[0] = general_1_4_inputs[IN_4];
                output[1] = general_1_4_inputs[IN_4];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_5:
                output[0] = general_5_6_inputs[IN_5];
                output[1] = general_5_6_inputs[IN_5];
                break;
            case OSC1_FREQUENCY_MOD_1_SELECTION_AUDIO_IN_6:
                output[0] = general_5_6_inputs[IN_6];
                output[1] = general_5_6_inputs[IN_6];
                break;
        }
        
        amount_value *= 0.01f;
        float4x32 amount_vec = {amount_value, amount_value, amount_value, amount_value};
        
        return amount_vec*output;
    }
    
    inline float4x32 get_matrix_output_stereo(int selection, TJBox_Float32 amount_value, int voice) {
        float4x32 output = zeros;
        
        switch (selection) {
            case MIX1_SELECTION_AUDIO_IN_1_2:
                output[0] = general_1_4_inputs[IN_1];
                output[1] = general_1_4_inputs[IN_2];
                break;
            case MIX1_SELECTION_AUDIO_IN_3_4:
                output[0] = general_1_4_inputs[IN_3];
                output[1] = general_1_4_inputs[IN_4];
                break;
            case MIX1_SELECTION_AUDIO_IN_5_6:
                output[0] = general_5_6_inputs[IN_5];
                output[1] = general_5_6_inputs[IN_6];
                break;
            default:
                return get_matrix_output(selection, amount_value, voice);
        }
        
        amount_value *= 0.01f;
        float4x32 amount_vec = {amount_value, amount_value, amount_value, amount_value};
        
        return amount_vec*output;
    }
};
