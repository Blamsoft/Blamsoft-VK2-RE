#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "simd.h"
#include "properties.h"
#include "dsp.h"
#include "lfos.h"
#include "debug.h"
#include "routing.h"
#include "simd.h"
#include "sin.h"
#include "circular.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "circular_mono.h"
#include "delay.h"

#define my_fabs(a) (((a) < 0) ? -(a) : (a)) 

static inline TJBox_Float32 delay_time(TJBox_Float32 tempo, int setting) {
	TJBox_Float32 freq = tempo/60/4;
	switch (setting) {
		case FX_DELAY_TIME_4_4 :
			freq /= 4.0f/4;
			break;
		case FX_DELAY_TIME_3_4 :
			freq /= 3.0f/4;
			break;
		case FX_DELAY_TIME_1_2 :
			freq /= 1.0f/2;
			break;
		case FX_DELAY_TIME_3_8 :
			freq /= 3.0f/8;
			break;
		case FX_DELAY_TIME_1_4 :
			freq /= 1.0f/4;
			break;
		case FX_DELAY_TIME_3_16 :
			freq /= 3.0f/16;	
			break;
		case FX_DELAY_TIME_1_4T :
			freq /= 1.0f/6;	
			break;
		case FX_DELAY_TIME_1_8 :
			freq /= 1.0f/8;	
			break;
        case FX_DELAY_TIME_3_32 :
            freq /= 3.0f/32;
            break;
		case FX_DELAY_TIME_1_8T :
			freq /= 1.0f/12;	
			break;
		case FX_DELAY_TIME_1_16 :
			freq /= 1.0f/16;	
			break;
		case FX_DELAY_TIME_1_16T :
			freq /= 1.0f/24;	
			break;
		case FX_DELAY_TIME_1_32 :
			freq /= 1.0f/32;	
			break;
		case FX_DELAY_TIME_1_64 :
			freq /= 1.0f/64;	
			break;
		case FX_DELAY_TIME_1_128 :
			freq /= 1.0f/128;	
			break;
        case FX_DELAY_TIME_12_5_MS :
            freq = 1.0f/0.0125f;
            break;
        case FX_DELAY_TIME_8_0_MS :
            freq = 1.0f/0.0080f;
            break;
	}
	return 1.0f/freq;
}

delay_t::delay_t(data_t const *const properties_init) : properties(properties_init) {
    lfo_x = 0.0;
    delay_enable_prev = false;
	delay_line_l = new circular_buffer_mono_t(true);
	delay_line_r = new circular_buffer_mono_t(true);
	vcf_hp = new vcf_t();
	vcf_lp = new vcf_t();
    l_delay_time_filtered = -1.0;
    r_delay_time_filtered = -1.0;
    filt_frequency = 0.0;
    delay_mod_amt_filtered_prev = 0.0;
    delay_fb_tone_value_prev = 0.0;
    delay_feedback_value_filtered = 0.0;
	delay_mix_value_filtered = 0.0;
    update_counter = 0;
    l_rev_delay_offset = 0.0;
    r_rev_delay_offset = 0.0;
    l_rev_delay_offset_cf = 0.0;
    r_rev_delay_offset_cf = 0.0;
    l_rev_crossfade_counter = 0.0;
    r_rev_crossfade_counter = 0.0;
    rev_time_match = false;
    // Oversampling
    in_samples = new circular_buffer_t();
    up_samples = new circular_buffer_t();
    dist_samples = new circular_buffer_t();
    out_samples = new circular_buffer_t();
    oversampler = new oversample_t();
}

void delay_t::reset(void) {
	delay_line_l->clear();
	delay_line_r->clear();
    l_rev_delay_offset = 0.0;
    r_rev_delay_offset = 0.0;
    l_rev_delay_offset_cf = 0.0;
    r_rev_delay_offset_cf = 0.0;
    l_rev_crossfade_counter = 0.0;
    r_rev_crossfade_counter = 0.0;
}

