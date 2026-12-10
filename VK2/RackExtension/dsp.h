#define BATCH_SIZE 64
#define NUM_VOICES 6
#define NUM_MIDI_NOTES 128
#define INTERNAL_SAMPLE_RATE 44100
#define KNOB_AT_ZERO 2e-3
#define PI 3.14159265358979323846f
#define USE_COUNTERS_DIVIDER 1024
#define MY_COUNTER_MOD 1024

#define NUM_OSCILLATORS 3
#define OSC1 0
#define OSC2 1
#define OSC3 2

#define SINE_WAVE 0
#define TRI_WAVE 1
#define SAW_WAVE 2
#define RECT_WAVE 3
#define VK_1_WAVE 4
#define NUM_WAVES 5

#define LFO_SINE_WAVE 0
#define LFO_TRI_WAVE 1
#define LFO_SAW_WAVE 2
#define LFO_RAMP_WAVE 3
#define LFO_SQUARE_WAVE 4
#define LFO_SH_WAVE 5
#define LFO_SH_SMOOTH_WAVE 6
#define NUM_LFO_WAVES 7

#define FILTER_IN_SIGNAL_1 0
#define FILTER_IN_SIGNAL_2 1
#define FILTER_IN_FREQUENCY 2
#define FILTER_IN_RESONANCE 3

#define AMP_IN_SIGNAL_1 0
#define AMP_IN_SIGNAL_2 1
#define AMP_IN_CONTROL 2
#define AMP_IN_PAN 3

#define IN_1 0
#define IN_2 1
#define IN_3 2
#define IN_4 3
#define IN_5 0
#define IN_6 1

#define my_floor(a) (((a) < 0) ? ((int)(a) - 1) : ((int)(a)))

inline TJBox_Float32 clip(TJBox_Float32 num) {
    num = (num < 0) ? 0 : num;
    num = (num > 1) ? 1 : num;
    return num;
}

inline TJBox_Float32 clip_bi(TJBox_Float32 num) {
    num = (num < -1) ? -1 : num;
    num = (num > +1) ? +1 : num;
    return num;
}

//#ifndef atanh
//inline TJBox_Float32 atanh(TJBox_Float32 x) {
//   return (log(1+x) - log(1-x))/2;
//}
//#endif

class my_rand_t {
private:
    int waveform;
public:
    my_rand_t(void) {
        waveform = 0;
    }
    inline void seed(int seed) {
        waveform = 1234567*seed*seed*seed;
    }
    inline void reset(void) {
        waveform = 0;
    }
    inline TJBox_Float32 tick(void) {
        waveform += 12345;
        waveform *= 1103515245;
        return 0.5f + 0.5f*waveform/2147483647.0f;
    }
};

class noise_t {
private:
    int waveform;
public:
    noise_t(void) {
        waveform = rand() % 2147483647;
    }
    inline TJBox_Float32 tick(void) {
        waveform += 12345;
        waveform *= 1103515245;
        return waveform/2147483647.0f;
    }
};

class pink_filter_t {
private:
    TJBox_Float32 in_mem1;
    TJBox_Float32 in_mem2;
    TJBox_Float32 in_mem3;
    TJBox_Float32 out_mem1;
    TJBox_Float32 out_mem2;
    TJBox_Float32 out_mem3;
public:
    pink_filter_t(void) :
    in_mem1(0.0), in_mem2(0.0), in_mem3(0.0),
    out_mem1(0.0), out_mem2(0.0), out_mem3(0.0) {
    }
    inline TJBox_Float32 tick(TJBox_Float32 input) {
        const TJBox_Float32 b0 = 0.049922035f;
        const TJBox_Float32 b1 = -0.095993537f;
        const TJBox_Float32 b2 = 0.050612699f;
        const TJBox_Float32 b3 = -0.004408786f;
        const TJBox_Float32 a1 = -2.494956002f;
        const TJBox_Float32 a2 = 2.017265875f;
        const TJBox_Float32 a3 = -0.522189400f;
        TJBox_Float32 zeros_sum = input*b0 + in_mem1*b1 + in_mem2*b2 + in_mem3*b3;
        TJBox_Float32 poles_sum = -a1*out_mem1 + -a2*out_mem2 + -a3*out_mem3;
        TJBox_Float32 output = zeros_sum + poles_sum;
        // shift
        in_mem3 = in_mem2;
        in_mem2 = in_mem1;
        in_mem1 = input;
        out_mem3 = out_mem2;
        out_mem2 = out_mem1;
        out_mem1 = output;
        output *= 6.0f;
        return output;
    }
};

class lag_t {
private:
    TJBox_Float32 a, output, lag_time_prev;
    int system_sample_rate_prev;
public:
    
