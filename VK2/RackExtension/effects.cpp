#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "simd.h"
#include "properties.h"
#include "dsp.h"
#include "lfos.h"
#include "debug.h"
#include "routing.h"
#include "circular.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "distortion.h"
#include "sin.h"
#include "phaser.h"
#include "delay.h"
#include "reverb.h"
#include "chorus.h"
#include "effects.h"

effects_t::effects_t(data_t const *const properties_init) : properties(properties_init) {
    if (properties) {
    }
    silence_counter = INTERNAL_SAMPLE_RATE;
    // effects 1
    chorus_1 = new chorus_t(properties_init);
    distortion_1 = new distortion_t(properties_init);
    phaser_1 = new phaser_t(properties_init);
    delay_1 = new delay_t(properties_init);
    reverb_1 = new reverb_t(properties_init);
    // effects 2
    chorus_2 = new chorus_t(properties_init);
    distortion_2 = new distortion_t(properties_init);
    phaser_2 = new phaser_t(properties_init);
    delay_2 = new delay_t(properties_init);
    reverb_2 = new reverb_t(properties_init);
    cur_effects_1 = true;
    crossfade_counter = INTERNAL_SAMPLE_RATE/10;
    // slots prev
    fx_dist_slot_prev = -1;
    fx_phaser_slot_prev = -1;
    fx_delay_slot_prev = -1;
    fx_chorus_slot_prev = -1;
    fx_reverb_slot_prev = -1;
    // enable prev
    fx_dist_enable_prev = -1;
    fx_phaser_enable_prev = -1;
    fx_delay_enable_prev = -1;
    fx_chorus_enable_prev = -1;
    fx_reverb_enable_prev = -1;
}

void effects_t::reset(void) {
    delay_1->reset();
    reverb_1->reset();
    delay_2->reset();
    reverb_2->reset();
    phaser_1->reset();
    phaser_2->reset();
}

