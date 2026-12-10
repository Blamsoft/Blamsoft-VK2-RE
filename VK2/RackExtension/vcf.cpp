#include <cmath>
#include <stdlib.h>
#include <string.h>
#include "JukeboxTypes.h"
#include "properties.h"
#include "debug.h"
#include "simd.h"
#include "circular.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "dsp.h"

vcf_t::vcf_t(void) : k(0.0), alpha_4_f1(0.0), alpha_4_f2(0.0) {
    // Previous
    freq1_prev = -1;
    freq2_prev = -1;
    res_prev = -1;
    mode1_prev = -1;
    mode2_prev = -1;
    algorithm_prev = -1;
    system_sample_rate_prev = 0;
	lp_1_system_sample_rate_prev = 0;
	hp_1_system_sample_rate_prev = 0;
    // Poles
    lp_pole_simd_1 = new pirkle_pole_lp_simd_t();
	lp_pole_simd_2 = new pirkle_pole_lp_simd_t();
	lp_pole_simd_3 = new pirkle_pole_lp_simd_t();
	lp_pole_simd_4 = new pirkle_pole_lp_simd_t();
    hp_pole_simd_1 = new pirkle_pole_hp_simd_t();
    hp_pole_simd_2 = new pirkle_pole_hp_simd_t();
    svf_pole_simd_1 = new pirkle_pole_svf_simd_t();
    svf_pole_simd_2 = new pirkle_pole_svf_simd_t();
    // Combs
    fb_comb_plus = new fb_comb_plus_t();
    fb_comb_minus = new fb_comb_minus_t();
    // Resonators
    resonator_1 = new resonator_t();
    resonator_2 = new resonator_t();
    // Resonance Compensation
	float4x32 comp_vec_temp = {0.25f, 0.25f, 0.25f, 0.25f};
	comp_vec = comp_vec_temp;
    // Oversampling
    in_samples = new circular_buffer_t();
    up_samples = new circular_buffer_t();
    filt_samples = new circular_buffer_t();
    out_samples = new circular_buffer_t();
    oversampler = new oversample_t();
    resampler = new resample_t();
    // Analog
    y_a = zeros;
    y_b = zeros;
    y_c = zeros;
    y_d = zeros;
    y_d_est = zeros;
    y_a_prev  = zeros;
    y_b_prev  = zeros;
    y_c_prev  = zeros;
    y_d_prev = zeros;
    y_a_prev_prev = zeros;
    y_b_prev_prev = zeros;
    y_c_prev_prev = zeros;
    y_d_prev_prev = zeros;
    tanh_y_a = zeros;
    tanh_y_b = zeros;
    tanh_y_c = zeros;
    tanh_y_d = zeros;
}

float4x32 vcf_t::tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, int algorithm, TJBox_Float32 drive, float4x32 input_in) {
    if (mode1 != mode1_prev || mode2 != mode2_prev) {
        reset();
    }
    if ((mode1 == FILTER_TYPE_LADDER_HIGHPASS_6 || mode1 == FILTER_TYPE_LADDER_HIGHPASS_12 || mode1 == FILTER_TYPE_LADDER_HIGHPASS_18 || mode1 == FILTER_TYPE_LADDER_HIGHPASS_24 || mode1 == FILTER_TYPE_SVF_HIGHPASS_12 || mode1 == FILTER_TYPE_SK_HIGHPASS_6) && mode2 == FILTER_TYPE_LADDER_BYPASS) {
        res = 0;
    }
    int oversample_factor;
    if (algorithm == FILTERS_ALGORITHM_ULTRA) {
        oversample_factor = 4;
    }
    else if (algorithm == FILTERS_ALGORITHM_NORMAL) {
        oversample_factor = 2;
    }
    else {
        oversample_factor = 1;
    }
    float4x32 output = zeros;
    if (oversample_factor == 1) {
        float4x32 input_up = input_in;
        float4x32 output_up = zeros;
        if (mode1 == FILTER_TYPE_SVF_HIGHPASS_12 || mode1 == FILTER_TYPE_SVF_LOWPASS_12) {
            output_up = pirkle_svf_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, mode1, mode2, drive, input_up);
        }
        else if (mode1 == FILTER_TYPE_SK_HIGHPASS_6) {
            output_up = pirkle_sk_hp_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, drive, input_up);
        }
        else if (mode1 == FILTER_TYPE_SK_LOWPASS_12) {
            output_up = pirkle_sk_lp_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, drive, input_up);
        }
        else {
            output_up = pirkle_f16_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, mode1, mode2, algorithm, drive, input_up);
        }
        /*
         if (algorithm == FILTERS_ALGORITHM_NORMAL || algorithm == FILTERS_ALGORITHM_ULTRA) {
         output_up = pirkle_f16_tick_simd(oversample_factor*system_sample_rate, oversample_factor>=4, freq1, freq2, res, mode1, mode2, algorithm, input_up);
         }
         else {
         output_up = viking_moog_centered_tick_simd(oversample_factor*system_sample_rate, oversample_factor>=4, freq1, freq2, res, mode1, mode2, algorithm, input_up);
         }
         */
        output = output_up;
    }
    else {
        in_samples->pushSample(input_in);
        oversampler->upsample(in_samples, up_samples, oversample_factor);
        while (up_samples->offset() > 0) {
            float4x32 input_up = up_samples->popSample();
            float4x32 output_up = zeros;
            if (mode1 == FILTER_TYPE_SVF_HIGHPASS_12 || mode1 == FILTER_TYPE_SVF_LOWPASS_12) {
                output_up = pirkle_svf_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, mode1, mode2, drive, input_up);
            }
            else if (mode1 == FILTER_TYPE_SK_HIGHPASS_6) {
                output_up = pirkle_sk_hp_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, drive, input_up);
            }
            else if (mode1 == FILTER_TYPE_SK_LOWPASS_12) {
                output_up = pirkle_sk_lp_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, drive, input_up);
            }
            else {
                output_up = pirkle_f16_tick_simd(oversample_factor*system_sample_rate, freq1, freq2, res, comp, mode1, mode2, algorithm, drive, input_up);
            }
            /*
            if (algorithm == FILTERS_ALGORITHM_NORMAL || algorithm == FILTERS_ALGORITHM_ULTRA) {
                output_up = pirkle_f16_tick_simd(oversample_factor*system_sample_rate, oversample_factor>=4, freq1, freq2, res, mode1, mode2, algorithm, input_up);
            }
            else {
                output_up = viking_moog_centered_tick_simd(oversample_factor*system_sample_rate, oversample_factor>=4, freq1, freq2, res, mode1, mode2, algorithm, input_up);
            }
            */
            filt_samples->pushSample(output_up);
        }
        oversampler->downsample(filt_samples, out_samples, oversample_factor);
        output = out_samples->popSample();
    }
	system_sample_rate_prev = oversample_factor*system_sample_rate;
	freq1_prev = freq1;
    freq2_prev = freq2;
	res_prev = res;
    drive_prev = drive;
    mode1_prev = mode1;
    mode2_prev = mode2;
    algorithm_prev = algorithm;
	return output;
}

