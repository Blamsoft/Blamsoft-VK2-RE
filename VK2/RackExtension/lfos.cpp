#include <cmath>
#include <stdlib.h>
#include "JukeboxTypes.h"
#include "debug.h"
#include "dsp.h"
#include "complex.h"
#include "properties.h"
#include "outputs.h"
#include "simd.h"
#include "sine.h"
#include "lfos.h"
#include "routing.h"

// --- Public ---
lfos_t::lfos_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
    sine = new sine_t();
    my_rand = new my_rand_t();
    raw_waveforms = NULL;
    lfo_1_sample = 0.0f;
    lfo_2_sample = 0.0f;
    lfo_1_calculated = false;
    lfo_2_calculated = false;
	update_counter = 0;
    reset();
    for (int lfo_num = 0; lfo_num < NUM_LFOS; lfo_num++) {
        lag[lfo_num] = new lag_t();
        sh_trig[lfo_num] = true;
        sync_prev[lfo_num] = 0.0;
        freq[lfo_num] = 0.0;
    }
    if (outputs) {
    }
}

void lfos_t::waveform_sample(TJBox_Float32 waveform[NUM_LFOS][NUM_LFO_WAVES], int lfo_num) {
    switch (lfo_num) {
        case 0:
            if (!lfo_1_calculated) {
                waveform_sample_calc(waveform, 0);
                lfo_1_calculated = true;
            }
            break;
        case 1:
            if (!lfo_2_calculated) {
                waveform_sample_calc(waveform, 1);
                lfo_2_calculated = true;
            }
            break;
    }
}

inline TJBox_Float32 lfos_t::triangle_sample(TJBox_Float32 x) {
    TJBox_Float32 waveform = 0.0;
    if (x < 0.25f) {
        // going up
        TJBox_Float32 t = x/0.25f;
        waveform = t;
    }
    else if (x < 0.5) {
        // going down
        TJBox_Float32 t = (x - 0.25f)/0.25f;
        waveform = 1.0f - t;
    }
    else if (x < 0.75f) {
        // going down
        TJBox_Float32 t = (x - 0.5f)/0.25f;
        waveform = -t;
    }
    else {
        // going up
        TJBox_Float32 t = (x - 0.75f)/0.25f;
        waveform = -1.0f + t;
    }
    return waveform;
}

inline TJBox_Float32 lfos_t::sawtooth_sample(TJBox_Float32 x) {
    TJBox_Float32 waveform = 2.0f*(1.0f - x) - 1.0f;
    return waveform;
}

inline TJBox_Float32 lfos_t::ramp_sample(TJBox_Float32 x) {
    TJBox_Float32 waveform = 2.0f*x - 1.0f;
    return waveform;
}

inline TJBox_Float32 lfos_t::pwm_sample(TJBox_Float32 duty, TJBox_Float32 x) {
    if (x < duty) {
        return 1.0f;
    }
    else {
        return -1.0f;
    }
}

inline TJBox_Float32 lfos_t::sh_sample(void) {
    return -1.0f + 2.0f*my_rand->tick();
}

inline void lfos_t::waveform_sample_calc(TJBox_Float32 waveform[NUM_LFOS][NUM_LFO_WAVES], int lfo_num) {
    waveform[lfo_num][LFO_SINE_WAVE] = sine->sample(0.0f, my_x[lfo_num]);
    waveform[lfo_num][LFO_TRI_WAVE] = triangle_sample(my_x[lfo_num]);
    waveform[lfo_num][LFO_SAW_WAVE] = sawtooth_sample(my_x[lfo_num]);
    waveform[lfo_num][LFO_RAMP_WAVE] = ramp_sample(my_x[lfo_num]);
    waveform[lfo_num][LFO_SQUARE_WAVE] = pwm_sample(0.5f, my_x[lfo_num]);
    if (sh_trig[lfo_num]) {
        waveform[lfo_num][LFO_SH_WAVE] = sh_sample();
        sh_trig[lfo_num] = false;
    }
    waveform[lfo_num][LFO_SH_SMOOTH_WAVE] = lag[lfo_num]->tick(INTERNAL_SAMPLE_RATE, 1, 0.25f/freq[lfo_num]/LFO_UPDATE_DIVIDER, waveform[lfo_num][LFO_SH_WAVE]);
    // flash LFO lamp
    int led = (int)(10*(waveform[lfo_num][LFO_TRI_WAVE] + 1.0)/2.0 + 0.99);
    if (led > 10) {
        led = 10;
    }
    if (freq[lfo_num] > 11.0f) {
        led = (int)(2 + 8*freq[lfo_num]/200.0f + 0.99);;
    }
    if (lfo_num == 0) {
        outputs->lfo1_lamp = led;
    }
    else {
        outputs->lfo2_lamp = led;
    }
}

