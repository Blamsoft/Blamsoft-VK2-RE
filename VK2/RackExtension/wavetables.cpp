#include <cmath>
#include <stdlib.h>
#include <string.h>
#include "JukeboxTypes.h"
#include "Jukebox.h"
#include "simd.h"
#include "outputs.h"
#include "properties.h"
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

TJBox_Float32 wavetables_t::raw_waveform_interp(int wave, int osc, int pos, TJBox_Float32 index) {
    while (index < 0) {
        index += MIN_TABLE_SIZE<<properties->osc_cpu;
    }
    while (index >= MIN_TABLE_SIZE<<properties->osc_cpu) {
        index -= MIN_TABLE_SIZE<<properties->osc_cpu;
    }
    int i = (int)index;
    TJBox_Float32 frac = index - i;
    if (i == (MIN_TABLE_SIZE<<properties->osc_cpu)-1) {
        return (1.0f - frac)*raw_waveforms[wave][osc][(MIN_TABLE_SIZE<<properties->osc_cpu)*pos+(MIN_TABLE_SIZE<<properties->osc_cpu)-1] + frac*raw_waveforms[wave][osc][(MIN_TABLE_SIZE<<properties->osc_cpu)*pos+0];
    }
    else {
        return (1.0f - frac)*raw_waveforms[wave][osc][(MIN_TABLE_SIZE<<properties->osc_cpu)*pos+i] + frac*raw_waveforms[wave][osc][(MIN_TABLE_SIZE<<properties->osc_cpu)*pos+i+1];
    }
}

TJBox_Float32 wavetables_t::processed_waveform_interp(int voice, int wave, int osc, TJBox_Float32 index) {
    while (index < 0) {
        index += MIN_TABLE_SIZE<<properties->osc_cpu;
    }
    while (index >= MIN_TABLE_SIZE<<properties->osc_cpu) {
        index -= MIN_TABLE_SIZE<<properties->osc_cpu;
    }
    int i = (int)index;
    TJBox_Float32 frac = index - i;
	TJBox_Float32 output;
    if (i == (MIN_TABLE_SIZE<<properties->osc_cpu)-1) {
        output = (1.0f - frac)*current_processed_waveform[voice][wave][osc][(MIN_TABLE_SIZE<<properties->osc_cpu)-1] + frac*current_processed_waveform[voice][wave][osc][0];
    }
    else {
        output = (1.0f - frac)*current_processed_waveform[voice][wave][osc][i] + frac*current_processed_waveform[voice][wave][osc][i+1];
    }
	//WriteDebug("index: %f, output: %f, %f, %f\n", index, output, current_processed_waveform[wave][osc][i], current_processed_waveform[wave][osc][i+1]);
	return output;
}

