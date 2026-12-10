#include <cmath>
#include <stdlib.h>
#include "JukeboxTypes.h"
#include "properties.h"
#include "debug.h"
#include "simd.h"
#include "dsp.h"
#include "lfos.h"
#include "routing.h"

routing_t::routing_t(data_t const *const properties_init, lfos_t *lfos_init) : lfos(lfos_init), properties(properties_init) {
	for (int voice = 0; voice < NUM_VOICES; voice++) {
		env_storage[voice] = zeros;
        mixer[voice] = zeros;
        filters[voice] = zeros;
        amp[voice] = zeros;
        pink_noise[voice] = zeros;
        white_noise[voice] = zeros;
        for (int wave = 0; wave < NUM_WAVES; wave++) {
            osc_output[voice][wave][0] = zeros;
            osc_output[voice][wave][1] = zeros;
        }
	}
    for (int lfo = 0; lfo < NUM_LFOS; lfo++) {
        for (int wave = 0; wave < NUM_LFO_WAVES; wave++) {
            lfo_waveform[lfo][wave] = 0.0;
        }
    }
    cur_voice = 0;
    osc_frequency_input = zeros;
    osc_fm_input = zeros;
    osc_shape_input = zeros;
    filter_inputs = zeros;
    amp_inputs = zeros;
    general_1_4_inputs = zeros;
    general_5_6_inputs = zeros;
}