    lag_t(void) {
        a = 0.999f;
        output = 0.0;
        lag_time_prev = -1.0f;
        system_sample_rate_prev = 0;
    }
    
    inline TJBox_Float32 tick(int system_sample_rate, int divider, TJBox_Float32 lag_time, TJBox_Float32 input) {
        if (lag_time != lag_time_prev || system_sample_rate != system_sample_rate_prev) {
            a = exp(-1.0f*divider/(system_sample_rate*lag_time));
            lag_time_prev = lag_time;
            system_sample_rate_prev = system_sample_rate;
        }
        output = a*output + (1.0f - a)*input;
        return output;
    }
    
    inline TJBox_Float32 tick_a(TJBox_Float32 my_a, TJBox_Float32 input) {
        output = my_a*output + (1.0f - my_a)*input;
        return output;
    }
    
    inline void reset(void) {
        output = 0.0;
    }
};

class random_walk_t {
private:
    TJBox_Float32 counter;
    TJBox_Float32 waveform;
    lag_t *smoother;
    my_rand_t *my_rand;
public:
    random_walk_t(int seed) {
        waveform = 2.0f*seed-3.0f;
        counter = 0.0;
        smoother = new lag_t();
        my_rand = new my_rand_t();
        my_rand->seed(seed);
    }
    
    inline TJBox_Float32 tick(int system_sample_rate, TJBox_Float32 freq) {
        TJBox_Float32 P = system_sample_rate/freq;
        if (counter > P) {
            counter -= P;
            int rand_int = (int)(1000*my_rand->tick());
            waveform += rand_int%3 - 1;
        }
        if (waveform > 3) {
            waveform = 3;
        }
        else if (waveform < -3) {
            waveform = -3;
        }
        counter += 1.0f;
        return waveform;
    }
    
    void reset(int seed) {
        my_rand->seed(seed);
        waveform = 0;
    }
};

class smooth_random_walk_t {
private:
    TJBox_Float32 counter;
    TJBox_Float32 waveform;
    lag_t *smoother;
    my_rand_t *my_rand;
public:
    smooth_random_walk_t(int seed) {
        waveform = 2.0f*seed-3.0f;
        counter = 0.0;
        smoother = new lag_t();
        my_rand = new my_rand_t();
        my_rand->seed(seed);
    }
    
    inline TJBox_Float32 tick(int system_sample_rate, TJBox_Float32 freq) {
        TJBox_Float32 P = system_sample_rate/freq;
        if (counter > P) {
            counter -= P;
            int rand_int = (int)(1000*my_rand->tick());
            waveform += rand_int%3 - 1;
        }
        if (waveform > 10) {
            waveform = 10;
        }
        else if (waveform < -10) {
            waveform = -10;
        }
        counter += 1.0f;
        return smoother->tick_a(1.0f - 0.005f*(44100.0f/system_sample_rate), waveform);
    }
    
    void reset(int seed) {
        my_rand->seed(seed);
        waveform = 0;
    }
};

typedef struct note {
    int midi_num;
    int velocity;
    bool is_on;
    struct note *next;
    struct note *prev;
} note_t;

typedef struct note_change {
    bool change;
    int velocity;
    int start_index;
} note_change_t;

class dsp_t {
private:
    // data
    class effects_t *effects;
    noise_t *noise;
    pink_filter_t *pink_filter;
    
    class circular_buffer_t *in_samples_osc_freq_input;
    class circular_buffer_t *out_samples_osc_freq_input;
    class resample_t *resampler_osc_freq_input;
    
    class circular_buffer_t *in_samples_osc_fm_input;
    class circular_buffer_t *out_samples_osc_fm_input;
    class resample_t *resampler_osc_fm_input;
    
    class circular_buffer_t *in_samples_osc_shape_input;
    class circular_buffer_t *out_samples_osc_shape_input;
    class resample_t *resampler_osc_shape_input;
    
    class circular_buffer_t *in_samples_filter_inputs;
    class circular_buffer_t *out_samples_filter_inputs;
    class resample_t *resampler_filter_inputs;
    
    class circular_buffer_t *in_samples_amp_inputs;
    class circular_buffer_t *out_samples_amp_inputs;
    class resample_t *resampler_amp_inputs;
    
    class circular_buffer_t *in_samples_general_1_4_inputs;
    class circular_buffer_t *out_samples_general_1_4_inputs;
    class resample_t *resampler_general_1_4_inputs;
    
    class circular_buffer_t *in_samples_general_5_6_inputs;
    class circular_buffer_t *out_samples_general_5_6_inputs;
    class resample_t *resampler_general_5_6_inputs;
    
    class resample_t *out_resampler;
    