inline float4x32 vcf_t::viking_moog_tick_simd(int system_sample_rate, TJBox_Float32 freq, TJBox_Float32 res, int mode, float4x32 input) {
    if (res != res_prev || system_sample_rate != system_sample_rate_prev || mode != mode1_prev) {
        k = 4.4f*res;
        float4x32 k_vec_tmp = {k, k, 0.0, 0.0};
        k_vec = k_vec_tmp;
    }
    
    if (freq != freq1_prev || system_sample_rate != system_sample_rate_prev || mode != mode1_prev) {
        TJBox_Float32 g = 1.0f - exp(-2.0f*PI*freq/(1*system_sample_rate));
        float4x32 g_vec_tmp = {g, g, 0.0, 0.0};
        g_vec = g_vec_tmp;
    }
    
    float4x32 final_output = {0.0, 0.0, 0.0, 0.0};
    
    float4x32 x = input - k_vec*half*(y_d + y_d_prev);
    float4x32 tanh_x = zeros;
    tanh_x[0] = 4.0f*tanh_lookup(0.25f*x[0]);
    tanh_x[1] = 4.0f*tanh_lookup(0.25f*x[1]);
    y_a += g_vec*(tanh_x - tanh_y_a);
    tanh_y_a[0] = 4.0f*tanh_lookup(0.25f*y_a[0]);
    tanh_y_a[1] = 4.0f*tanh_lookup(0.25f*y_a[1]);
    y_b += g_vec*(tanh_y_a - tanh_y_b);
    tanh_y_b[0] = 4.0f*tanh_lookup(0.25f*y_b[0]);
    tanh_y_b[1] = 4.0f*tanh_lookup(0.25f*y_b[1]);
    y_c += g_vec*(tanh_y_b - tanh_y_c);
    tanh_y_c[0] = 4.0f*tanh_lookup(0.25f*y_c[0]);
    tanh_y_c[1] = 4.0f*tanh_lookup(0.25f*y_c[1]);
    y_d_prev = y_d;
    y_d += g_vec*(tanh_y_c - tanh_y_d);
    tanh_y_d[0] = 4.0f*tanh_lookup(0.25f*y_d[0]);
    tanh_y_d[1] = 4.0f*tanh_lookup(0.25f*y_d[1]);
    
    float4x32 scale = {1.0f, 1.0f, 1.0f, 1.0f};
    scale += k_vec*comp_vec;
    
    final_output = scale*y_d;
    
    return final_output;
}

