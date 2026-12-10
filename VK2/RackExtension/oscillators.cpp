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

oscillators_t::oscillators_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int voice_init) :
	routing(routing_init), wavetables(wavetables_init), properties(properties_init), outputs(outputs_init), voice(voice_init) {
    cross_fade_counter = BATCH_SIZE;
    my_rand = new my_rand_t();
    for (int uni = 0; uni < UNISON_DENSITY_MAX; uni++) {
        x[uni][OSC1] = my_rand->tick();
        x[uni][OSC2] = my_rand->tick();
        x[uni][OSC3] = my_rand->tick();
        midi_num_offsets[uni] = zeros;
        frequencies[uni] = ones;
        frequencies_with_sync[uni] = ones;
        frequencies_filtered[uni] = ones;
        spread_left_mult[uni] = zeros;
        spread_right_mult[uni] = zeros;
        osc_note_prev[uni] = zeros;
    }
    force_update = true;
    // previous
    osc1_midi_num_with_mod_prev = -1;
    osc2_midi_num_with_mod_prev = -1;
    osc3_midi_num_with_mod_prev = -1;
    osc1_unison_detune_prev = -1.0f;
    osc2_unison_detune_prev = -1.0f;
    osc3_unison_detune_prev = -1.0f;
    osc1_unison_density_value_prev = -1;
    osc2_unison_density_value_prev = -1;
    osc3_unison_density_value_prev = -1;
    osc1_unison_spread_filtered_prev = -1.0f;
    osc2_unison_spread_filtered_prev = -1.0f;
    osc3_unison_spread_filtered_prev = -1.0f;
    osc1_octave_value_prev = 99;
    osc2_octave_value_prev = 99;
    osc3_octave_value_prev = 99;
    osc1_semi_value_prev = 99;
    osc2_semi_value_prev = 99;
    osc3_semi_value_prev = 99;
    osc1_fine_value_prev = -1.0f;
    osc2_fine_value_prev = -1.0f;
    osc3_fine_value_prev = -1.0f;
    osc1_unison_tuning_prev = -1;
    osc2_unison_tuning_prev = -1;
    osc3_unison_tuning_prev = -1;
    osc1_note = 64.0f;
    osc2_note = 64.0f;
    osc3_note = 64.0f;
    noise = new noise_t();
    pink_filter = new pink_filter_t();
    sync_prev = zeros;
    sync_x_prev = zeros;
    for (int wave = 0; wave < NUM_WAVES; wave++) {
        for (int osc = 0; osc < NUM_OSCILLATORS; osc++) {
            wave_used_by_osc[wave][osc] = false;
        }
        wave_used_at_all[wave] = false;
        calc_samples[wave][0] = new circular_buffer_t();
        calc_samples[wave][1] = new circular_buffer_t();
        out_samples[wave][0] = new circular_buffer_t();
        out_samples[wave][1] = new circular_buffer_t();
        output[wave][0] = zeros;
        output[wave][1] = zeros;
        output_prev[wave][0] = zeros;
        output_prev[wave][1] = zeros;
    }
    in_samples = new circular_buffer_t();
    up_samples = new circular_buffer_t();
    oversampler = new oversample_t();
    oversample_factor = 1;
    oversample_factor_prev = -1;
}