float4x32 effects_t::tick(float4x32 input) {
    if (my_fabs(input[0]) > 2e-8 || my_fabs(input[1]) > 2e-8) {
        silence_counter = 0;
    }
    float4x32 output = input;
    if (silence_counter < INTERNAL_SAMPLE_RATE) {
        // check for changes requiring crossfade
        if (
            // slots prev
            fx_dist_slot_prev != properties->fx_distortion_slot ||
            fx_phaser_slot_prev != properties->fx_phaser_slot ||
            fx_delay_slot_prev != properties->fx_delay_slot ||
            fx_chorus_slot_prev != properties->fx_chorus_slot ||
            fx_reverb_slot_prev != properties->fx_reverb_slot ||
            // enable prev
            fx_dist_enable_prev != properties->fx_distortion_enable ||
            fx_phaser_enable_prev != properties->fx_phaser_enable ||
            fx_delay_enable_prev != properties->fx_delay_enable ||
            fx_chorus_enable_prev != properties->fx_chorus_enable ||
            fx_reverb_enable_prev != properties->fx_reverb_enable) {
            
            crossfade_counter = 0;
            cur_effects_1 = !cur_effects_1;
            // slots fade
            fx_dist_slot_fade = fx_dist_slot_prev;
            fx_phaser_slot_fade = fx_phaser_slot_prev;
            fx_delay_slot_fade = fx_delay_slot_prev;
            fx_chorus_slot_fade = fx_chorus_slot_prev;
            fx_reverb_slot_fade = fx_reverb_slot_prev;
            // enable fade
            fx_dist_enable_fade = fx_dist_enable_prev;
            fx_phaser_enable_fade = fx_phaser_enable_prev;
            fx_delay_enable_fade = fx_delay_enable_prev;
            fx_chorus_enable_fade = fx_chorus_enable_prev;
            fx_reverb_enable_fade = fx_reverb_enable_prev;
            
            // clear delay and reverb
            if (cur_effects_1 == true) {
                delay_1->reset();
                reverb_1->reset();
            }
            else {
                delay_2->reset();
                reverb_2->reset();
            }
        }
        
        // main signal
        if (cur_effects_1 == true) {
            for (int slot = 0; slot < 6; slot++) {
                if (properties->fx_distortion_slot == slot) {
                    output = distortion_1->tick(properties->fx_distortion_enable, output);
                }
                if (properties->fx_phaser_slot == slot) {
                    output = phaser_1->tick(properties->fx_phaser_enable, output);
                }
                if (properties->fx_delay_slot == slot) {
                    output = delay_1->tick(properties->fx_delay_enable, output);
                }
                if (properties->fx_chorus_slot == slot) {
                    output = chorus_1->tick(properties->fx_chorus_enable, output);
                }
                if (properties->fx_reverb_slot == slot) {
                    output = reverb_1->tick(properties->fx_reverb_enable, output);
                }
            }
        }
        else {
           for (int slot = 0; slot < 6; slot++) {
                if (properties->fx_distortion_slot == slot) {
                    output = distortion_2->tick(properties->fx_distortion_enable, output);
                }
                if (properties->fx_phaser_slot == slot) {
                    output = phaser_2->tick(properties->fx_phaser_enable, output);
                }
                if (properties->fx_delay_slot == slot) {
                    output = delay_2->tick(properties->fx_delay_enable, output);
                }
                if (properties->fx_chorus_slot == slot) {
                    output = chorus_2->tick(properties->fx_chorus_enable, output);
                }
                if (properties->fx_reverb_slot == slot) {
                    output = reverb_2->tick(properties->fx_reverb_enable, output);
                }
            }
        }
        
        // crossfade signal
        if (crossfade_counter < 0.1f*INTERNAL_SAMPLE_RATE) {
            float4x32 output_fade = input;
            if (cur_effects_1 == false) {
                for (int slot = 0; slot < 6; slot++) {
                    if (fx_dist_slot_fade == slot) {
                        output_fade = distortion_1->tick(fx_dist_enable_fade, output_fade);
                    }
                    if (fx_phaser_slot_fade == slot) {
                        output_fade = phaser_1->tick(fx_phaser_enable_fade, output_fade);
                    }
                    if (fx_delay_slot_fade == slot) {
                        output_fade = delay_1->tick(fx_delay_enable_fade, output_fade);
                    }
                    if (fx_chorus_slot_fade == slot) {
                        output_fade = chorus_1->tick(fx_chorus_enable_fade, output_fade);
                    }
                    if (fx_reverb_slot_fade == slot) {
                        output_fade = reverb_1->tick(fx_reverb_enable_fade, output_fade);
                    }
                }
            }
            else {
                for (int slot = 0; slot < 6; slot++) {
                    if (fx_dist_slot_fade == slot) {
                        output_fade = distortion_2->tick(fx_dist_enable_fade, output_fade);
                    }
                    if (fx_phaser_slot_fade == slot) {
                        output_fade = phaser_2->tick(fx_phaser_enable_fade, output_fade);
                    }
                    if (fx_delay_slot_fade == slot) {
                        output_fade = delay_2->tick(fx_delay_enable_fade, output_fade);
                    }
                    if (fx_chorus_slot_fade  == slot) {
                        output_fade = chorus_2->tick(fx_chorus_enable_fade, output_fade);
                    }
                    if (fx_reverb_slot_fade == slot) {
                        output_fade = reverb_2->tick(fx_reverb_enable_fade, output_fade);
                    }
                }
            }
            TJBox_Float32 fader = crossfade_counter/(0.1f*INTERNAL_SAMPLE_RATE);
            float4x32 fader_vec = {fader, fader, fader, fader};
            output = (ones - fader_vec)*output_fade + fader_vec*output;
            crossfade_counter++;
        }
        
        // slots prev
        fx_dist_slot_prev = properties->fx_distortion_slot;
        fx_phaser_slot_prev = properties->fx_phaser_slot;
        fx_delay_slot_prev = properties->fx_delay_slot;
        fx_chorus_slot_prev = properties->fx_chorus_slot;
        fx_reverb_slot_prev = properties->fx_reverb_slot;
        // enable prev
        fx_dist_enable_prev = properties->fx_distortion_enable;
        fx_phaser_enable_prev = properties->fx_phaser_enable;
        fx_delay_enable_prev = properties->fx_delay_enable;
        fx_chorus_enable_prev = properties->fx_chorus_enable;
        fx_reverb_enable_prev = properties->fx_reverb_enable;
        
        silence_counter++;
        if (my_fabs(output[0]) > 2e-8 || my_fabs(output[1]) > 2e-8) {
            silence_counter = 0;
        }
    }
    return output;
}