    class circular_buffer_t *in_samples_osc_waves[NUM_WAVES];
    class circular_buffer_t *out_samples_osc_waves[NUM_WAVES];
    
    class circular_buffer_t *in_samples_mod_bus;
    class circular_buffer_t *out_samples_mod_bus;
    
    class circular_buffer_t *in_samples_mixer_filters;
    class circular_buffer_t *out_samples_mixer_filters;;
    
    class circular_buffer_t *in_samples_amp;
    class circular_buffer_t *out_samples_amp;
    
    bool audio_out_osc1_sine_connected_prev;
    bool audio_out_osc2_sine_connected_prev;
    bool audio_out_osc3_sine_connected_prev;
        
    bool audio_out_osc1_triangular_connected_prev;
    bool audio_out_osc2_triangular_connected_prev;
    bool audio_out_osc3_triangular_connected_prev;
        
    bool audio_out_osc1_sawtooth_connected_prev;
    bool audio_out_osc2_sawtooth_connected_prev;
    bool audio_out_osc3_sawtooth_connected_prev;
        
    bool audio_out_osc1_rectangular_connected_prev;
    bool audio_out_osc2_rectangular_connected_prev;
    bool audio_out_osc3_rectangular_connected_prev;
        
    bool audio_out_osc1_variable_connected_prev;
    bool audio_out_osc2_variable_connected_prev;
    bool audio_out_osc3_variable_connected_prev;
        
    bool cv_out_osc1_sine_connected_prev;
    bool cv_out_osc2_sine_connected_prev;
    bool cv_out_osc3_sine_connected_prev;
        
    bool cv_out_osc1_triangular_connected_prev;
    bool cv_out_osc2_triangular_connected_prev;
    bool cv_out_osc3_triangular_connected_prev;
        
    bool cv_out_osc1_sawtooth_connected_prev;
    bool cv_out_osc2_sawtooth_connected_prev;
    bool cv_out_osc3_sawtooth_connected_prev;
        
    bool cv_out_osc1_rectangular_connected_prev;
    bool cv_out_osc2_rectangular_connected_prev;
    bool cv_out_osc3_rectangular_connected_prev;
        
    bool cv_out_osc1_variable_connected_prev;
    bool cv_out_osc2_variable_connected_prev;
    bool cv_out_osc3_variable_connected_prev;

	int my_counter;
    int display_voice_prev;
    note_change_t note_on_array[NUM_MIDI_NOTES];
    note_change_t note_off_array[NUM_MIDI_NOTES];
    bool note_changed;
    note_t *head;
    note_t *tail;
    note_t note_list[NUM_MIDI_NOTES];
    int cur_voice;
    class voice_t *voices[NUM_VOICES];
    class wavetables_t *wavetables;
    class lfos_t *lfos;
    // previous
    int table_size_prev;
    int osc_select_prev;
    int osc1_mod1_amount_prev;
    int osc1_mod2_amount_prev;
    int osc1_mod3_amount_prev;
    int osc2_mod1_amount_prev;
    int osc2_mod2_amount_prev;
    int osc2_mod3_amount_prev;
    int osc3_mod1_amount_prev;
    int osc3_mod2_amount_prev;
    int osc3_mod3_amount_prev;
    int osc1_wavetable_position_prev;
    int osc2_wavetable_position_prev;
    int osc3_wavetable_position_prev;
    // gate/note
    class PolyCV_receiver_t *polycv_receiver;
    bool polygate_valid_prev;
    bool polynote_valid_prev;
    TJBox_Float32 gate_value_prev;
    int cv_midi_num_prev;
    // functions
    bool osc_connection_change(void);
    void update_current_display_waveform(int my_voice);
    void note_change(int midi_num, int velocity);
    void process_notes(int index);
    void process_gate_note(void);
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// Public Interface
    class routing_t *routing;
	dsp_t(data_t const *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(dsp_t const *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(TJBox_Float32 play_position);
	static void *create_native_object(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount);
    void sine_native_object_change(void);
    void tri_native_object_change(void);
    void saw_native_object_change(void);
    void rect_native_object_change(void);
    void var_native_object_change(void);
};

// code.google.com/p/fastapprox/source/browse/trunk/fastapprox
static inline float fastpow2(float p) {
    float offset = (p < 0) ? 1.0f : 0.0f;
    float clipp = (p < -126) ? -126.0f : p;
    int w = (int)clipp;
    float z = clipp - w + offset;
    union { unsigned int i; float f; } v = { (unsigned int) ( (1 << 23) * (clipp + 121.2740575f + 27.7280233f / (4.84252568f - z) - 1.49012907f * z) ) };
    return v.f;
}
