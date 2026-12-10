#include <cmath>
#include <stdlib.h>
#include <string.h>
#include "JukeboxTypes.h"
#include "Jukebox.h"
#include "simd.h"
#include "properties.h"
#include "outputs.h"
#include "debug.h"
#include "dsp.h"
#include "sin.h"
#include "packed.h"
#include "complex.h"
#include "circular.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "wavetables.h"
#include "lfos.h"
#include "routing.h"
#include "oscillators.h"
#include "envelope.h"
#include "voice.h"

voice_t::voice_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int my_num_init) : routing(routing_init), properties(properties_init), outputs(outputs_init), my_num(my_num_init) {
    is_on = false;
    is_fresh = false;
    held = false;
    held_prev = false;
    midi_num = -1;
    oscillators = new oscillators_t(properties_init, outputs_init, routing_init, wavetables_init, my_num_init);
    oscillators->my_rand->seed(my_num);
    vcf1 = new vcf_t();
    vcf2 = new vcf_t();
    for (int i = 0; i < 2; i++) {
        envelopes[i] = new envelope_t(properties_init, routing_init, i);
    }
    reset_envelopes();
    midi_num_glide = 64;
    glide_incr = 1.0f;
    glide_diff = 1.0f;;
    glide_amount_value_prev = -1.0f;
    midi_num = 64;
    midi_num_prev = -1;
    cv_env = false;
    for (int i = 0; i < NUM_OSCILLATORS; i++) {
        for (int j = 0; j < UNISON_DENSITY_MAX; j++) {
            drift_walk[UNISON_DENSITY_MAX*i + j] = new smooth_random_walk_t(i*my_num + j);
            jitter_walk[UNISON_DENSITY_MAX*i + j] = new random_walk_t(i*my_num + j);
        }
    }
    my_rand = new my_rand_t();
    my_rand->seed(my_num);
    filters_frequency_value_prev = -999;
    filter1_frequency_value_total = 200;
    filter2_frequency_value_total = 200;
    filter1_frequency_value_total_filtered = 200;
    filter2_frequency_value_total_filtered = 200;
    filters_resonance_with_mod = 0.0;
    filters_resonance_with_mod_filtered = 0.0;
    cutoff_note_1 = 60;
    cutoff_note_2 = 60;
    cutoff_note_1_total_prev = -999;
    cutoff_note_2_total_prev = -999;
    amp_pan_filtered = 0.0;
    // Oversampling
    mixer_in_samples = new circular_buffer_t();
    mixer_up_samples = new circular_buffer_t();
    mixer_drive_samples = new circular_buffer_t();
    mixer_out_samples = new circular_buffer_t();
    mixer_oversampler = new oversample_t();
    amp_in_samples = new circular_buffer_t();
    amp_up_samples = new circular_buffer_t();
    amp_drive_samples = new circular_buffer_t();
    amp_out_samples = new circular_buffer_t();
    amp_oversampler = new oversample_t();
    midi_nums = zeros;
    iir_new = 1.0f;
    iir_old = 0.0;
    iir_new_vec = ones;
    iir_old_vec = zeros;
    env1_gate_prev = false;
    env2_gate_prev = false;
}