void lfos_t::waveform_tick(void) {
	if (update_counter == 0) {
		update_counter = LFO_UPDATE_DIVIDER;
		update_counter--;
        
        // slow rate
	}
	else {
		update_counter--;
		return;
	}
    for (int lfo_num = 0; lfo_num < 2; lfo_num++) {
        freq[lfo_num] = 0.0;
        bool synced = false;
        int synced_setting = 0;
        switch (lfo_num) {
            case 0:
                if (properties->lfo1_mode == LFO1_MODE_SYNC) {
                    synced = true;
                    synced_setting = properties->lfo1_sync_time;
                }
                else {
                    freq[lfo_num] = properties->lfo1_rate_value;
                }
                break;
            case 1:
                if (properties->lfo2_mode == LFO2_MODE_SYNC) {
                    synced = true;
                    synced_setting = properties->lfo2_sync_time;
                }
                else {
                    freq[lfo_num] = properties->lfo2_rate_value;
                }
                break;
        }
        if (synced) {
            freq[lfo_num] = properties->tempo/60/4;
            switch (synced_setting) {
                case LFO1_SYNC_TIME_32_4 :
                    freq[lfo_num] /= 32.0f/4;
                    break;
                case LFO1_SYNC_TIME_16_4 :
                    freq[lfo_num] /= 16.0f/4;
                    break;
                case LFO1_SYNC_TIME_12_4 :
                    freq[lfo_num] /= 12.0f/4;
                    break;
                case LFO1_SYNC_TIME_8_4 :
                    freq[lfo_num] /= 8.0f/4;
                    break;
                case LFO1_SYNC_TIME_7_4 :
                    freq[lfo_num] /= 7.0f/4;
                    break;
                case LFO1_SYNC_TIME_3_2 :
                    freq[lfo_num] /= 3.0f/2;
                    break;
                case LFO1_SYNC_TIME_5_4 :
                    freq[lfo_num] /= 5.0f/4;
                    break;
                case LFO1_SYNC_TIME_4_4 :
                    freq[lfo_num] /= 4.0f/4;
                    break;
                case LFO1_SYNC_TIME_3_4 :
                    freq[lfo_num] /= 3.0f/4;
                    break;
                case LFO1_SYNC_TIME_1_2 :
                    freq[lfo_num] /= 1.0f/2;
                    break;
                case LFO1_SYNC_TIME_3_8 :
                    freq[lfo_num] /= 3.0f/8;
                    break;
                case LFO1_SYNC_TIME_1_4 :
                    freq[lfo_num] /= 1.0f/4;
                    break;
                case LFO1_SYNC_TIME_3_16 :
                    freq[lfo_num] /= 3.0f/16;
                    break;
                case LFO1_SYNC_TIME_1_4T :
                    freq[lfo_num] /= 1.0f/6;
                    break;
                case LFO1_SYNC_TIME_1_8 :
                    freq[lfo_num] /= 1.0f/8;
                    break;
                case LFO1_SYNC_TIME_3_32 :
                    freq[lfo_num] /= 3.0f/32;
                    break;
                case LFO1_SYNC_TIME_1_8T :
                    freq[lfo_num] /= 1.0f/12;
                    break;
                case LFO1_SYNC_TIME_1_16 :
                    freq[lfo_num] /= 1.0f/16;
                    break;
                case LFO1_SYNC_TIME_1_16T :
                    freq[lfo_num] /= 1.0f/24;
                    break;
                case LFO1_SYNC_TIME_1_32 :
                    freq[lfo_num] /= 1.0f/32;
                    break;
                case LFO1_SYNC_TIME_1_64 :
                    freq[lfo_num] /= 1.0f/64;
                    break;
                case LFO1_SYNC_TIME_1_128 :
                    freq[lfo_num] /= 1.0f/128;
                    break;
            }
        }
        if (synced) {
            TJBox_Float32 beat = properties->play_pos/4/240/16;
            TJBox_Float32 divider = properties->tempo/60/freq[lfo_num];
            TJBox_Float32 sync_new = fmodf(beat, divider);
            if (sync_new != sync_prev[lfo_num]) {
                my_x[lfo_num] = sync_new/divider;
            }
            else {
                my_x[lfo_num] += LFO_UPDATE_DIVIDER*freq[lfo_num]/INTERNAL_SAMPLE_RATE;
            }
            if (sync_new < sync_prev[lfo_num]) {
                sh_trig[lfo_num] = true;
            }
            sync_prev[lfo_num] = sync_new;
            switch (lfo_num) {
                case 0:
                    lfo_1_calculated = false;
                    break;
                case 1:
                    lfo_2_calculated = false;
                    break;
            }
        }
        else {
            if (my_x[lfo_num] <= 1.0f) {
                my_x[lfo_num] += LFO_UPDATE_DIVIDER*freq[lfo_num]/INTERNAL_SAMPLE_RATE;
            }
            switch (lfo_num) {
                case 0:
                    if (my_x[lfo_num] > 1.0f && properties->lfo1_mode != LFO1_MODE_ONE_SHOT) {
                        my_x[lfo_num] -= 1.0f;
                        sh_trig[lfo_num] = true;
                    }
                    lfo_1_calculated = false;
                    break;
                case 1:
                    if (my_x[lfo_num] > 1.0f && properties->lfo2_mode != LFO2_MODE_ONE_SHOT) {
                        my_x[lfo_num] -= 1.0f;
                        sh_trig[lfo_num] = true;
                    }
                    lfo_2_calculated = false;
                    break;
            }
        }
    }
}

void lfos_t::key_reset(void) {
	if (properties->lfo1_mode == LFO1_MODE_RESET || properties->lfo1_mode == LFO1_MODE_ONE_SHOT) {
		my_x[0] = 0.0;
        sh_trig[0] = true;
	}
	if (properties->lfo2_mode == LFO2_MODE_RESET || properties->lfo2_mode == LFO2_MODE_ONE_SHOT) {
		my_x[1] = 0.0;
        sh_trig[1] = true;
	}
}

void lfos_t::reset(void) {
    my_rand->reset();
    my_x[0] = 0.0;
    my_x[1] = 0.0;
	update_counter = 0;
}
