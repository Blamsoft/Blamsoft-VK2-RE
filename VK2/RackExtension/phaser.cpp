#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "simd.h"
#include "properties.h"
#include "dsp.h"
#include "lfos.h"
#include "debug.h"
#include "routing.h"
#include "sin.h"
#include "circular.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "phaser.h"

phaser_t::phaser_t(data_t const *const properties_init) : properties(properties_init) {
    my_counter = 0;
    lfo_sample_left = 0.0;
    lfo_sample_right = 0.0;
    lfo_sample_left_filtered = 0.0;
    lfo_sample_right_filtered = 0.0;
    for (int i = 0; i < 6; i++) {
        apfs_l[i] = new apf2_t();
        apfs_r[i] = new apf2_t();
    }
    lfo = new phaser_lfo_t();
    feedback_sample = zeros;
    fx_phaser_spacing_prev = -1.0f;
}

void phaser_t::calc_midi_nums(void) {
    // Pirkle Effects page 439
    TJBox_Float32 low_frequencies[6] = {16, 33, 48, 98, 160, 260};
    for (int i = 0; i < 6; i++) {
        TJBox_Float32 low_frequency = 16 + /*properties->fx_phaser_spacing**/(low_frequencies[i] - 16);
        apf_midi_nums_min[i] = 69.0f + 12.0f*log10f(low_frequency/440.0f)/0.30102999566398119521373889472449f;
        TJBox_Float32 high_frequency = 100*low_frequency;
        if (high_frequency > 0.5f*INTERNAL_SAMPLE_RATE) {
            high_frequency = 0.5f*INTERNAL_SAMPLE_RATE;
        }
        apf_midi_nums_max[i] = 69.0f + 12.0f*log10f(high_frequency/440.0f)/0.30102999566398119521373889472449f;
    }
}

