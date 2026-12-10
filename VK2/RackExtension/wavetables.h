#define MOD_SELECT_OFF 0
#define MOD_SELECT_PD 1
#define MOD_SELECT_HARD_SYNC 2
#define MOD_SELECT_SOFT_SYNC 3
#define NUM_CACHED_WAVETABLES 1024
#define NUM_GUI_HARMONICS 26
#define IN_USE 2
#define MIN_TABLE_SIZE 512
#define MAX_TABLE_SIZE 2048
#define MOD_AMT_MAX 255

class wavetables_t {
private:
    // GUI Interface
    class data_t const *const properties;
    class outputs_t *const outputs;
    // data
    TJBox_Float32 *processed_waveform_pointers[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveform_pointers_prev[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveform_cross_fade_buffers[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    TJBox_Float32 *processed_waveforms[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int use_counters[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
	int processed_waveforms_wavetable_select[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_wavetable_size[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_num_harm[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_position[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_select[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod2_select[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod1_amt[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    int processed_waveforms_mod2_amt[NUM_WAVES][NUM_OSCILLATORS][NUM_CACHED_WAVETABLES];
    TJBox_Float32 *current_processed_waveform[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_position[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_amt[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_mod2_amt[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
	int current_processed_waveform_wavetable_select[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_wavetable_size[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_mod1_select[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int current_processed_waveform_mod2_select[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    int next_cache_loc[NUM_WAVES][NUM_OSCILLATORS];
    int last_cache_loc[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    lag_t *lag;
    float4x32 iir_new_vec;
    float4x32 iir_old_vec;
    TJBox_Float32 fm_sin_table[MAX_TABLE_SIZE];
    // functions
    TJBox_Float32 raw_waveform_interp(int wave, int osc,  int pos, TJBox_Float32 index);
    TJBox_Float32 processed_waveform_interp(int voice, int wave, int osc, TJBox_Float32 index);
public:
    TJBox_Float32 *raw_waveforms[NUM_WAVES][NUM_OSCILLATORS];
    void display_raw_waveform(int osc, int pos);
    void display_current_processed_waveform(int voice, int osc);
    int wavetable_select[NUM_WAVES][NUM_OSCILLATORS];
	bool reload[NUM_VOICES][NUM_WAVES][NUM_OSCILLATORS];
    
    wavetables_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
        for (int wave = 0; wave < NUM_WAVES; wave++) {
            for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
                next_cache_loc[wave][osc] = 0;
                raw_waveforms[wave][osc] = NULL;
                for (int voice = 0; voice < NUM_VOICES; voice++) {
                    current_processed_waveform[voice][wave][osc] = new TJBox_Float32[MAX_TABLE_SIZE];
                    memset(current_processed_waveform[voice][wave][osc], 0, MAX_TABLE_SIZE*sizeof(TJBox_Float32));
                    current_processed_waveform_position[voice][wave][osc] = -1;
                    current_processed_waveform_mod1_amt[voice][wave][osc] = -1;
                    current_processed_waveform_mod2_amt[voice][wave][osc] = -1;
                    current_processed_waveform_wavetable_select[voice][wave][osc] = -1;
                    current_processed_waveform_wavetable_size[voice][wave][osc] = -1;
                    current_processed_waveform_mod1_select[voice][wave][osc] = -1;
                    current_processed_waveform_mod2_select[voice][wave][osc] = -1;
                    reload[voice][wave][osc] = false;
                }
                for (int j = 0; j < NUM_CACHED_WAVETABLES; j++) {
                    use_counters[wave][osc][j] = 0;
                    processed_waveforms[wave][osc][j] = new TJBox_Float32[MAX_TABLE_SIZE+1];
                    memset(processed_waveforms[wave][osc][j], 0, (MAX_TABLE_SIZE+1)*sizeof(TJBox_Float32));
                    processed_waveforms_wavetable_select[wave][osc][j] = -1;
                    processed_waveforms_wavetable_size[wave][osc][j] = -1;
                    processed_waveforms_num_harm[wave][osc][j] = -1;
                    processed_waveforms_mod1_select[wave][osc][j] = -1;
                    processed_waveforms_mod2_select[wave][osc][j] = -1;
                    processed_waveforms_position[wave][osc][j] = -1;
                    processed_waveforms_mod1_amt[wave][osc][j] = -1;
                    processed_waveforms_mod2_amt[wave][osc][j] = -1;
                }
                for (int voice = 0; voice < NUM_VOICES; voice++) {
                    processed_waveform_cross_fade_buffers[voice][wave][osc] = new TJBox_Float32[MAX_TABLE_SIZE+1];
                    memset(processed_waveform_cross_fade_buffers[voice][wave][osc], 0, (MAX_TABLE_SIZE+1)*sizeof(TJBox_Float32));
                    processed_waveform_pointers[voice][wave][osc] = processed_waveform_cross_fade_buffers[voice][wave][osc];
                    processed_waveform_pointers_prev[voice][wave][osc] = processed_waveform_cross_fade_buffers[voice][wave][osc];
                    last_cache_loc[voice][wave][osc] = 0;
                }
                wavetable_select[wave][osc] = -1;
            }
        }
        TJBox_Float32 iir_new = 0.2f;
        float4x32 iir_new_vec_tmp = {iir_new, iir_new, iir_new, iir_new};
        iir_new_vec = iir_new_vec_tmp;
        iir_old_vec = ones - iir_new_vec;
        for (int i = 0; i < MAX_TABLE_SIZE; i++) {
            fm_sin_table[i] = sin_lookup((TJBox_Float32)i/MAX_TABLE_SIZE);
        }
        lag = new lag_t;
    }
    
    inline void decrement_use_counters(void) {
        for (int wave = 0; wave < NUM_WAVES; wave++) {
            for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
                for (int j = 0; j < NUM_CACHED_WAVETABLES; j++) {
                    if (use_counters[wave][osc][j] > 0) {
                        use_counters[wave][osc][j]--;
                    }
                }
            }
        }
    }
    
    inline TJBox_Float32 *lookup_processed_waveform(bool *miss, TJBox_Float32 *cross_fade_buffer, int voice, int wave, int osc, int num_harm, int position, int mod1_select, int mod2_select, int mod1_amt, int mod2_amt) {
        // Look in cache
        int cache_loc_pos = last_cache_loc[voice][wave][osc];
        int cache_loc_neg = last_cache_loc[voice][wave][osc];
        for (int i = 0; i < NUM_CACHED_WAVETABLES/2; i++) {
            if (processed_waveforms_num_harm[wave][osc][cache_loc_neg] == num_harm &&
                processed_waveforms_position[wave][osc][cache_loc_neg] == position &&
                processed_waveforms_mod1_amt[wave][osc][cache_loc_neg] == mod1_amt &&
                processed_waveforms_mod2_amt[wave][osc][cache_loc_neg] == mod2_amt &&
				processed_waveforms_mod1_select[wave][osc][cache_loc_neg] == mod1_select &&
				processed_waveforms_mod2_select[wave][osc][cache_loc_neg] == mod2_select &&
				processed_waveforms_wavetable_select[wave][osc][cache_loc_neg] == wavetable_select[wave][osc] &&
                processed_waveforms_wavetable_size[wave][osc][cache_loc_neg] == properties->osc_cpu) {
                use_counters[wave][osc][cache_loc_neg] = IN_USE;
				last_cache_loc[voice][wave][osc] = cache_loc_neg;
                return processed_waveforms[wave][osc][cache_loc_neg];
            }
            cache_loc_neg--;
            if (cache_loc_neg < 0) {
                cache_loc_neg += NUM_CACHED_WAVETABLES;
            }
            cache_loc_pos++;
            if (cache_loc_pos > NUM_CACHED_WAVETABLES) {
                cache_loc_pos -= NUM_CACHED_WAVETABLES;
            }
            if (processed_waveforms_num_harm[wave][osc][cache_loc_pos] == num_harm &&
                processed_waveforms_position[wave][osc][cache_loc_pos] == position &&
                processed_waveforms_mod1_amt[wave][osc][cache_loc_pos] == mod1_amt &&
                processed_waveforms_mod2_amt[wave][osc][cache_loc_pos] == mod2_amt &&
                processed_waveforms_mod1_select[wave][osc][cache_loc_pos] == mod1_select &&
                processed_waveforms_mod2_select[wave][osc][cache_loc_pos] == mod2_select &&
                processed_waveforms_wavetable_select[wave][osc][cache_loc_pos] == wavetable_select[wave][osc] &&
                processed_waveforms_wavetable_size[wave][osc][cache_loc_pos] == properties->osc_cpu) {
                use_counters[wave][osc][cache_loc_pos] = IN_USE;
                last_cache_loc[voice][wave][osc] = cache_loc_pos;
                return processed_waveforms[wave][osc][cache_loc_pos];
            }
        }
        // Miss
        *miss = true;
        int cache_loc = last_cache_loc[voice][wave][osc];
        for (int i = 0; i < (MIN_TABLE_SIZE<<properties->osc_cpu)+1; i++) {
            cross_fade_buffer[i] = processed_waveforms[wave][osc][cache_loc][i];
        }
        // Kick one out
        cache_loc = next_cache_loc[wave][osc];
        while (use_counters[wave][osc][cache_loc] > 0) {
            cache_loc++;
            cache_loc %= NUM_CACHED_WAVETABLES;
            if (cache_loc == 0) {
                break;
            }
        }
		// Set up next time
		next_cache_loc[wave][osc] = cache_loc + 1;
		next_cache_loc[wave][osc] %= NUM_CACHED_WAVETABLES;
        // If current processed waveform has changed, need a new fft
        if (current_processed_waveform_position[voice][wave][osc] != position ||
            current_processed_waveform_mod1_amt[voice][wave][osc] != mod1_amt ||
            current_processed_waveform_mod2_amt[voice][wave][osc] != mod2_amt ||
			current_processed_waveform_mod1_select[voice][wave][osc] != mod1_select ||
			current_processed_waveform_mod2_select[voice][wave][osc] != mod2_select ||
			current_processed_waveform_wavetable_select[voice][wave][osc] != wavetable_select[wave][osc] ||
            current_processed_waveform_wavetable_size[voice][wave][osc] != properties->osc_cpu) {
            
            // Look for another voice's waveform
            int waveform_voice = -1;
            for (int v = 0; v < NUM_VOICES; v++) {
                if (v == voice) {
                    continue;
                }
                if (current_processed_waveform_position[v][wave][osc] == position &&
                    current_processed_waveform_mod1_amt[v][wave][osc] == mod1_amt &&
                    current_processed_waveform_mod2_amt[v][wave][osc] == mod2_amt &&
                    current_processed_waveform_mod1_select[v][wave][osc] == mod1_select &&
                    current_processed_waveform_mod2_select[v][wave][osc] == mod2_select &&
                    current_processed_waveform_wavetable_select[v][wave][osc] == wavetable_select[wave][osc] &&
                    current_processed_waveform_wavetable_size[v][wave][osc] == properties->osc_cpu) {
                    
                    waveform_voice = v;
                    break;
                }
            }
            if (waveform_voice < 0) {
				update_current_processed_waveform(voice, wave, osc, position, mod1_select, mod2_select, mod1_amt, mod2_amt);
                JBox_FFTRealForward(9+properties->osc_cpu, current_processed_waveform[voice][wave][osc]);
                // Remove DC
                current_processed_waveform[voice][wave][osc][0] = 0.0;
                current_processed_waveform[voice][wave][osc][1] = 0.0;
            }
            else {
                // use existing waveform
                for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
                    current_processed_waveform[voice][wave][osc][i] = current_processed_waveform[waveform_voice][wave][osc][i];
                }
            }
            
            WriteDebug("Forward FFT! cache_loc = %d, osc = %d, wave = %d, num_harm = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", cache_loc, osc, wave, num_harm, position, mod1_amt, mod2_amt);
            current_processed_waveform_position[voice][wave][osc] = position;
            current_processed_waveform_mod1_amt[voice][wave][osc] = mod1_amt;
            current_processed_waveform_mod2_amt[voice][wave][osc] = mod2_amt;
			current_processed_waveform_mod1_select[voice][wave][osc] = mod1_select;
			current_processed_waveform_mod2_select[voice][wave][osc] = mod2_select;
			current_processed_waveform_wavetable_select[voice][wave][osc] = wavetable_select[wave][osc];
            current_processed_waveform_wavetable_size[voice][wave][osc] = properties->osc_cpu;
		}
        // Anti-aliasing
        int i = 0;
        for (i = 0; i < 2+2*num_harm; i++) {
            processed_waveforms[wave][osc][cache_loc][i] = current_processed_waveform[voice][wave][osc][i];
        }
        for (; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            processed_waveforms[wave][osc][cache_loc][i] = 0.0;
        }
        // Convert to time domain
        JBox_FFTRealInverse(9+properties->osc_cpu, processed_waveforms[wave][osc][cache_loc]);
        processed_waveforms[wave][osc][cache_loc][MIN_TABLE_SIZE<<properties->osc_cpu] = processed_waveforms[wave][osc][cache_loc][0];
        // Store settings for new waveform
        processed_waveforms_num_harm[wave][osc][cache_loc] = num_harm;
        processed_waveforms_position[wave][osc][cache_loc] = position;
        processed_waveforms_mod1_amt[wave][osc][cache_loc] = mod1_amt;
        processed_waveforms_mod2_amt[wave][osc][cache_loc] = mod2_amt;
		processed_waveforms_mod1_select[wave][osc][cache_loc] = mod1_select;
		processed_waveforms_mod2_select[wave][osc][cache_loc] = mod2_select;
		processed_waveforms_wavetable_select[wave][osc][cache_loc] = wavetable_select[wave][osc];
        processed_waveforms_wavetable_size[wave][osc][cache_loc] = properties->osc_cpu;
        // This waveform is the latest
        use_counters[wave][osc][cache_loc] = IN_USE;
        last_cache_loc[voice][wave][osc] = cache_loc;
        WriteDebug("Cache miss! cache_loc = %d, osc = %d, wave = %d, num_harm = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", cache_loc, osc, wave, num_harm, position, mod1_amt, mod2_amt);
        return processed_waveforms[wave][osc][cache_loc];
    }
       
    inline bool load_waveforms(int voice, int *densities, float4x32 *frequencies, bool wave_used_by_osc[NUM_WAVES][NUM_OSCILLATORS], int positions[NUM_WAVES][NUM_OSCILLATORS],
                               int mod1_selects[NUM_WAVES][NUM_OSCILLATORS], int mod2_selects[NUM_WAVES][NUM_OSCILLATORS],
                               int mod1_amts[NUM_WAVES][NUM_OSCILLATORS], int mod2_amts[NUM_WAVES][NUM_OSCILLATORS]) {
        bool cross_fade = false;
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            int max_num_harm = 0;
            int num_harm[UNISON_DENSITY_MAX];
            for (int uni = 0; uni < densities[osc]; uni++) {
                num_harm[uni] = 1 + (int)((0.5f - frequencies[uni][osc])/frequencies[uni][osc]);
                if (frequencies[uni][osc] > 0.5f) {
                    num_harm[uni] = 0;
                }
                else if (num_harm[uni] > (MIN_TABLE_SIZE<<properties->osc_cpu)/2-1) {
                    num_harm[uni] = (MIN_TABLE_SIZE<<properties->osc_cpu)/2-1;
                }
                if (num_harm[uni] > max_num_harm) {
                    max_num_harm = num_harm[uni];
                }
                //WriteDebug("osc: %d uni: %d, num harm: %d, max num harm: %d, frequency: %f\n", osc, uni, num_harm[uni], max_num_harm, frequencies[uni][wave][osc]);
            }
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave_used_by_osc[wave][osc]) {
                    bool miss = false;
                    TJBox_Float32 *cross_fade_buffer = processed_waveform_cross_fade_buffers[voice][wave][osc];
                    TJBox_Float32 *processed_waveform_buffer;
                    // use max_num_harm always for CPU savings
                    processed_waveform_buffer = lookup_processed_waveform(&miss, cross_fade_buffer, voice, wave, osc, max_num_harm, positions[wave][osc],
                                                                          mod1_selects[wave][osc], mod2_selects[wave][osc],
                                                                          mod1_amts[wave][osc], mod2_amts[wave][osc]);
                    if (miss) {
                        // need to use buffer in case current waveform is replaced
                        processed_waveform_pointers_prev[voice][wave][osc] = cross_fade_buffer;
                        cross_fade = true;
                    }
                    else if (processed_waveform_buffer != processed_waveform_pointers[voice][wave][osc]) {
                        // cache hit but different waveform
                        processed_waveform_pointers_prev[voice][wave][osc] = processed_waveform_pointers[voice][wave][osc];
                        cross_fade = true;
                    }
                    else {
                        // same waveform
                        processed_waveform_pointers_prev[voice][wave][osc] = processed_waveform_pointers[voice][wave][osc];
                    }
                    processed_waveform_pointers[voice][wave][osc] = processed_waveform_buffer;
                }
            }
        }
        return cross_fade;
    }
    
    inline void waveforms_tick_no_incr(bool wave_used_at_all[NUM_WAVES], bool wave_used_by_osc[NUM_WAVES][NUM_OSCILLATORS], int voice, float4x32 output[NUM_WAVES][2], float4x32 *x, float4x32 fm_phase, int max_unison_density, float4x32 *spread_left_mult, float4x32 *spread_right_mult) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<properties->osc_cpu);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        for (int uni = 0; uni < max_unison_density; uni++) {
            float4x32 x_fm = x[uni] + sixtyfours + fm_phase;
            int4x32 x_fm_int = __builtin_convertvector(x_fm, int4x32);
            x_fm -= __builtin_convertvector(x_fm_int, float4x32);
            float4x32 index = x_fm*table_size_vec;
            int4x32 index_int = __builtin_convertvector(index, int4x32);
            int4x32 index_int_plus_one = index_int + ones_int;
            float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
            float4x32 sample_0[NUM_WAVES];
            float4x32 sample_1[NUM_WAVES];
            float4x32 sample[NUM_WAVES];
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave_used_at_all[wave]) {
                    sample_0[wave] = zeros;
                    sample_1[wave] = zeros;
                    for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
                        if (wave_used_by_osc[wave][osc]) {
                            sample_0[wave][osc] = processed_waveform_pointers[voice][wave][osc][index_int[osc]];
                            sample_1[wave][osc] = processed_waveform_pointers[voice][wave][osc][index_int_plus_one[osc]];
                        }
                    }
                    sample[wave] = (ones_float - frac)*sample_0[wave] + frac*sample_1[wave];
                    output[wave][0] += spread_left_mult[uni]*sample[wave];
                    output[wave][1] += spread_right_mult[uni]*sample[wave];
                }
            }
        }
    }
    
    inline void waveforms_tick(bool wave_used_at_all[NUM_WAVES], bool wave_used_by_osc[NUM_WAVES][NUM_OSCILLATORS], int voice, float4x32 output[NUM_WAVES][2], float4x32 *x, float4x32 fm_phase, float4x32 *frequencies, float4x32 *frequencies_filtered, int max_unison_density, float4x32 *spread_left_mult, float4x32 *spread_right_mult) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<properties->osc_cpu);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        for (int uni = 0; uni < max_unison_density; uni++) {
            float4x32 x_fm = x[uni] + sixtyfours + fm_phase;
            int4x32 x_fm_int = __builtin_convertvector(x_fm, int4x32);
            x_fm -= __builtin_convertvector(x_fm_int, float4x32);
            float4x32 index = x_fm*table_size_vec;
            int4x32 index_int = __builtin_convertvector(index, int4x32);
            int4x32 index_int_plus_one = index_int + ones_int;
            float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
            float4x32 sample_0[NUM_WAVES];
            float4x32 sample_1[NUM_WAVES];
            float4x32 sample[NUM_WAVES];
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave_used_at_all[wave]) {
                    sample_0[wave] = zeros;
                    sample_1[wave] = zeros;
                    for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
                        if (wave_used_by_osc[wave][osc]) {
                            sample_0[wave][osc] = processed_waveform_pointers[voice][wave][osc][index_int[osc]];
                            sample_1[wave][osc] = processed_waveform_pointers[voice][wave][osc][index_int_plus_one[osc]];
                        }
                    }
                    sample[wave] = (ones_float - frac)*sample_0[wave] + frac*sample_1[wave];
                    output[wave][0] += spread_left_mult[uni]*sample[wave];
                    output[wave][1] += spread_right_mult[uni]*sample[wave];
                }
            }
            frequencies_filtered[uni] = iir_old_vec*frequencies_filtered[uni] + iir_new_vec*frequencies[uni];
            x[uni] += frequencies_filtered[uni];
            int4x32 x_int = __builtin_convertvector(x[uni], int4x32);
            x[uni] -= __builtin_convertvector(x_int, float4x32);
        }
    }
    
    inline void waveforms_prev_tick(bool wave_used_at_all[NUM_WAVES], bool wave_used_by_osc[NUM_WAVES][NUM_OSCILLATORS], int voice, float4x32 output[NUM_WAVES][2], float4x32 *x, float4x32 fm_phase, float4x32 *frequencies, float4x32 *frequencies_filtered, int max_unison_density, float4x32 *spread_left_mult, float4x32 *spread_right_mult) {
        TJBox_Float32 table_size = (TJBox_Float32)(MIN_TABLE_SIZE<<properties->osc_cpu);
        const float4x32 table_size_vec = {table_size, table_size, table_size, table_size};
        const float4x32 ones_float = {1.0f, 1.0f, 1.0f, 1.0f};
        const int4x32 ones_int = {1, 1, 1, 1};
        for (int uni = 0; uni < max_unison_density; uni++) {
            float4x32 x_fm = x[uni] + sixtyfours + fm_phase;
            int4x32 x_fm_int = __builtin_convertvector(x_fm, int4x32);
            x_fm -= __builtin_convertvector(x_fm_int, float4x32);
            float4x32 index = x_fm*table_size_vec;
            int4x32 index_int = __builtin_convertvector(index, int4x32);
            int4x32 index_int_plus_one = index_int + ones_int;
            float4x32 frac = index - __builtin_convertvector(index_int, float4x32);
            float4x32 sample_0[NUM_WAVES];
            float4x32 sample_1[NUM_WAVES];
            float4x32 sample[NUM_WAVES];
            for (int wave = 0; wave < NUM_WAVES; wave++) {
                if (wave_used_at_all[wave]) {
                    sample_0[wave] = zeros;
                    sample_1[wave] = zeros;
                    for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
                        if (wave_used_by_osc[wave][osc]) {
                            sample_0[wave][osc] = processed_waveform_pointers_prev[voice][wave][osc][index_int[osc]];
                            sample_1[wave][osc] = processed_waveform_pointers_prev[voice][wave][osc][index_int_plus_one[osc]];
                        }
                    }
                    sample[wave] = (ones_float - frac)*sample_0[wave] + frac*sample_1[wave];
                    output[wave][0] += spread_left_mult[uni]*sample[wave];
                    output[wave][1] += spread_right_mult[uni]*sample[wave];
                }
            }
            frequencies_filtered[uni] = iir_old_vec*frequencies_filtered[uni] + iir_new_vec*frequencies[uni];
            x[uni] += frequencies_filtered[uni];
            int4x32 x_int = __builtin_convertvector(x[uni], int4x32);
            x[uni] -= __builtin_convertvector(x_int, float4x32);
        }
    }
    
	inline void update_current_processed_waveform(int voice, int wave, int osc, int position, int mod1, int mod2, int mod1_amt, int mod2_amt) {
		if (raw_waveforms[wave][osc]) {
            int h = 0;
            for (int i = 0; i < MAX_TABLE_SIZE; i += 4>>properties->osc_cpu) {
                current_processed_waveform[voice][wave][osc][h] = raw_waveforms[wave][osc][MAX_TABLE_SIZE*position+i];
                h++;
            }
		}
        mod(voice, wave, osc, mod1, mod1_amt);
        mod(voice, wave, osc, mod2, mod2_amt);
        WriteDebug("Current processed waveform! osc = %d, wave = %d, position = %d, mod1_amt = %d, mod2_amt = %d\n", osc, wave, position, mod1_amt, mod2_amt);
    }
    
    inline void mod(int voice, int wave, int osc, int mod, int mod_amt) {
        if (mod == MOD_SELECT_OFF) {
        }
        else if (mod == MOD_SELECT_PD) {
            mod_pd(current_processed_waveform[voice][wave][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
        else if (mod == MOD_SELECT_HARD_SYNC) {
            mod_hard_sync(current_processed_waveform[voice][wave][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
        else if (mod == MOD_SELECT_SOFT_SYNC) {
            mod_soft_sync(current_processed_waveform[voice][wave][osc], (TJBox_Float32)mod_amt/MOD_AMT_MAX);
        }
    }
    
    inline void mod_pd(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount = 0.1f + 0.8f*amount;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.0;
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            int loc_int_0 = (int)location;
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1 = loc_int_0 + 1;
            if (loc_int_0 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_0 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            if (loc_int_1 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_1 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            TJBox_Float32 offset = 0.0;
            if (i < amount*(MIN_TABLE_SIZE<<properties->osc_cpu)) {
                offset = 0.5f/amount;
            }
            else {
                offset = 0.5f/(1.0f-amount);
            }
            location += offset;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            waveform[i] = output[i];
        }
    }
    
    inline void mod_hard_sync(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount *= 8;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.0;
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            int loc_int_0 = (int)location;
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1 = loc_int_0 + 1;
            //loc_int_0 %= MIN_TABLE_SIZE<<properties->osc_cpu;
            //loc_int_1 %= MIN_TABLE_SIZE<<properties->osc_cpu;
            while (loc_int_0 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_0 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            while (loc_int_1 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_1 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            location += amount;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            waveform[i] = output[i];
        }
    }
    
    inline void mod_soft_sync(TJBox_Float32 *waveform, TJBox_Float32 amount) {
        amount *= 8;
        TJBox_Float32 output[MAX_TABLE_SIZE];
        TJBox_Float32 location = 0.5f*(MIN_TABLE_SIZE<<properties->osc_cpu) - 0.5f*amount*(MIN_TABLE_SIZE<<properties->osc_cpu);
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            int loc_int_0 = (int)location;
            if (location < 0) {
                loc_int_0 -= 1;
            }
            TJBox_Float32 frac = location - loc_int_0;
            int loc_int_1;
            if (loc_int_0 >= (MIN_TABLE_SIZE<<properties->osc_cpu)) {
                loc_int_0 = (MIN_TABLE_SIZE<<properties->osc_cpu) - 1 - loc_int_0;
                loc_int_1 = loc_int_0 - 1;
            }
            else {
                loc_int_1 = loc_int_0 + 1;
            }
            //loc_int_0 %= MIN_TABLE_SIZE<<properties->osc_cpu;
            //loc_int_1 %= MIN_TABLE_SIZE<<properties->osc_cpu;
            while (loc_int_0 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_0 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            while (loc_int_1 >= MIN_TABLE_SIZE<<properties->osc_cpu) {
                loc_int_1 -= MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            while (loc_int_0 < 0) {
                loc_int_0 += MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            while (loc_int_1 < 0) {
                loc_int_1 += MIN_TABLE_SIZE<<properties->osc_cpu;
            }
            output[i] = (1 - frac)*waveform[loc_int_0] +  frac*waveform[loc_int_1];
            location += amount;
        }
        for (int i = 0; i < MIN_TABLE_SIZE<<properties->osc_cpu; i++) {
            waveform[i] = output[i];
        }
    }
};
