#define LFO_UPDATE_DIVIDER 1
#define NUM_LFOS 2

class lfos_t {
private:
	// data
    lag_t *lag[NUM_LFOS];
    bool sh_trig[NUM_LFOS];
    TJBox_Float32 sync_prev[NUM_LFOS];
    TJBox_Float32 freq[NUM_LFOS];
    class sine_t *sine;
    my_rand_t *my_rand;
    int update_counter;
	TJBox_Float32 lfo_1_sample;
	TJBox_Float32 lfo_2_sample;
	bool lfo_1_calculated;
	bool lfo_2_calculated;
	float4x32 my_x;
	// functions
	TJBox_Float32 triangle_sample(TJBox_Float32 x);
	TJBox_Float32 sawtooth_sample(TJBox_Float32 x);
    TJBox_Float32 ramp_sample(TJBox_Float32 x);
	TJBox_Float32 pwm_sample(TJBox_Float32 duty, TJBox_Float32 x);
    TJBox_Float32 sh_sample(void);
    void waveform_sample_calc(TJBox_Float32 waveform[NUM_LFOS][NUM_LFO_WAVES], int lfo_num);
    // GUI Interface
	class data_t const *const properties;
    class outputs_t *const outputs;
public:
	// data
    TJBox_Float32 *raw_waveforms;
	// Public Interface
    class routing_t *routing;
    void waveform_sample(TJBox_Float32 waveform[NUM_LFOS][NUM_LFO_WAVES], int lfo_num);
	void key_reset(void);
	void waveform_tick(void);
	void reset(void);
	lfos_t(data_t const *const properties_init, outputs_t *const outputs_init);
};