float4x32 delay_t::tick(int enable, float4x32 samples) {
	if (enable && !delay_enable_prev) {
		delay_line_l->clear();
		delay_line_r->clear();
	}
	delay_enable_prev = enable != 0;
	if (enable) {
		if (update_counter == 0) {
			update_counter = DELAY_UPDATE_DIVIDER;
			update_counter--;

			// Times
			new_l_delay_time = delay_time(properties->tempo, properties->fx_delay_time);
            //new_l_delay_time *= fastpow2((127.0f/24)*routing->destination_delay_l_time_value(routing->cur_voice));
            
			new_r_delay_time = delay_time(properties->tempo, properties->fx_delay_time);
            //new_r_delay_time *= fastpow2((127.0f/24)*routing->destination_delay_r_time_value(routing->cur_voice));
		
			// Feedback
            delay_feedback_value = properties->fx_delay_feedback_value; // + 100*routing->destination_delay_feedback_value(velocity, random, note_number, voice);
			if (delay_feedback_value < 0) {
				delay_feedback_value = 0;
			}
			else if (delay_feedback_value > 95) {
				delay_feedback_value = 95;
			}

			// Width
            delay_width_value = properties->fx_delay_mode;
            if (properties->fx_delay_mode == 0.0) {
                delay_width_value = 1.0f;
            }
            
            // Tone
            delay_fb_tone_value = properties->fx_delay_tone_value; // + 100*routing->destination_delay_fb_tone_value(velocity, random, note_number, voice);
			
			// Pan
            delay_fb_pan_value = 0.0; //0.2f*properties->delay_fb_pan_value + routing->destination_delay_fb_pan_value(velocity, random, note_number, voice);
			if (delay_fb_pan_value < -1.0f) {
				delay_fb_pan_value = -1.0f;
			}
			else if (delay_fb_pan_value > 1.0f) {
				delay_fb_pan_value = 1.0f;
			}

			// Mix
            delay_mix_value = properties->fx_delay_mix_filtered; // + routing->destination_delay_mix_value(velocity, random, note_number, voice);
			if (delay_mix_value < 0.0) {
				delay_mix_value = 0.0;
			}
			else if (delay_mix_value > 1.0f) {
				delay_mix_value = 1.0f;
			}

			iir_new = 0.01f;
			iir_old = 1.0f - iir_new;
			iir_new_time = 0.001f;
			iir_old_time = 1.0f - iir_new_time;
		}
		else {
			update_counter--;
		}

        // time not set yet
        if (l_delay_time_filtered == -1.0f) {
            l_delay_time_filtered = delay_time(properties->tempo, properties->fx_delay_time);
        }
        if (r_delay_time_filtered == -1.0f) {
            r_delay_time_filtered = delay_time(properties->tempo, properties->fx_delay_time);
        }
        
        // filtering
        l_delay_time_filtered = iir_old_time*l_delay_time_filtered + iir_new_time*new_l_delay_time;
        r_delay_time_filtered = iir_old_time*r_delay_time_filtered + iir_new_time*new_r_delay_time;
        delay_feedback_value_filtered = iir_old*delay_feedback_value_filtered + iir_new*delay_feedback_value;
		delay_mix_value_filtered = iir_old*delay_mix_value_filtered + iir_new*delay_mix_value;
        
		// effect
		TJBox_Float32 l_delay_samples = l_delay_time_filtered*INTERNAL_SAMPLE_RATE;
		TJBox_Float32 r_delay_samples = r_delay_time_filtered*INTERNAL_SAMPLE_RATE;
		TJBox_Float32 delay_l;
		TJBox_Float32 delay_r;
		if (properties->fx_delay_mod_amount_filtered > 0) {
			TJBox_Float32 samples_mod = 0.75f*0.01f*properties->fx_delay_mod_amount_filtered*INTERNAL_SAMPLE_RATE;
			lfo_x += properties->fx_delay_mod_rate_value/INTERNAL_SAMPLE_RATE;
			lfo_x -= (int)lfo_x;
			delay_l = l_delay_samples + sin_lookup(0.00f + lfo_x)*samples_mod;
			delay_r = r_delay_samples + sin_lookup(0.25f + lfo_x)*samples_mod;
		}
		else {
			delay_l = l_delay_samples;
			delay_r = r_delay_samples;
		}
		TJBox_Float32 l_delayed = 0.0;
		TJBox_Float32 r_delayed = 0.0;
        if (properties->fx_delay_mode == 0.0) { // Normal
			l_delayed = delay_line_l->delayed(delay_l);
			r_delayed = delay_line_r->delayed(delay_r);
		}
        else { // Ping Pong
			l_delayed = delay_line_l->delayed(delay_l);
			r_delayed = delay_line_r->delayed(delay_l+delay_r);
		}
		TJBox_Float32 l_mult;
		TJBox_Float32 r_mult;
		if (delay_fb_pan_value > 0.0) {
			l_mult = 1.0f - delay_fb_pan_value;
			r_mult = 1.0f;
		}
		else {
			l_mult = 1.0f;
			r_mult = 1.0f + delay_fb_pan_value;
		}
		TJBox_Float32 l_delayed_fb;
		TJBox_Float32 r_delayed_fb;
        if (properties->fx_delay_mode == 0.0) { // Normal
			l_delayed_fb = delay_line_l->delayed(l_delay_samples);
			r_delayed_fb = delay_line_r->delayed(r_delay_samples);
		}
        else { // Ping Pong
            l_delayed_fb = delay_line_l->delayed(l_delay_samples+r_delay_samples);
            r_delayed_fb = delay_line_r->delayed(r_delay_samples+r_delay_samples);
        }
        
        // Drive
        float4x32 samples_driven = zeros;
        int oversample_factor = 1<<properties->drive_cpu;
        if (oversample_factor == 1) {
            float4x32 output_up = samples;
            
            if (properties->fx_delay_drive_filtered > 0) {
                TJBox_Float32 sc_drive = 30.0f*0.6f*properties->fx_delay_drive_filtered;
                float4x32 sc_drive_vec = {sc_drive, sc_drive, 0.0, 0.0};
                TJBox_Float32 sc_undo = 0.25f*sc_drive;
                float4x32 sc_undo_vec = {sc_undo, sc_undo, 0.0, 0.0};
                output_up = soft_clip((ones + sc_drive_vec)*output_up)/(ones + sc_undo_vec);
            }
            
            samples_driven = output_up;
        }
        else {
            in_samples->pushSample(samples);
            oversampler->upsample(in_samples, up_samples, oversample_factor);
            while (up_samples->offset() > 0) {
                float4x32 output_up = up_samples->popSample();

                if (properties->fx_delay_drive_filtered > 0) {
                    TJBox_Float32 sc_drive = 30.0f*0.6f*properties->fx_delay_drive_filtered;
                    float4x32 sc_drive_vec = {sc_drive, sc_drive, 0.0, 0.0};
                    TJBox_Float32 sc_undo = 0.25f*sc_drive;
                    float4x32 sc_undo_vec = {sc_undo, sc_undo, 0.0, 0.0};
                    output_up = soft_clip((ones + sc_drive_vec)*output_up)/(ones + sc_undo_vec);
                }
                
                dist_samples->pushSample(output_up);
            }
            oversampler->downsample(dist_samples, out_samples, oversample_factor);
            samples_driven = out_samples->popSample();
        }
        
        l_delayed_fb = l_mult*samples_driven[0] + l_mult*0.01f*delay_feedback_value_filtered*l_delayed_fb;
		r_delayed_fb = r_mult*samples_driven[1] + r_mult*0.01f*delay_feedback_value_filtered*r_delayed_fb;
        // Tone
		if (delay_fb_tone_value > KNOB_AT_ZERO) {
			if (delay_fb_tone_value != delay_fb_tone_value_prev) {
				filt_frequency = 2*powf(10, 1 + 3*0.15f*0.05f*delay_fb_tone_value);
				if (filt_frequency > 20e3) {
					filt_frequency = 20e3;
				}
				delay_fb_tone_value_prev = delay_fb_tone_value;
			}
            float4x32 delayed_fb_vec = {l_delayed_fb, r_delayed_fb, 0.0, 0.0};
			delayed_fb_vec = vcf_hp->hp_1(INTERNAL_SAMPLE_RATE, filt_frequency, delayed_fb_vec);
            l_delayed_fb = delayed_fb_vec[0];
            r_delayed_fb = delayed_fb_vec[1];
		}
		else if (delay_fb_tone_value < -KNOB_AT_ZERO) {
			if (delay_fb_tone_value != delay_fb_tone_value_prev) {
				filt_frequency = 2*powf(10, 1 + 3*(1.0f + 0.1f*0.05f*delay_fb_tone_value));
				delay_fb_tone_value_prev = delay_fb_tone_value;
			}
            float4x32 delayed_fb_vec = {l_delayed_fb, r_delayed_fb, 0.0, 0.0};
			delayed_fb_vec = vcf_lp->lp_1(INTERNAL_SAMPLE_RATE, filt_frequency, delayed_fb_vec);
            l_delayed_fb = delayed_fb_vec[0];
            r_delayed_fb = delayed_fb_vec[1];
		}
        delay_line_l->pushSample(l_delayed_fb);
		delay_line_r->pushSample(r_delayed_fb);
		delay_line_l->popSample();
		delay_line_r->popSample();
        TJBox_Float32 delay_out_l = (0.5f - 0.5f*delay_width_value)*r_delayed + (0.5f + 0.5f*delay_width_value)*l_delayed;
		TJBox_Float32 delay_out_r = (0.5f - 0.5f*delay_width_value)*l_delayed + (0.5f + 0.5f*delay_width_value)*r_delayed;
		samples[0] = delay_mix_value_filtered*delay_out_l + (1 - delay_mix_value_filtered)*samples[0];
		samples[1] = delay_mix_value_filtered*delay_out_r + (1 - delay_mix_value_filtered)*samples[1];
	}
    return samples;
}

float4x32 delay_t::soft_clip(float4x32 input) {
    float4x32 output = input;
    for (int i = 0; i < 2; i++) {
        if (output[i] > 1.0f) {
            output[i] = 2.0f/3.0f;
        }
        else if (output[i] < -1.0f) {
            output[i] = -2.0f/3.0f;
        }
        else {
            output[i] = (output[i] - output[i]*output[i]*output[i]/3.0f);
        }
    }
    return output;
}