float4x32 phaser_t::tick(int enable, float4x32 input) {
    if (1.0f/*properties->fx_phaser_spacing*/ != fx_phaser_spacing_prev) {
        calc_midi_nums();
        fx_phaser_spacing_prev = 1.0f; //properties->fx_phaser_spacing;
    }
    float4x32 output = input;
    if (enable) {
        //int oversample_factor = 1;
        if (my_counter % PHASER_UPDATE_DIVIDER == 0) {
            my_counter = 0;
            TJBox_Float32 lfo_freq = properties->tempo/60/4;
            switch (properties->fx_phaser_rate) {
                case FX_PHASER_RATE_32_4 :
                    lfo_freq /= 32.0f/4;
                    break;
                case FX_PHASER_RATE_16_4 :
                    lfo_freq /= 16.0f/4;
                    break;
                case FX_PHASER_RATE_12_4 :
                    lfo_freq /= 12.0f/4;
                    break;
                case FX_PHASER_RATE_8_4 :
                    lfo_freq /= 8.0f/4;
                    break;
                case FX_PHASER_RATE_7_4 :
                    lfo_freq /= 7.0f/4;
                    break;
                case FX_PHASER_RATE_3_2 :
                    lfo_freq /= 3.0f/2;
                    break;
                case FX_PHASER_RATE_5_4 :
                    lfo_freq /= 5.0f/4;
                    break;
                case FX_PHASER_RATE_4_4 :
                    lfo_freq /= 4.0f/4;
                    break;
                case FX_PHASER_RATE_3_4 :
                    lfo_freq /= 3.0f/4;
                    break;
                case FX_PHASER_RATE_1_2 :
                    lfo_freq /= 1.0f/2;
                    break;
                case FX_PHASER_RATE_3_8 :
                    lfo_freq /= 3.0f/8;
                    break;
                case FX_PHASER_RATE_1_4 :
                    lfo_freq /= 1.0f/4;
                    break;
                case FX_PHASER_RATE_3_16 :
                    lfo_freq /= 3.0f/16;
                    break;
                case FX_PHASER_RATE_1_4T :
                    lfo_freq /= 1.0f/6;
                    break;
                case FX_PHASER_RATE_1_8 :
                    lfo_freq /= 1.0f/8;
                    break;
                case FX_PHASER_RATE_3_32 :
                    lfo_freq /= 3.0f/32;
                    break;
                case FX_PHASER_RATE_1_8T :
                    lfo_freq /= 1.0f/12;
                    break;
                case FX_PHASER_RATE_1_16 :
                    lfo_freq /= 1.0f/16;
                    break;
                case FX_PHASER_RATE_1_16T :
                    lfo_freq /= 1.0f/24;
                    break;
                case FX_PHASER_RATE_1_32 :
                    lfo_freq /= 1.0f/32;
                    break;
                case FX_PHASER_RATE_1_64 :
                    lfo_freq /= 1.0f/64;
                    break;
                case FX_PHASER_RATE_1_128 :
                    lfo_freq /= 1.0f/128;
                    break;
            }
            //lfo_freq *= fastpow2((127.0f/24)*routing->destination_phaser_rate_value(routing->cur_voice));
            TJBox_Float32 beat = properties->play_pos/4/240/16;
            TJBox_Float32 divider = properties->tempo/60/lfo_freq;
            TJBox_Float32 x = fmodf(beat, divider)/divider;
            //if (routing->destination_phaser_rate_connected()) {
            //    lfo->tick(INTERNAL_SAMPLE_RATE, PHASER_UPDATE_DIVIDER*lfo_freq);
            //}
            //else {
                lfo->set_x(x);
            //}
            if ((false)) { // sine
                lfo_sample_left  = lfo->sin_sample(0.0);
                TJBox_Float32 offset = 0.25f; //properties->fx_phaser_offset;
                lfo_sample_right = lfo->sin_sample(offset);
            }
            else if ((true)) { // triangle
                lfo_sample_left = lfo->tri_sample(0.0);
                TJBox_Float32 offset = properties->fx_phaser_offset; //properties->fx_phaser_offset;
                lfo_sample_right = lfo->tri_sample(offset);
            }
            else if ((false)) { // saw
                lfo_sample_left = lfo->saw_sample(0.0);
                TJBox_Float32 offset = 0.25f; //properties->fx_phaser_offset;
                lfo_sample_right = lfo->saw_sample(offset);
            }
            else if ((false)) { // square
                lfo_sample_left = lfo->square_sample(0.0);
                TJBox_Float32 offset = 0.25f; //properties->fx_phaser_offset;
                lfo_sample_right = lfo->square_sample(offset);
            }
            else if ((false)) { // random
                float4x32 lfo_samples = lfo->rand_sample();
                if ((false)/*properties->fx_phaser_offset == 0.0 || properties->fx_phaser_offset == 1.0f*/) {
                    lfo_sample_left = lfo_samples[0];
                    lfo_sample_right = lfo_samples[0];
                }
                else {
                    lfo_sample_left = lfo_samples[0];
                    lfo_sample_right = lfo_samples[1];
                }
            }
            lfo_sample_left = properties->fx_phaser_frequency_filtered + properties->fx_phaser_mod_amount*(1 - properties->fx_phaser_frequency_filtered)*(0.5f + 0.5f*lfo_sample_left);
            lfo_sample_right = properties->fx_phaser_frequency_filtered + properties->fx_phaser_mod_amount*(1 - properties->fx_phaser_frequency_filtered)*(0.5f + 0.5f*lfo_sample_right);
            lfo_sample_left_filtered = 0.5f*lfo_sample_left_filtered + 0.5f*lfo_sample_left;
            lfo_sample_right_filtered = 0.5f*lfo_sample_right_filtered + 0.5f*lfo_sample_right;
        }
        my_counter++;
        float4x32 feedback_amount_vec = {0.01f*properties->fx_phaser_feedback_value, 0.01f*properties->fx_phaser_feedback_value, 0.0, 0.0};
        //in_samples->pushSample(input);
        //oversampler->upsample(in_samples, up_samples, oversample_factor);
        //while (up_samples->offset() > 0) {
        float4x32 input_up = input; //up_samples->popSample();
        float4x32 output_up = input_up + feedback_amount_vec*feedback_sample;
        for (int i = 0; i < 6; i += 3-properties->fx_phaser_notches) {
            TJBox_Float32 midi_num = apf_midi_nums_min[i] + lfo_sample_left_filtered*(apf_midi_nums_max[i] - apf_midi_nums_min[i]);
            TJBox_Float32 midi_num_quad = apf_midi_nums_min[i] + lfo_sample_right_filtered*(apf_midi_nums_max[i] - apf_midi_nums_min[i]);
            output_up[0] = apfs_l[i]->tick_midi(INTERNAL_SAMPLE_RATE, properties->fx_phaser_width_value, midi_num, output_up[0]);
            output_up[1] = apfs_r[i]->tick_midi(INTERNAL_SAMPLE_RATE, properties->fx_phaser_width_value, midi_num_quad, output_up[1]);
            //output_up[0] = apfs_l[i]->tick(INTERNAL_SAMPLE_RATE, properties->fx_phaser_width_value, frequency, output_up[0]);
            //output_up[1] = apfs_r[i]->tick(INTERNAL_SAMPLE_RATE, properties->fx_phaser_width_value, frequency_quad, output_up[1]);
        }
        //filt_samples->pushSample(output_up);
        feedback_sample = output_up;
        //}
        //oversampler->downsample(filt_samples, out_samples, oversample_factor);
        output = output_up; //out_samples->popSample();
        //float4x32 output_spread = zeros;
        //output_spread[0] = (0.5f + 0.5f*0.01f*properties->fx_phaser_spread_value)*output[0] + 0.5f*(1 - 0.01f*properties->fx_phaser_spread_value)*output[1];
        //output_spread[1] = (0.5f + 0.5f*0.01f*properties->fx_phaser_spread_value)*output[1] + 0.5f*(1 - 0.01f*properties->fx_phaser_spread_value)*output[0];
        float4x32 mix_vec = {0.5f*0.01f*properties->fx_phaser_mix_value, 0.5f*0.01f*properties->fx_phaser_mix_value, 0.0, 0.0};
        output = (ones - mix_vec)*input + mix_vec*output;
    }
    return output;
}