inline float4x32 vcf_t::viking_moog_centered_tick_simd(int system_sample_rate, bool high_quality, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, int mode1, int mode2, int algorithm, float4x32 input) {
    if (high_quality) {
    }
    
    if (res != res_prev || system_sample_rate != system_sample_rate_prev || algorithm != algorithm_prev) {
        k = 4.4f*res;
        float4x32 k_vec_tmp = {k, k, k, k};
        k_vec = k_vec_tmp;
    }
    
    if (freq1 != freq1_prev || freq2 != freq2_prev || system_sample_rate != system_sample_rate_prev || algorithm != algorithm_prev) {
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        
        TJBox_Float32 omega_d_f1 = 2*PI*freq1;
        TJBox_Float32 omega_a_f1 = (2.0f/T)*tan_lookup(omega_d_f1*T/2.0f);
        TJBox_Float32 g_f1 = 1.05f*omega_a_f1*T;
        
        TJBox_Float32 omega_d_f2 = 2*PI*freq2;
        TJBox_Float32 omega_a_f2 = (2.0f/T)*tan_lookup(omega_d_f2*T/2.0f);
        TJBox_Float32 g_f2 = 1.05f*omega_a_f2*T;
        
        
        float4x32 g_vec_tmp = {g_f1, g_f1, g_f2, g_f2};
        g_vec = g_vec_tmp;
    }
    
    float4x32 final_output = {0.0, 0.0, 0.0, 0.0};
    float4x32 x = zeros;
    
    if (mode2 == FILTER_TYPE_LADDER_BYPASS) {
        while (1) {
            x = input - k_vec*half*(y_d + y_d_prev);
            float4x32 tanh_x_centered = tanh_opt(x);
            float4x32 tanh_y_a_centered = tanh_opt(half*(y_a + y_a_prev));
            float4x32 tanh_y_b_centered = tanh_opt(half*(y_b + y_b_prev));
            float4x32 tanh_y_c_centered = tanh_opt(half*(y_c + y_c_prev));
            float4x32 tanh_y_d_centered = tanh_opt(half*(y_d + y_d_prev));
            
            float4x32 error_common1 = y_d_prev - y_d + g_vec*(tanh_y_c_centered - tanh_y_d_centered);
            float4x32 error_common2 = y_c_prev - y_c + g_vec*(tanh_y_b_centered - tanh_y_c_centered);
            float4x32 error_common3 = y_b_prev - y_b + g_vec*(tanh_y_a_centered - tanh_y_b_centered);
            float4x32 error_common4 = y_a_prev - y_a + g_vec*(tanh_x_centered - tanh_y_a_centered);
            float4x32 error_total = error_common1*error_common1 + error_common2*error_common2 + error_common3*error_common3 + error_common4*error_common4;
            
            if (error_total[0] < 1e-10 && error_total[1] < 1e-10) {
                break;
            }

            float4x32 step_common1 = ones/(fours*error_total);
            float4x32 step_common2 = error_total;
            float4x32 step_common3 = twos*step_common1*step_common2;
            
            float4x32 step_y_a = error_common4*step_common3;
            float4x32 step_y_b = error_common3*step_common3;
            float4x32 step_y_c = error_common2*step_common3;
            float4x32 step_y_d = error_common1*step_common3;
            
            y_a += step_y_a;
            y_b += step_y_b;
            y_c += step_y_c;
            y_d += step_y_d;
        }
    }
    else {
        while (1) {
            x = input - k_vec*half*(y_d + y_d_prev);
            float4x32 tanh_x_centered = tanh(x);
            float4x32 tanh_y_a_centered = tanh(half*(y_a + y_a_prev));
            float4x32 tanh_y_b_centered = tanh(half*(y_b + y_b_prev));
            float4x32 tanh_y_c_centered = tanh(half*(y_c + y_c_prev));
            float4x32 tanh_y_d_centered = tanh(half*(y_d + y_d_prev));
            
            float4x32 error_common1 = y_d_prev - y_d + g_vec*(tanh_y_c_centered - tanh_y_d_centered);
            float4x32 error_common2 = y_c_prev - y_c + g_vec*(tanh_y_b_centered - tanh_y_c_centered);
            float4x32 error_common3 = y_b_prev - y_b + g_vec*(tanh_y_a_centered - tanh_y_b_centered);
            float4x32 error_common4 = y_a_prev - y_a + g_vec*(tanh_x_centered - tanh_y_a_centered);
            float4x32 error_total = error_common1*error_common1 + error_common2*error_common2 + error_common3*error_common3 + error_common4*error_common4;
            
            if (error_total[0] < 1e-10 && error_total[1] < 1e-10 && error_total[2] < 1e-10 && error_total[3] < 1e-10) {
                break;
            }
            
            float4x32 step_common1 = ones/(fours*error_total);
            float4x32 step_common2 = error_total;
            float4x32 step_common3 = twos*step_common1*step_common2;
            
            float4x32 step_y_a = error_common4*step_common3;
            float4x32 step_y_b = error_common3*step_common3;
            float4x32 step_y_c = error_common2*step_common3;
            float4x32 step_y_d = error_common1*step_common3;
            
            y_a += step_y_a;
            y_b += step_y_b;
            y_c += step_y_c;
            y_d += step_y_d;
        }
    }
    
    float4x32 y_a_next = twos*y_a - y_a_prev;
    float4x32 y_b_next = twos*y_b - y_b_prev;
    float4x32 y_c_next = twos*y_c - y_c_prev;
    float4x32 y_d_next = twos*y_d - y_d_prev;
    
    y_a_prev = y_a;
    y_b_prev = y_b;
    y_c_prev = y_c;
    y_d_prev = y_d;
    
    y_a = y_a_next;
    y_b = y_b_next;
    y_c = y_c_next;
    y_d = y_d_next;
    
    float4x32 lp1 = y_a;
    float4x32 lp2 = y_b;
    float4x32 lp3 = y_c;
    float4x32 lp4 = y_d;
    
    float4x32 scale_f1 = {1.0f, 1.0f, 1.0f, 1.0f};
    float4x32 final_output_f1;
    switch (mode1) {
        case FILTER_TYPE_LADDER_LOWPASS_6:
            final_output_f1 = lp1;
            scale_f1 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_12:
            final_output_f1 = lp2;
            scale_f1 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_18:
            final_output_f1 = lp3;
            scale_f1 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_24:
            final_output_f1 = lp4;
            scale_f1 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_6:
            final_output_f1 = x - lp1;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_12:
        {
            float4x32 two = {2, 2, 2, 2};
            final_output_f1 = x - two*lp1 + lp2;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_18:
        {
            float4x32 three = {3, 3, 3, 3};
            final_output_f1 = x - three*lp1 + three*lp2 - lp3;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_24:
        {
            float4x32 four = {4, 4, 4, 4};
            float4x32 six = {6, 6, 6, 6};
            final_output_f1 = x - four*lp1 + six*lp2 - four*lp3 + lp4;
            break;
        }
        default:
        {
            final_output_f1 = x;
        }
    }
    
    float4x32 scale_f2 = {1.0f, 1.0f, 1.0f, 1.0f};
    float4x32 final_output_f2;
    switch (mode2) {
        case FILTER_TYPE_LADDER_LOWPASS_6:
            final_output_f2 = lp1;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_12:
            final_output_f2 = lp2;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_18:
            final_output_f2 = lp3;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_24:
            final_output_f2 = lp4;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_6:
            final_output_f2 = x - lp1;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_12:
        {
            float4x32 two = {2, 2, 2, 2};
            final_output_f2 = x - two*lp1 + lp2;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_18:
        {
            float4x32 three = {3, 3, 3, 3};
            final_output_f2 = x - three*lp1 + three*lp2 - lp3;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_24:
        {
            float4x32 four = {4, 4, 4, 4};
            float4x32 six = {6, 6, 6, 6};
            final_output_f2 = x - four*lp1 + six*lp2 - four*lp3 + lp4;
            break;
        }
        default:
        {
            final_output_f2 = x;
        }
    }
    
    float4x32 mask_f1 = {1.0f, 1.0f, 0.0f, 0.0f};
    float4x32 mask_f2 = {0.0f, 0.0f, 1.0f, 1.0f};
    
    return mask_f1*scale_f1*final_output_f1 + mask_f2*scale_f2*final_output_f2;
    
    return final_output;
}

inline float4x32 vcf_t::pirkle_f16_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, int algorithm, TJBox_Float32 drive, float4x32 input) {
    if (freq1 != freq1_prev || freq2 != freq2_prev || system_sample_rate != system_sample_rate_prev || algorithm != algorithm_prev) {
		TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        
        // Frequency 1
		TJBox_Float32 omega_d_f1 = 2*PI*freq1;
		TJBox_Float32 omega_a_f1 = (2.0f/T)*tan_lookup(omega_d_f1*T/2.0f);
		TJBox_Float32 g_f1 = omega_a_f1*T/2;
		TJBox_Float32 one_over_1_plus_g_f1 = 1.0f/(1.0f + g_f1);
		TJBox_Float32 alpha_f1 = g_f1*one_over_1_plus_g_f1;
		TJBox_Float32 alpha_2_f1 = alpha_f1*alpha_f1;
		TJBox_Float32 alpha_3_f1 = alpha_2_f1*alpha_f1;
		alpha_4_f1 = alpha_3_f1*alpha_f1;
		TJBox_Float32 mult_4_f1 = one_over_1_plus_g_f1 ;
		TJBox_Float32 mult_3_f1 = alpha_f1*one_over_1_plus_g_f1 ;
		TJBox_Float32 mult_2_f1 = alpha_2_f1*one_over_1_plus_g_f1 ;
		TJBox_Float32 mult_1_f1 = alpha_3_f1*one_over_1_plus_g_f1 ;
		TJBox_Float32 mult_0_f1 = 1.0f/(1 + k*alpha_4_f1);
        
        // Frequency 2
        TJBox_Float32 omega_d_f2 = 2*PI*freq2;
        TJBox_Float32 omega_a_f2 = (2.0f/T)*tan_lookup(omega_d_f2*T/2.0f);
        TJBox_Float32 g_f2 = omega_a_f2*T/2;
        TJBox_Float32 one_over_1_plus_g_f2 = 1.0f/(1.0f + g_f2);
        TJBox_Float32 alpha_f2 = g_f2*one_over_1_plus_g_f2;
        TJBox_Float32 alpha_2_f2 = alpha_f2*alpha_f2;
        TJBox_Float32 alpha_3_f2 = alpha_2_f2*alpha_f2;
        alpha_4_f2 = alpha_3_f2*alpha_f2;
        TJBox_Float32 mult_4_f2 = one_over_1_plus_g_f2 ;
        TJBox_Float32 mult_3_f2 = alpha_f2*one_over_1_plus_g_f2 ;
        TJBox_Float32 mult_2_f2 = alpha_2_f2*one_over_1_plus_g_f2 ;
        TJBox_Float32 mult_1_f2 = alpha_3_f2*one_over_1_plus_g_f2 ;
        TJBox_Float32 mult_0_f2 = 1.0f/(1 + k*alpha_4_f2);

		float4x32 alpha_vec_tmp = {alpha_f1, alpha_f1, alpha_f2, alpha_f2};
		float4x32 mult_4_vec_tmp = {mult_4_f1, mult_4_f1, mult_4_f2, mult_4_f2};
		float4x32 mult_3_vec_tmp = {mult_3_f1, mult_3_f1, mult_3_f2, mult_3_f2};
		float4x32 mult_2_vec_tmp = {mult_2_f1, mult_2_f1, mult_2_f2, mult_2_f2};
		float4x32 mult_1_vec_tmp = {mult_1_f1, mult_1_f1, mult_1_f2, mult_1_f2};
		float4x32 mult_0_vec_tmp = {mult_0_f1, mult_0_f1, mult_0_f2, mult_0_f2};

		alpha_vec = alpha_vec_tmp;
		mult_4_vec = mult_4_vec_tmp;
		mult_3_vec = mult_3_vec_tmp;
		mult_2_vec = mult_2_vec_tmp;
		mult_1_vec = mult_1_vec_tmp;
		mult_0_vec = mult_0_vec_tmp;
	}

	if (drive != drive_prev || freq1 != freq1_prev || freq2 != freq2_prev || res != res_prev || system_sample_rate != system_sample_rate_prev || algorithm != algorithm_prev) {
        k = 4.4f*powf(res, 0.75f);
		TJBox_Float32 mult_0_f1 = 1.0f/(1 + k*alpha_4_f1);
        TJBox_Float32 mult_0_f2 = 1.0f/(1 + k*alpha_4_f2);

		float4x32 k_vec_tmp = {k, k, k, k};
		float4x32 mult_0_vec_tmp = {mult_0_f1, mult_0_f1, mult_0_f2, mult_0_f2};

		k_vec = k_vec_tmp;
		mult_0_vec = mult_0_vec_tmp;
	}

	float4x32 in_sample;
	float4x32 x;
    in_sample = input;
    float4x32 sum_l = mult_1_vec*lp_pole_simd_1->s_n + mult_2_vec*lp_pole_simd_2->s_n + mult_3_vec*lp_pole_simd_3->s_n + mult_4_vec*lp_pole_simd_4->s_n;
    float4x32 u_n = (in_sample - k_vec*sum_l)*mult_0_vec;
    if (mode2 == FILTER_TYPE_LADDER_BYPASS) {
        x = tanh_opt_pirkle(drive, u_n);
    }
    else {
        x = tanh_pirkle(drive, u_n);
    }
    float4x32 lp1;
    float4x32 lp2;
    float4x32 lp3;
    float4x32 lp4;
    if (algorithm == FILTERS_ALGORITHM_ULTRA) {
        if (mode2 == FILTER_TYPE_LADDER_BYPASS) {
            lp1 = lp_pole_simd_1->tick_hq_opt(drive, alpha_vec, x);
            lp2 = lp_pole_simd_2->tick_hq_opt(drive, alpha_vec, lp1);
            lp3 = lp_pole_simd_3->tick_hq_opt(drive, alpha_vec, lp2);
            lp4 = lp_pole_simd_4->tick_hq_opt(drive, alpha_vec, lp3);
        }
        else {
            lp1 = lp_pole_simd_1->tick_hq(drive, alpha_vec, x);
            lp2 = lp_pole_simd_2->tick_hq(drive, alpha_vec, lp1);
            lp3 = lp_pole_simd_3->tick_hq(drive, alpha_vec, lp2);
            lp4 = lp_pole_simd_4->tick_hq(drive, alpha_vec, lp3);
        }
    }
    else {
        lp1 = lp_pole_simd_1->tick(alpha_vec, x);
        lp2 = lp_pole_simd_2->tick(alpha_vec, lp1);
        lp3 = lp_pole_simd_3->tick(alpha_vec, lp2);
        lp4 = lp_pole_simd_4->tick(alpha_vec, lp3);
    }
    
    float4x32 comp_vec_tmp = {comp, comp, comp, comp};
    comp_vec = comp_vec_tmp;

    TJBox_Float32 scale = 1.0f + 0.5f*drive;
    float4x32 scale_f1 = {scale, scale, scale, scale};
    float4x32 final_output_f1;
    switch (mode1) {
        case FILTER_TYPE_LADDER_LOWPASS_6:
			final_output_f1 = lp1;
            scale_f1 += k_vec*comp_vec;
			break;
		case FILTER_TYPE_LADDER_LOWPASS_12:
			final_output_f1 = lp2;
            scale_f1 += k_vec*comp_vec;
			break;
		case FILTER_TYPE_LADDER_LOWPASS_18:
			final_output_f1 = lp3;
            scale_f1 += k_vec*comp_vec;
			break;
		case FILTER_TYPE_LADDER_LOWPASS_24:
			final_output_f1 = lp4;
            scale_f1 += k_vec*comp_vec;
			break;
        case FILTER_TYPE_LADDER_HIGHPASS_6:
			final_output_f1 = x - lp1;
			break;
		case FILTER_TYPE_LADDER_HIGHPASS_12:
			{
				float4x32 two = {2, 2, 2, 2};
				final_output_f1 = x - two*lp1 + lp2;
				break;
			}
		case FILTER_TYPE_LADDER_HIGHPASS_18:
			{
				float4x32 three = {3, 3, 3, 3};
				final_output_f1 = x - three*lp1 + three*lp2 - lp3;
				break;
			}
		case FILTER_TYPE_LADDER_HIGHPASS_24:
			{
				float4x32 four = {4, 4, 4, 4};
				float4x32 six = {6, 6, 6, 6};
                final_output_f1 = x - four*lp1 + six*lp2 - four*lp3 + lp4;
				break;
			}
		default:
			{
				final_output_f1 = x;
			}
	}
    
    float4x32 scale_f2 = {scale, scale, scale, scale};
    float4x32 final_output_f2;
    switch (mode2) {
        case FILTER_TYPE_LADDER_LOWPASS_6:
            final_output_f2 = lp1;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_12:
            final_output_f2 = lp2;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_18:
            final_output_f2 = lp3;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_LOWPASS_24:
            final_output_f2 = lp4;
            scale_f2 += k_vec*comp_vec;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_6:
            final_output_f2 = x - lp1;
            break;
        case FILTER_TYPE_LADDER_HIGHPASS_12:
        {
            float4x32 two = {2, 2, 2, 2};
            final_output_f2 = x - two*lp1 + lp2;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_18:
        {
            float4x32 three = {3, 3, 3, 3};
            final_output_f2 = x - three*lp1 + three*lp2 - lp3;
            break;
        }
        case FILTER_TYPE_LADDER_HIGHPASS_24:
        {
            float4x32 four = {4, 4, 4, 4};
            float4x32 six = {6, 6, 6, 6};
            final_output_f2 = x - four*lp1 + six*lp2 - four*lp3 + lp4;
            break;
        }
        default:
        {
            final_output_f2 = x;
        }
    }
    
    float4x32 mask_f1 = {1.0f, 1.0f, 0.0f, 0.0f};
    float4x32 mask_f2 = {0.0f, 0.0f, 1.0f, 1.0f};

    float4x32 final_output = mask_f1*scale_f1*final_output_f1 + mask_f2*scale_f2*final_output_f2;
	return final_output;
}

inline float4x32 vcf_t::pirkle_svf_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, TJBox_Float32 drive, float4x32 input) {
    if (res != res_prev || freq1 != freq1_prev || freq2 != freq2_prev || system_sample_rate != system_sample_rate_prev) {
        TJBox_Float32 omega_d_f1 = 2*PI*freq1;
        TJBox_Float32 omega_d_f2 = 2*PI*freq2;
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        TJBox_Float32 omega_a_f1 = (2.0f/T)*tan_lookup(omega_d_f1*T/2.0f);
        TJBox_Float32 omega_a_f2 = (2.0f/T)*tan_lookup(omega_d_f2*T/2.0f);
        TJBox_Float32 g_f1 = omega_a_f1*T/2;
        TJBox_Float32 g_f2 = omega_a_f2*T/2;
        TJBox_Float32 alpha_f1 = g_f1;
        TJBox_Float32 alpha_f2 = g_f2;
        
        TJBox_Float32 Q_mult = 60.0f;
        TJBox_Float32 mult_0_comp = 1.0f;
        
        TJBox_Float32 Q = 0.5f + Q_mult*powf(res, 3.8f);
        TJBox_Float32 R = 1.0f/(2*Q);
        TJBox_Float32 rho_f1 = 2*R + g_f1;
        TJBox_Float32 rho_f2 = 2*R + g_f2;
        TJBox_Float32 alpha_0_f1 = 1.0f/(1 + 2*R*g_f1 + g_f1*g_f1);
        TJBox_Float32 alpha_0_f2 = 1.0f/(1 + 2*R*g_f2 + g_f2*g_f2);
        TJBox_Float32 mult_0 = 1.0f + 0.75f*mult_0_comp*res;
        
        float4x32 alpha_vec_tmp = {alpha_f1, alpha_f1, alpha_f2, alpha_f2};
        float4x32 alpha_0_vec_tmp = {alpha_0_f1, alpha_0_f1, alpha_0_f2, alpha_0_f2};
        float4x32 rho_vec_tmp = {rho_f1, rho_f1, rho_f2, rho_f2};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, mult_0, mult_0};
        
        alpha_vec = alpha_vec_tmp;
        alpha_0_vec = alpha_0_vec_tmp;
        rho_vec = rho_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    float4x32 final_output_f1;
    float4x32 final_output_f2;
    
    {
        float4x32 x = input;
        float4x32 yhp = alpha_0_vec*(x - rho_vec*svf_pole_simd_1->s_n - svf_pole_simd_2->s_n);
        float4x32 ybp = svf_pole_simd_1->tick_sat(drive, alpha_vec, yhp);
        float4x32 ylp = svf_pole_simd_2->tick(alpha_vec, ybp);
        
        if (mode1 == FILTER_TYPE_SVF_LOWPASS_12) {
            final_output_f1 = ylp;
        }
        /*
        else if (mode1 == FILTER_TYPE_SVF_BANDPASS_6) {
            const float4x32 scale = {2.0f, 2.0f, 0, 0};
            final_output_f1 = scale*ybp;
        }
        */
        else {
            final_output_f1 = yhp;
        }
        
        if (mode2 == FILTER_TYPE_SVF_LOWPASS_12) {
            final_output_f2 = ylp;
        }
        /*
         else if (mode2 == FILTER_TYPE_SVF_BANDPASS_6) {
         const float4x32 scale = {2.0f, 2.0f, 0, 0};
         final_output_f2 = scale*ybp;
         }
         */
        else {
            final_output_f2 = yhp;
        }
    }
    
    float4x32 mask_f1 = {1.0f, 1.0f, 0.0f, 0.0f};
    float4x32 mask_f2 = {0.0f, 0.0f, 1.0f, 1.0f};
    
    float4x32 final_output = mask_f1*final_output_f1 + mask_f2*final_output_f2;
    final_output /= mult_0_vec;
    
    TJBox_Float32 scale = 1.0f + 0.5f*drive + 1.0f*comp*res;
    float4x32 scale_vec = {scale, scale, scale, scale};
    
    return scale_vec*final_output;
}

inline float4x32 vcf_t::pirkle_sk_lp_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, TJBox_Float32 drive, float4x32 input) {
    if (res != res_prev || system_sample_rate != system_sample_rate_prev) {
        k = 0.01f + 2.05f*powf(res, 0.2f);
        TJBox_Float32 mult_0 = 1.8f*res;
        
        float4x32 k_vec_tmp = {k, k, k, k};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, mult_0, mult_0};
        
        k_vec = k_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    if (res != res_prev || freq1 != freq1_prev || freq2 != freq2_prev || system_sample_rate != system_sample_rate_prev) {
        TJBox_Float32 omega_d_f1 = 2*PI*freq1;
        TJBox_Float32 omega_d_f2 = 2*PI*freq2;
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        TJBox_Float32 omega_a_f1 = (2.0f/T)*tan_lookup(omega_d_f1*T/2.0f);
        TJBox_Float32 omega_a_f2 = (2.0f/T)*tan_lookup(omega_d_f2*T/2.0f);
        TJBox_Float32 g_f1 = omega_a_f1*T/2;
        TJBox_Float32 g_f2 = omega_a_f2*T/2;
        TJBox_Float32 one_over_1_plus_g_f1 = 1.0f/(1.0f + g_f1);
        TJBox_Float32 one_over_1_plus_g_f2 = 1.0f/(1.0f + g_f2);
        TJBox_Float32 alpha_f1 = g_f1*one_over_1_plus_g_f1;
        TJBox_Float32 alpha_f2 = g_f2*one_over_1_plus_g_f2;
        TJBox_Float32 alpha_2_f1 = alpha_f1*alpha_f1;
        TJBox_Float32 alpha_2_f2 = alpha_f1*alpha_f2;
        
        TJBox_Float32 alpha_0_f1 = 1.0f/(1 - k*alpha_f1 + k*alpha_2_f1);
        TJBox_Float32 alpha_0_f2 = 1.0f/(1 - k*alpha_f2 + k*alpha_2_f2);
        TJBox_Float32 beta_2_f1 = -one_over_1_plus_g_f1;
        TJBox_Float32 beta_2_f2 = -one_over_1_plus_g_f2;
        TJBox_Float32 beta_3_f1 = (k - k*alpha_f1)*one_over_1_plus_g_f1;
        TJBox_Float32 beta_3_f2 = (k - k*alpha_f2)*one_over_1_plus_g_f2;
        
        float4x32 alpha_vec_tmp = {alpha_f1, alpha_f1, alpha_f2, alpha_f2};
        float4x32 alpha_0_vec_tmp = {alpha_0_f1, alpha_0_f1, alpha_0_f2, alpha_0_f2};
        float4x32 beta_2_vec_tmp = {beta_2_f1, beta_2_f1, beta_2_f2, beta_2_f2};
        float4x32 beta_3_vec_tmp = {beta_3_f1, beta_3_f1, beta_3_f2, beta_3_f2};
        
        alpha_vec = alpha_vec_tmp;
        alpha_0_vec = alpha_0_vec_tmp;
        beta_2_vec = beta_2_vec_tmp;
        beta_3_vec = beta_3_vec_tmp;
    }
    
    float4x32 final_output = {0.0, 0.0, 0.0, 0.0};
    
    float4x32 x = input;
    float4x32 y1 = lp_pole_simd_1->tick(alpha_vec, x);
    float4x32 u = alpha_0_vec*(y1 + beta_2_vec*hp_pole_simd_1->s_n + beta_3_vec*lp_pole_simd_2->s_n);
    u = tanh_pirkle(0.1f + 0.5f*drive, u);
    float4x32 y3 = lp_pole_simd_2->tick(alpha_vec, u);
    float4x32 y = k_vec*y3;
    hp_pole_simd_1->tick(alpha_vec, y);
    final_output = y/(k_vec + mult_0_vec);
    
    TJBox_Float32 scale = 1.0f + 0.5f*drive + 2.0f*comp*res;
    float4x32 scale_vec = {scale, scale, scale, scale};
    
    return scale_vec*final_output;
}

inline float4x32 vcf_t::pirkle_sk_hp_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, TJBox_Float32 drive, float4x32 input) {
    if (res != res_prev || system_sample_rate != system_sample_rate_prev) {
        k = 0.01f + 2.02f*sqrt(res);
        TJBox_Float32 mult_0 = 1.8f*res;
        
        float4x32 k_vec_tmp = {k, k, k, k};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, mult_0, mult_0};
        
        k_vec = k_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    if (res != res_prev || freq1 != freq1_prev || freq2 != freq2_prev || system_sample_rate != system_sample_rate_prev) {
        TJBox_Float32 omega_d_f1 = 2*PI*freq1;
        TJBox_Float32 omega_d_f2 = 2*PI*freq2;
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        TJBox_Float32 omega_a_f1 = (2.0f/T)*tan_lookup(omega_d_f1*T/2.0f);
        TJBox_Float32 omega_a_f2 = (2.0f/T)*tan_lookup(omega_d_f2*T/2.0f);
        TJBox_Float32 g_f1 = omega_a_f1*T/2;
        TJBox_Float32 g_f2 = omega_a_f2*T/2;
        TJBox_Float32 one_over_1_plus_g_f1 = 1.0f/(1.0f + g_f1);
        TJBox_Float32 one_over_1_plus_g_f2 = 1.0f/(1.0f + g_f2);
        TJBox_Float32 alpha_f1 = g_f1*one_over_1_plus_g_f1;
        TJBox_Float32 alpha_f2 = g_f2*one_over_1_plus_g_f2;
        TJBox_Float32 alpha_2_f1 = alpha_f1*alpha_f1;
        TJBox_Float32 alpha_2_f2 = alpha_f1*alpha_f2;

        TJBox_Float32 alpha_0_f1 = 1.0f/(1 - k*alpha_f1 + k*alpha_2_f1);
        TJBox_Float32 alpha_0_f2 = 1.0f/(1 - k*alpha_f2 + k*alpha_2_f2);
        TJBox_Float32 beta_2_f1 = -alpha_f1*one_over_1_plus_g_f1;
        TJBox_Float32 beta_2_f2 = -alpha_f2*one_over_1_plus_g_f2;
        TJBox_Float32 beta_3_f1 = one_over_1_plus_g_f1;
        TJBox_Float32 beta_3_f2 = one_over_1_plus_g_f2;
        
        float4x32 alpha_vec_tmp = {alpha_f1, alpha_f1, alpha_f2, alpha_f2};
        float4x32 alpha_0_vec_tmp = {alpha_0_f1, alpha_0_f1, alpha_0_f2, alpha_0_f2};
        float4x32 beta_2_vec_tmp = {beta_2_f1, beta_2_f1, beta_2_f2, beta_2_f2};
        float4x32 beta_3_vec_tmp = {beta_3_f1, beta_3_f1, beta_3_f2, beta_3_f2};
        
        alpha_vec = alpha_vec_tmp;
        alpha_0_vec = alpha_0_vec_tmp;
        beta_2_vec = beta_2_vec_tmp;
        beta_3_vec = beta_3_vec_tmp;
    }
    
    float4x32 final_output;
    
    float4x32 x = input;
    float4x32 y1 = hp_pole_simd_1->tick(alpha_vec, x);
    float4x32 u = alpha_0_vec*(y1 + beta_3_vec*lp_pole_simd_1->s_n + beta_2_vec*hp_pole_simd_2->s_n);
    u = tanh_pirkle(0.1f + 0.5f*drive, u);
    float4x32 y = k_vec*u;
    float4x32 y2 = hp_pole_simd_2->tick(alpha_vec, y);
    lp_pole_simd_1->tick(alpha_vec, y2);
    
    final_output = y/(k_vec + mult_0_vec);
    
    TJBox_Float32 scale = 1.0f + 0.5f*drive + 2.0f*comp*res;
    float4x32 scale_vec = {scale, scale, scale, scale};
    
    return scale_vec*final_output;
}

float4x32 vcf_t::lp_1(int system_sample_rate, TJBox_Float32 freq, float4x32 input) {
    if (freq != lp_1_freq_prev || system_sample_rate != lp_1_system_sample_rate_prev) {
        TJBox_Float32 omega_d = 2*PI*freq;
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        TJBox_Float32 omega_a = (2.0f/T)*tan_lookup(omega_d*T/2.0f);
        TJBox_Float32 g = omega_a*T/2;
        TJBox_Float32 one_over_1_plus_g = 1.0f/(1.0f + g);
        TJBox_Float32 alpha = g*one_over_1_plus_g;
        TJBox_Float32 alpha_2 = alpha*alpha;
        TJBox_Float32 alpha_3 = alpha_2*alpha;
        TJBox_Float32 alpha_4 = alpha_3*alpha;
        TJBox_Float32 mult_4 = one_over_1_plus_g;
        TJBox_Float32 mult_3 = alpha*one_over_1_plus_g;
        TJBox_Float32 mult_2 = alpha_2*one_over_1_plus_g;
        TJBox_Float32 mult_1 = alpha_3*one_over_1_plus_g;
        TJBox_Float32 mult_0 = 1.0f/(1 + k*alpha_4);
        
        float4x32 alpha_vec_tmp = {alpha, alpha, 0.0, 0.0};
        float4x32 mult_4_vec_tmp = {mult_4, mult_4, 0.0, 0.0};
        float4x32 mult_3_vec_tmp = {mult_3, mult_3, 0.0, 0.0};
        float4x32 mult_2_vec_tmp = {mult_2, mult_2, 0.0, 0.0};
        float4x32 mult_1_vec_tmp = {mult_1, mult_1, 0.0, 0.0};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, 0.0, 0.0};
        
        alpha_vec = alpha_vec_tmp;
        mult_4_vec = mult_4_vec_tmp;
        mult_3_vec = mult_3_vec_tmp;
        mult_2_vec = mult_2_vec_tmp;
        mult_1_vec = mult_1_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    TJBox_Float32 res = 0.0;
    if (res != lp_1_res_prev || system_sample_rate != lp_1_system_sample_rate_prev) {
        k = 0.0;
        TJBox_Float32 mult_0 = 1.0f;
        
        float4x32 k_vec_tmp = {k, k, 0.0, 0.0};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, 0.0, 0.0};
        
        k_vec = k_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    float4x32 final_output;
    
    float4x32 in_sample;
    float4x32 x;
    in_sample = input;
    float4x32 sum_l = mult_1_vec*lp_pole_simd_1->s_n + mult_2_vec*lp_pole_simd_2->s_n + mult_3_vec*lp_pole_simd_3->s_n + mult_4_vec*lp_pole_simd_4->s_n;
    float4x32 u_n = (in_sample - k_vec*sum_l)*mult_0_vec;
    x = u_n;
    float4x32 lp1 = lp_pole_simd_1->tick(alpha_vec, x);
    
    final_output = lp1;
    
    lp_1_freq_prev = freq;
    lp_1_res_prev = res;
    lp_1_system_sample_rate_prev = system_sample_rate;
    
    return final_output;
}

float4x32 vcf_t::hp_1(int system_sample_rate, TJBox_Float32 freq, float4x32 input) {
    if (freq != hp_1_freq_prev || system_sample_rate != hp_1_system_sample_rate_prev) {
        TJBox_Float32 omega_d = 2*PI*freq;
        TJBox_Float32 T = 1.0f/(1*system_sample_rate);
        TJBox_Float32 omega_a = (2.0f/T)*tan_lookup(omega_d*T/2.0f);
        TJBox_Float32 g = omega_a*T/2;
        TJBox_Float32 one_over_1_plus_g = 1.0f/(1.0f + g);
        TJBox_Float32 alpha = g*one_over_1_plus_g;
        TJBox_Float32 alpha_2 = alpha*alpha;
        TJBox_Float32 alpha_3 = alpha_2*alpha;
        TJBox_Float32 alpha_4 = alpha_3*alpha;
        TJBox_Float32 mult_4 = one_over_1_plus_g;
        TJBox_Float32 mult_3 = alpha*one_over_1_plus_g;
        TJBox_Float32 mult_2 = alpha_2*one_over_1_plus_g;
        TJBox_Float32 mult_1 = alpha_3*one_over_1_plus_g;
        TJBox_Float32 mult_0 = 1.0f/(1 + k*alpha_4);
        
        float4x32 alpha_vec_tmp = {alpha, alpha, 0.0, 0.0};
        float4x32 mult_4_vec_tmp = {mult_4, mult_4, 0.0, 0.0};
        float4x32 mult_3_vec_tmp = {mult_3, mult_3, 0.0, 0.0};
        float4x32 mult_2_vec_tmp = {mult_2, mult_2, 0.0, 0.0};
        float4x32 mult_1_vec_tmp = {mult_1, mult_1, 0.0, 0.0};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, 0.0, 0.0};
        
        alpha_vec = alpha_vec_tmp;
        mult_4_vec = mult_4_vec_tmp;
        mult_3_vec = mult_3_vec_tmp;
        mult_2_vec = mult_2_vec_tmp;
        mult_1_vec = mult_1_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    TJBox_Float32 res = 0.0;
    if (res != hp_1_res_prev || system_sample_rate != hp_1_system_sample_rate_prev) {
        k = 0.0;
        TJBox_Float32 mult_0 = 1.0f;
        
        float4x32 k_vec_tmp = {k, k, 0.0, 0.0};
        float4x32 mult_0_vec_tmp = {mult_0, mult_0, 0.0, 0.0};
        
        k_vec = k_vec_tmp;
        mult_0_vec = mult_0_vec_tmp;
    }
    
    float4x32 final_output;
    
    float4x32 in_sample;
    float4x32 x;
    in_sample = input;
    float4x32 sum_l = mult_1_vec*lp_pole_simd_1->s_n + mult_2_vec*lp_pole_simd_2->s_n + mult_3_vec*lp_pole_simd_3->s_n + mult_4_vec*lp_pole_simd_4->s_n;
    float4x32 u_n = (in_sample - k_vec*sum_l)*mult_0_vec;
    x = u_n;
    float4x32 lp1 = lp_pole_simd_1->tick(alpha_vec, x);
    
    final_output = x - lp1;
    
    hp_1_freq_prev = freq;
    hp_1_res_prev = res;
    hp_1_system_sample_rate_prev = system_sample_rate;
    
    return final_output;
}

