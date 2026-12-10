#include <cmath>
#include <stdlib.h>
#include <string.h>
#include "JukeboxTypes.h"
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "simd.h"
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
#include "PolyCV.h"
#include "effects.h"

dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
    effects = new effects_t(properties_init);
    noise = new noise_t();
    pink_filter = new pink_filter_t();
    
    in_samples_osc_freq_input = new circular_buffer_t();
    out_samples_osc_freq_input = new circular_buffer_t();
    resampler_osc_freq_input = new resample_t();
    
    in_samples_osc_fm_input = new circular_buffer_t();
    out_samples_osc_fm_input = new circular_buffer_t();
    resampler_osc_fm_input = new resample_t();
    
    in_samples_osc_shape_input = new circular_buffer_t();
    out_samples_osc_shape_input = new circular_buffer_t();
    resampler_osc_shape_input = new resample_t();
    
    in_samples_filter_inputs = new circular_buffer_t();
    out_samples_filter_inputs = new circular_buffer_t();
    resampler_filter_inputs = new resample_t();
    
    in_samples_amp_inputs = new circular_buffer_t();
    out_samples_amp_inputs = new circular_buffer_t();
    resampler_amp_inputs = new resample_t();
    
    in_samples_general_1_4_inputs = new circular_buffer_t();
    out_samples_general_1_4_inputs = new circular_buffer_t();
    resampler_general_1_4_inputs = new resample_t();
    
    in_samples_general_5_6_inputs = new circular_buffer_t();
    out_samples_general_5_6_inputs = new circular_buffer_t();
    resampler_general_5_6_inputs = new resample_t();
    
    out_resampler = new resample_t();
    
    for (int wave = 0; wave < NUM_WAVES; wave++) {
        in_samples_osc_waves[wave] = new circular_buffer_t();
        out_samples_osc_waves[wave] = new circular_buffer_t();
    }
    
    in_samples_mod_bus = new circular_buffer_t();
    out_samples_mod_bus = new circular_buffer_t();
    
    in_samples_mixer_filters = new circular_buffer_t();
    out_samples_mixer_filters = new circular_buffer_t();
    
    in_samples_amp = new circular_buffer_t();
    out_samples_amp = new circular_buffer_t();

    cur_voice = 0;
    // gate/note
    polycv_receiver = new PolyCV_receiver_t;
    polygate_valid_prev = false;
    polynote_valid_prev = false;
    gate_value_prev = 0.0;
    cv_midi_num_prev = 0;
    // note list
    note_list[0].prev = note_list+NUM_MIDI_NOTES-1;
    for (int i = 0; i < NUM_MIDI_NOTES; i++) {
        note_list[i].midi_num = 60;
        note_list[i].velocity = 0;
        note_list[i].is_on = false;
        if (i < NUM_MIDI_NOTES-1) {
            note_list[i].next = note_list+i+1;
            note_list[i+1].prev = note_list+i;
        }
        else {
            note_list[i].next = note_list;
        }
    }
    head = note_list;
    tail = note_list;
    for (int i = 0; i < 128; i++) {
        note_on_array[i].change = false;
        note_on_array[i].velocity = 0;
        note_on_array[i].start_index = 0;
        note_off_array[i].change = false;
        note_off_array[i].velocity = 0;
        note_off_array[i].start_index = 0;
    }
    note_changed = false;
    wavetables = new wavetables_t(properties_init, outputs_init);
    lfos = new lfos_t(properties_init, outputs_init);
    routing = new routing_t(properties_init, lfos);
    lfos->routing = routing;
    for (int i = 0; i < NUM_VOICES; i++) {
        voices[i] = new voice_t(properties_init, outputs_init, routing, wavetables, i);
    }
	my_counter = 0;
    // previous
    osc1_mod1_amount_prev = -1;
    osc1_mod2_amount_prev = -1;
    osc1_mod3_amount_prev = -1;
    osc2_mod1_amount_prev = -1;
    osc2_mod2_amount_prev = -1;
    osc2_mod3_amount_prev = -1;
    osc3_mod1_amount_prev = -1;
    osc3_mod2_amount_prev = -1;
    osc3_mod3_amount_prev = -1;
    osc1_wavetable_position_prev = -1;
    osc2_wavetable_position_prev = -1;
    osc3_wavetable_position_prev = -1;
    display_voice_prev = -1;
    osc_select_prev = -1;
    table_size_prev = -1;
    
    audio_out_osc1_sine_connected_prev = false;
    audio_out_osc2_sine_connected_prev = false;
    audio_out_osc3_sine_connected_prev = false;
    
    audio_out_osc1_triangular_connected_prev = false;
    audio_out_osc2_triangular_connected_prev = false;
    audio_out_osc3_triangular_connected_prev = false;
    
    audio_out_osc1_sawtooth_connected_prev = false;
    audio_out_osc2_sawtooth_connected_prev = false;
    audio_out_osc3_sawtooth_connected_prev = false;
    
    audio_out_osc1_rectangular_connected_prev = false;
    audio_out_osc2_rectangular_connected_prev = false;
    audio_out_osc3_rectangular_connected_prev = false;
    
    audio_out_osc1_variable_connected_prev = false;
    audio_out_osc2_variable_connected_prev = false;
    audio_out_osc3_variable_connected_prev = false;
    
    cv_out_osc1_sine_connected_prev = false;
    cv_out_osc2_sine_connected_prev = false;
    cv_out_osc3_sine_connected_prev = false;
    
    cv_out_osc1_triangular_connected_prev = false;
    cv_out_osc2_triangular_connected_prev = false;
    cv_out_osc3_triangular_connected_prev = false;
    
    cv_out_osc1_sawtooth_connected_prev = false;
    cv_out_osc2_sawtooth_connected_prev = false;
    cv_out_osc3_sawtooth_connected_prev = false;
    
    cv_out_osc1_rectangular_connected_prev = false;
    cv_out_osc2_rectangular_connected_prev = false;
    cv_out_osc3_rectangular_connected_prev = false;
    
    cv_out_osc1_variable_connected_prev = false;
    cv_out_osc2_variable_connected_prev = false;
    cv_out_osc3_variable_connected_prev = false;
}

inline void dsp_t::process_notes(int index) {
    if (note_changed) {
        // process note off
        for (int midi_num = 0; midi_num < 128; midi_num++) {
            if (note_off_array[midi_num].change) {
                if (index >= note_off_array[midi_num].start_index) {
                    note_off_array[midi_num].change = false;
                    note_change(midi_num, note_off_array[midi_num].velocity);
                }
            }
        }
        // process note on
        for (int midi_num = 0; midi_num < 128; midi_num++) {
            if (note_on_array[midi_num].change) {
                if (index >= note_on_array[midi_num].start_index) {
                    note_on_array[midi_num].change = false;
                    note_change(midi_num, note_on_array[midi_num].velocity);
                }
            }
        }
    }
}

void dsp_t::note_change(int midi_num, int velocity) {
    int polyphony = 1;
    if (properties->polyphony == POLYPHONY_2_VOICE) {
        polyphony = 2;
    }
    else if (properties->polyphony == POLYPHONY_3_VOICE) {
        polyphony = 3;
    }
    else if (properties->polyphony == POLYPHONY_4_VOICE) {
        polyphony = 4;
    }
    else if (properties->polyphony == POLYPHONY_5_VOICE) {
        polyphony = 5;
    }
    else if (properties->polyphony == POLYPHONY_6_VOICE) {
        polyphony = 6;
    }
    if (velocity > 0) {
        // note on
        head->is_on = true;
        head->midi_num = midi_num;
        head->velocity = velocity;
        note_t *head_prev = head->prev;
        while (head->is_on && head != head_prev) {
            head = head->next;
        }
        // envelope outputs
        for (int i = 0; i < NUM_VOICES; i++) {
            voices[i]->cv_env = false;
        }
        if (polyphony > 1) {
            int poly_num_voices = polyphony;
            
            // increment voice
            cur_voice++;
            cur_voice %= poly_num_voices;
            // check for sounding voices
            int k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            // try to steal released voice
            k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                if (!voices[cur_voice]->held) {
                    break;
                }
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            // try to steal the same note
            k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                if (voices[cur_voice]->midi_num == midi_num) {
                    break;
                }
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            // check for newly held and try not to steal them
            k = 0;
            while (voices[cur_voice]->is_fresh && k < poly_num_voices) {
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            
            // reset
            voices[cur_voice]->update_envelopes();
            
            voices[cur_voice]->midi_num = midi_num;
            //voices[cur_voice]->velocity = velocity;
            voices[cur_voice]->held = true;
            voices[cur_voice]->is_fresh = true;
            voices[cur_voice]->cv_env = true;
            routing->note_number[cur_voice] = (TJBox_Float32)midi_num;
            routing->velocity[cur_voice] = velocity;
            routing->cur_voice = cur_voice;
            lfos->key_reset();
            
            WriteDebug("on: midi num: %d, velocity: %d cur_voice: %d\n", midi_num, velocity, cur_voice);
        }
        else { // Monophonic
            // shut off polyphonic
            for (int i = 1; i < NUM_VOICES; i++) {
                voices[i]->held = false;
            }
            if (properties->keyboard_mode == KEYBOARD_MODE_LAST || !voices[0]->held) {
                voices[0]->update_envelopes();
                voices[0]->midi_num = midi_num;
                //voices[0]->velocity = velocity;
                voices[0]->held = true;
                voices[0]->cv_env = true;
                routing->note_number[0] = (TJBox_Float32)midi_num;
                routing->velocity[0] = velocity;
                cur_voice = 0;
                routing->cur_voice = cur_voice;
                lfos->key_reset();
            }
            else if (properties->keyboard_mode == KEYBOARD_MODE_LOWEST) {
                if (midi_num < voices[0]->midi_num) {
                    voices[0]->update_envelopes();
                    voices[0]->midi_num = midi_num;
                    //voices[0]->velocity = velocity;
                    voices[0]->held = true;
                    voices[0]->cv_env = true;
                    routing->note_number[0] = (TJBox_Float32)midi_num;
                    routing->velocity[0] = velocity;
                    cur_voice = 0;
                    routing->cur_voice = cur_voice;
                    lfos->key_reset();
                }
            }
            else if (properties->keyboard_mode == KEYBOARD_MODE_HIGHEST) {
                if (midi_num > voices[0]->midi_num) {
                    voices[0]->update_envelopes();
                    voices[0]->midi_num = midi_num;
                    //voices[0]->velocity = velocity;
                    voices[0]->held = true;
                    voices[0]->cv_env = true;
                    routing->note_number[0] = (TJBox_Float32)midi_num;
                    routing->velocity[0] = velocity;
                    cur_voice = 0;
                    routing->cur_voice = cur_voice;
                    lfos->key_reset();
                }
            }
        }
    }
    else {
        // note off
        if (midi_num == -1) {
            for (int i = 0; i < NUM_MIDI_NOTES; i++) {
                note_list[i].is_on = false;
            }
        }
        else {
            for (int i = 0; i < NUM_MIDI_NOTES; i++) {
                if (note_list[i].midi_num == midi_num) {
                    note_list[i].is_on = false;
                }
            }
        }
        if (polyphony > 1) {
            bool replace_cur_voice = false;
            for (int i = 0; i < NUM_VOICES; i++) {
                if ((midi_num == voices[i]->midi_num || midi_num == -1) && voices[i]->held) {
                    voices[i]->held = false;
                    if (i == cur_voice) {
                        replace_cur_voice = true;
                    }
                }
            }
            if (replace_cur_voice) {
                for (int i = 0; i < NUM_VOICES; i++) {
                    if (voices[i]->held) {
                        cur_voice = i;
                        routing->cur_voice = i;
                        break;
                    }
                }
            }
        }
        else { // monophonic
            if (midi_num == voices[0]->midi_num || midi_num == -1) {
                bool old_note = false;
                if (properties->keyboard_mode != KEYBOARD_MODE_SINGLE) {
                    note_t *cur = head->prev;
                    int new_midi_num = 0;
                    while (cur != head) {
                        if (cur->is_on) {
                            if (!old_note) {
                                new_midi_num = cur->midi_num;
                                old_note = true;
                            }
                            else if (properties->keyboard_mode == KEYBOARD_MODE_LOWEST) {
                                if (cur->midi_num < new_midi_num) {
                                    new_midi_num = cur->midi_num;
                                }
                            }
                            else if (properties->keyboard_mode == KEYBOARD_MODE_HIGHEST) {
                                if (cur->midi_num > new_midi_num) {
                                    new_midi_num = cur->midi_num;
                                }
                            }
                        }
                        cur = cur->prev;
                    }
                    if (old_note) {
                        voices[0]->update_envelopes();
                        voices[0]->midi_num = new_midi_num;
                        //voices[0]->velocity = cur->velocity;
                        routing->note_number[0] = (TJBox_Float32)cur->midi_num;
                        routing->velocity[0] = cur->velocity;
                        cur_voice = 0;
                        routing->cur_voice = cur_voice;
                        lfos->key_reset();
                    }
                }
                if (!old_note) {
                    for (int i = 0; i < NUM_VOICES; i++) {
                        if ((midi_num == voices[i]->midi_num || midi_num == -1) && voices[i]->held) {
                            voices[i]->held = false;
                        }
                    }
                }
            }
        }
    }
}

void dsp_t::sine_native_object_change(void) {
    if (properties->sine_native_object != NULL) {
        wavetables->raw_waveforms[SINE_WAVE][OSC1] = (TJBox_Float32*)properties->sine_native_object;
        wavetables->raw_waveforms[SINE_WAVE][OSC2] = (TJBox_Float32*)properties->sine_native_object;
        wavetables->raw_waveforms[SINE_WAVE][OSC3] = (TJBox_Float32*)properties->sine_native_object;
        wavetables->wavetable_select[SINE_WAVE][OSC1] = properties->osc_mode;
        wavetables->wavetable_select[SINE_WAVE][OSC2] = properties->osc_mode;
        wavetables->wavetable_select[SINE_WAVE][OSC3] = properties->osc_mode;
    }
}

void dsp_t::tri_native_object_change(void) {
    if (properties->tri_native_object != NULL) {
        wavetables->raw_waveforms[TRI_WAVE][OSC1] = (TJBox_Float32*)properties->tri_native_object;
        wavetables->raw_waveforms[TRI_WAVE][OSC2] = (TJBox_Float32*)properties->tri_native_object;
        wavetables->raw_waveforms[TRI_WAVE][OSC3] = (TJBox_Float32*)properties->tri_native_object;
        wavetables->wavetable_select[TRI_WAVE][OSC1] = properties->osc_mode;
        wavetables->wavetable_select[TRI_WAVE][OSC2] = properties->osc_mode;
        wavetables->wavetable_select[TRI_WAVE][OSC3] = properties->osc_mode;
    }
}

void dsp_t::saw_native_object_change(void) {
    if (properties->saw_native_object != NULL) {
        wavetables->raw_waveforms[SAW_WAVE][OSC1] = (TJBox_Float32*)properties->saw_native_object;
        wavetables->raw_waveforms[SAW_WAVE][OSC2] = (TJBox_Float32*)properties->saw_native_object;
        wavetables->raw_waveforms[SAW_WAVE][OSC3] = (TJBox_Float32*)properties->saw_native_object;
        wavetables->wavetable_select[SAW_WAVE][OSC1] = properties->osc_mode;
        wavetables->wavetable_select[SAW_WAVE][OSC2] = properties->osc_mode;
        wavetables->wavetable_select[SAW_WAVE][OSC3] = properties->osc_mode;
    }
}

void dsp_t::rect_native_object_change(void) {
    if (properties->rect_native_object != NULL) {
        wavetables->raw_waveforms[RECT_WAVE][OSC1] = (TJBox_Float32*)properties->rect_native_object;
        wavetables->raw_waveforms[RECT_WAVE][OSC2] = (TJBox_Float32*)properties->rect_native_object;
        wavetables->raw_waveforms[RECT_WAVE][OSC3] = (TJBox_Float32*)properties->rect_native_object;
        wavetables->wavetable_select[RECT_WAVE][OSC1] = properties->osc_mode;
        wavetables->wavetable_select[RECT_WAVE][OSC2] = properties->osc_mode;
        wavetables->wavetable_select[RECT_WAVE][OSC3] = properties->osc_mode;
    }
}

void dsp_t::var_native_object_change(void) {
    if (properties->var_native_object != NULL) {
        wavetables->raw_waveforms[VK_1_WAVE][OSC1] = (TJBox_Float32*)properties->var_native_object;
        wavetables->raw_waveforms[VK_1_WAVE][OSC2] = (TJBox_Float32*)properties->var_native_object;
        wavetables->raw_waveforms[VK_1_WAVE][OSC3] = (TJBox_Float32*)properties->var_native_object;
        wavetables->wavetable_select[VK_1_WAVE][OSC1] = properties->osc_mode;
        wavetables->wavetable_select[VK_1_WAVE][OSC2] = properties->osc_mode;
        wavetables->wavetable_select[VK_1_WAVE][OSC3] = properties->osc_mode;
    }
}

void dsp_t::reset(void) {
    for (int i = 0; i < NUM_VOICES; i++) {
        voices[i]->held = false;
        voices[i]->is_on = false;
        voices[i]->is_fresh = false;
        voices[i]->reset_envelopes();
        voices[i]->reset_midi_num();
        voices[i]->reset_oscillators();
        voices[i]->reset_drift();
        voices[i]->reset_random();
    }
    for (int i = 0; i < NUM_MIDI_NOTES; i++) {
        note_list[i].is_on = false;
    }
    lfos->reset();
    effects->reset();
    
    // reset randomness
}

void dsp_t::init(dsp_t const *const prev) {
    if (prev) {
    }
}

void dsp_t::note(int start_index, int midi_num, int velocity) {
    if (velocity > 0) {
        note_on_array[midi_num].change = true;
        note_on_array[midi_num].velocity = velocity;
        note_on_array[midi_num].start_index = start_index;
    }
    else {
        note_off_array[midi_num].change = true;
        note_off_array[midi_num].velocity = velocity;
        note_off_array[midi_num].start_index = start_index;
    }
    note_changed = true;
}

void dsp_t::transport(TJBox_Float32 play_position) {
    if (play_position == 0) {
    }
}

void dsp_t::process_gate_note(void) {
    // Note and gate
    bool polygate_valid = false;
    if (properties->cv_in_gate_connected && properties->cv_in_gate_value < 0) {
        if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_gate_value) == 1) {
            polygate_valid = true;
        }
    }
    else {
        polycv_receiver->reset_gate_handshake();
    }
    bool polynote_valid = false;
    if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
        if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
            polynote_valid = true;
        }
    }
    else {
        polycv_receiver->reset_note_handshake();
    }
    if (polygate_valid && polynote_valid) {
        // PolyCV
        PolyCV_event_t my_event;
        polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_note_value, (TJBox_Float32)properties->cv_in_gate_value);
        while (polycv_receiver->pop_event(&my_event)) {
            // Process Event
            WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
            note_change(my_event.note, my_event.gate);
        }
    }
    else {
        if (properties->cv_in_gate_connected && properties->cv_in_gate_value >= 0) {
            bool velocity_to_nonzero = false;
            int midi_num = 60;
            if (properties->cv_in_note_connected) {
                midi_num = (int)(properties->cv_in_note_value*127.0 + 0.5);
            }
            if (properties->cv_in_gate_value != gate_value_prev) {
                int velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
                int velocity_prev = (int)(gate_value_prev*127.0 + 0.5);
                if (velocity == 0) {
                    note_change(-1, 0);
                }
                else if (velocity_prev == 0) {
                    note_change(midi_num, velocity);
                    velocity_to_nonzero = true;
                }
                else {
                    routing->velocity[cur_voice] = velocity;
                }
                gate_value_prev = properties->cv_in_gate_value;
            }
            if (properties->cv_in_note_value >= 0 && midi_num != cv_midi_num_prev && !velocity_to_nonzero) {
                int velocity = 127;
                if (properties->cv_in_gate_connected) {
                    velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
                }
                note_change(midi_num, velocity);
            }
            cv_midi_num_prev = midi_num;
        }
        else if (gate_value_prev != 0.0) {
            note_change(-1, 0);
            gate_value_prev = 0.0;
        }
    }
    if (!polygate_valid && polygate_valid_prev) {
        note_change(-1, 0);
    }
    if (!polynote_valid && polynote_valid_prev) {
        note_change(-1, 0);
    }
    polygate_valid_prev = polygate_valid;
    polynote_valid_prev = polynote_valid;
}

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
    int polyphony = 1;
    if (properties->polyphony == POLYPHONY_2_VOICE) {
        polyphony = 2;
    }
    else if (properties->polyphony == POLYPHONY_3_VOICE) {
        polyphony = 3;
    }
    else if (properties->polyphony == POLYPHONY_4_VOICE) {
        polyphony = 4;
    }
    else if (properties->polyphony == POLYPHONY_5_VOICE) {
        polyphony = 5;
    }
    else if (properties->polyphony == POLYPHONY_6_VOICE) {
        polyphony = 6;
    }
    if (properties->polyphony == POLYPHONY_MODULAR) {
        voices[0]->is_on = true;
    }
    // shut off extra voices
    for (int i = polyphony; i < NUM_VOICES; i++) {
        if (voices[i]->is_on) {
            voices[i]->held = false;
            voices[i]->is_on = false;
            voices[i]->update_envelopes();
        }
    }
    process_gate_note();
    double rho = (double)properties->system_sample_rate/INTERNAL_SAMPLE_RATE;
    // Oscillator Frequency
    if (properties->audio_in_osc1_frequency_connected || properties->audio_in_osc2_frequency_connected || properties->audio_in_osc3_frequency_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_osc1_frequency_connected) {
                sample[OSC1] = input_buffers[AUDIO_IN_OSC1_FREQUENCY][i];
            }
            if (properties->audio_in_osc2_frequency_connected) {
                sample[OSC2] = input_buffers[AUDIO_IN_OSC2_FREQUENCY][i];
            }
            if (properties->audio_in_osc3_frequency_connected) {
                sample[OSC3] = input_buffers[AUDIO_IN_OSC3_FREQUENCY][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_freq_input->pushSample(sample);
            }
            else {
                out_samples_osc_freq_input->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_osc_freq_input->ccrma(in_samples_osc_freq_input, out_samples_osc_freq_input, 1/rho, true);
        }
    }
    // Oscillator FM
    if (properties->audio_in_osc1_linear_fm_connected || properties->audio_in_osc2_linear_fm_connected || properties->audio_in_osc3_linear_fm_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_osc1_linear_fm_connected) {
                sample[OSC1] = input_buffers[AUDIO_IN_OSC1_LINEAR_FM][i];
            }
            if (properties->audio_in_osc2_linear_fm_connected) {
                sample[OSC2] = input_buffers[AUDIO_IN_OSC2_LINEAR_FM][i];
            }
            if (properties->audio_in_osc3_linear_fm_connected) {
                sample[OSC3] = input_buffers[AUDIO_IN_OSC3_LINEAR_FM][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_fm_input->pushSample(sample);
            }
            else {
                out_samples_osc_fm_input->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_osc_fm_input->ccrma(in_samples_osc_fm_input, out_samples_osc_fm_input, 1/rho, true);
        }
    }
    // Oscillator Shape
    if (properties->audio_in_osc1_shape_connected || properties->audio_in_osc2_shape_connected || properties->audio_in_osc3_shape_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_osc1_shape_connected) {
                sample[OSC1] = input_buffers[AUDIO_IN_OSC1_SHAPE][i];
            }
            if (properties->audio_in_osc2_shape_connected) {
                sample[OSC2] = input_buffers[AUDIO_IN_OSC2_SHAPE][i];
            }
            if (properties->audio_in_osc3_shape_connected) {
                sample[OSC3] = input_buffers[AUDIO_IN_OSC3_SHAPE][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_shape_input->pushSample(sample);
            }
            else {
                out_samples_osc_shape_input->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_osc_shape_input->ccrma(in_samples_osc_shape_input, out_samples_osc_shape_input, 1/rho, true);
        }
    }
    // Filter Inputs
    if (properties->audio_in_filter_frequency_connected || properties->audio_in_filter_resonance_connected || properties->audio_in_filter_signal_1_connected || properties->audio_in_filter_signal_2_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_filter_frequency_connected) {
                sample[FILTER_IN_FREQUENCY] = input_buffers[AUDIO_IN_FILTER_FREQUENCY][i];
            }
            if (properties->audio_in_filter_resonance_connected) {
                sample[FILTER_IN_RESONANCE] = input_buffers[AUDIO_IN_FILTER_RESONANCE][i];
            }
            if (properties->audio_in_filter_signal_1_connected) {
                sample[FILTER_IN_SIGNAL_1] = input_buffers[AUDIO_IN_FILTER_SIGNAL_1][i];
            }
            if (properties->audio_in_filter_signal_2_connected) {
                sample[FILTER_IN_SIGNAL_2] = input_buffers[AUDIO_IN_FILTER_SIGNAL_2][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_filter_inputs->pushSample(sample);
            }
            else {
                out_samples_filter_inputs->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_filter_inputs->ccrma(in_samples_filter_inputs, out_samples_filter_inputs, 1/rho, true);
        }
    }
    // Amp Inputs
    if (properties->audio_in_amp_control_connected || properties->audio_in_amp_pan_connected || properties->audio_in_amp_signal_1_connected || properties->audio_in_amp_signal_2_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_amp_control_connected) {
                sample[AMP_IN_CONTROL] = input_buffers[AUDIO_IN_AMP_CONTROL][i];
            }
            if (properties->audio_in_amp_pan_connected) {
                sample[AMP_IN_PAN] = input_buffers[AUDIO_IN_AMP_PAN][i];
            }
            if (properties->audio_in_amp_signal_1_connected) {
                sample[AMP_IN_SIGNAL_1] = input_buffers[AUDIO_IN_AMP_SIGNAL_1][i];
            }
            if (properties->audio_in_amp_signal_2_connected) {
                sample[AMP_IN_SIGNAL_2] = input_buffers[AUDIO_IN_AMP_SIGNAL_2][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_amp_inputs->pushSample(sample);
            }
            else {
                out_samples_amp_inputs->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_amp_inputs->ccrma(in_samples_amp_inputs, out_samples_amp_inputs, 1/rho, true);
        }
    }
    // General Inputs 1-4
    if (properties->audio_in_general_1_connected || properties->audio_in_general_2_connected || properties->audio_in_general_3_connected || properties->audio_in_general_4_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_general_1_connected) {
                sample[IN_1] = input_buffers[AUDIO_IN_GENERAL_1][i];
            }
            if (properties->audio_in_general_2_connected) {
                sample[IN_2] = input_buffers[AUDIO_IN_GENERAL_2][i];
            }
            if (properties->audio_in_general_3_connected) {
                sample[IN_3] = input_buffers[AUDIO_IN_GENERAL_3][i];
            }
            if (properties->audio_in_general_4_connected) {
                sample[IN_4] = input_buffers[AUDIO_IN_GENERAL_4][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_general_1_4_inputs->pushSample(sample);
            }
            else {
                out_samples_general_1_4_inputs->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_general_1_4_inputs->ccrma(in_samples_general_1_4_inputs, out_samples_general_1_4_inputs, 1/rho, true);
        }
    }
    // General Inputs 5-6
    if (properties->audio_in_general_5_connected || properties->audio_in_general_6_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_general_5_connected) {
                sample[IN_5] = input_buffers[AUDIO_IN_GENERAL_5][i];
            }
            if (properties->audio_in_general_6_connected) {
                sample[IN_6] = input_buffers[AUDIO_IN_GENERAL_6][i];
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_general_5_6_inputs->pushSample(sample);
            }
            else {
                out_samples_general_5_6_inputs->pushSample(sample);
            }
        }
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            resampler_general_5_6_inputs->ccrma(in_samples_general_5_6_inputs, out_samples_general_5_6_inputs, 1/rho, true);
        }
    }
    if (osc_connection_change()) {
        my_counter = 0;
    }
    while (1) {
        int offset = out_samples_amp->offset();
		if (my_counter % USE_COUNTERS_DIVIDER == 0) {
            wavetables->decrement_use_counters();
        }
        // Oscillator Frequency
        if (properties->audio_in_osc1_frequency_connected || properties->audio_in_osc2_frequency_connected || properties->audio_in_osc3_frequency_connected) {
            if (out_samples_osc_freq_input->offset() > 0) {
                routing->set_osc_frequency_input(out_samples_osc_freq_input->popSample());
            }
        }
        else {
            routing->set_osc_frequency_input(zeros);
        }
        // Oscillator FM
        if (properties->audio_in_osc1_linear_fm_connected || properties->audio_in_osc2_linear_fm_connected || properties->audio_in_osc3_linear_fm_connected) {
            if (out_samples_osc_fm_input->offset() > 0) {
                routing->set_osc_fm_input(out_samples_osc_fm_input->popSample());
            }
        }
        else {
            routing->set_osc_fm_input(zeros);
        }
        // Oscillator Shape
        if (properties->audio_in_osc1_shape_connected || properties->audio_in_osc2_shape_connected || properties->audio_in_osc3_shape_connected) {
            if (out_samples_osc_shape_input->offset() > 0) {
                routing->set_osc_shape_input(out_samples_osc_shape_input->popSample());
            }
        }
        else {
            routing->set_osc_shape_input(zeros);
        }
        // Filter Inputs
        if (properties->audio_in_filter_frequency_connected || properties->audio_in_filter_resonance_connected || properties->audio_in_filter_signal_1_connected || properties->audio_in_filter_signal_2_connected) {
            if (out_samples_filter_inputs->offset() > 0) {
                routing->set_filter_inputs(out_samples_filter_inputs->popSample());
            }
        }
        else {
            routing->set_filter_inputs(zeros);
        }
        // Amp Inputs
        if (properties->audio_in_amp_control_connected || properties->audio_in_amp_pan_connected || properties->audio_in_amp_signal_1_connected || properties->audio_in_amp_signal_2_connected) {
            if (out_samples_amp_inputs->offset() > 0) {
                routing->set_amp_inputs(out_samples_amp_inputs->popSample());
            }
        }
        else {
            routing->set_amp_inputs(zeros);
        }
        // General Inputs 1-4
        if (properties->audio_in_general_1_connected || properties->audio_in_general_2_connected || properties->audio_in_general_3_connected || properties->audio_in_general_4_connected) {
            if (out_samples_general_1_4_inputs->offset() > 0) {
                routing->set_general_1_4_inputs(out_samples_general_1_4_inputs->popSample());
            }
        }
        else {
            routing->set_general_1_4_inputs(zeros);
        }
        // General Inputs 5-6
        if (properties->audio_in_general_5_connected || properties->audio_in_general_6_connected) {
            if (out_samples_general_5_6_inputs->offset() > 0) {
                routing->set_general_5_6_inputs(out_samples_general_5_6_inputs->popSample());
            }
        }
        else {
            routing->set_general_5_6_inputs(zeros);
        }
        process_notes(out_samples_amp->offset());
        for (int voice = 0; voice < polyphony; voice++) {
            voices[voice]->tick(my_counter);
        }
        // Oscillator Sine
        if (properties->audio_out_osc1_sine_connected || properties->cv_out_osc1_sine_connected ||
            properties->audio_out_osc2_sine_connected || properties->cv_out_osc2_sine_connected ||
            properties->audio_out_osc3_sine_connected || properties->cv_out_osc3_sine_connected ) {
            float4x32 sample = zeros;
            if (voices[cur_voice]->is_on) {
                sample = routing->get_osc_output(SINE_WAVE, cur_voice);
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_waves[SINE_WAVE]->pushSample(sample);
                out_resampler->ccrma(in_samples_osc_waves[SINE_WAVE], out_samples_osc_waves[SINE_WAVE], rho, false);
            }
            else {
                out_samples_osc_waves[SINE_WAVE]->pushSample(sample);
            }
            offset = my_fmin(offset, out_samples_osc_waves[SINE_WAVE]->offset());
        }
        // Oscillator Triangular
        if (properties->audio_out_osc1_triangular_connected || properties->cv_out_osc1_triangular_connected ||
            properties->audio_out_osc2_triangular_connected || properties->cv_out_osc2_triangular_connected ||
            properties->audio_out_osc3_triangular_connected || properties->cv_out_osc3_triangular_connected ) {
            float4x32 sample = zeros;
            if (voices[cur_voice]->is_on) {
                sample = routing->get_osc_output(TRI_WAVE, cur_voice);
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_waves[TRI_WAVE]->pushSample(sample);
                out_resampler->ccrma(in_samples_osc_waves[TRI_WAVE], out_samples_osc_waves[TRI_WAVE], rho, false);
            }
            else {
                out_samples_osc_waves[TRI_WAVE]->pushSample(sample);
            }
            offset = my_fmin(offset, out_samples_osc_waves[TRI_WAVE]->offset());
        }
        // Oscillator Sawtooth
        if (properties->audio_out_osc1_sawtooth_connected || properties->cv_out_osc1_sawtooth_connected ||
            properties->audio_out_osc2_sawtooth_connected || properties->cv_out_osc2_sawtooth_connected ||
            properties->audio_out_osc3_sawtooth_connected || properties->cv_out_osc3_sawtooth_connected ) {
            float4x32 sample = zeros;
            if (voices[cur_voice]->is_on) {
                sample = routing->get_osc_output(SAW_WAVE, cur_voice);
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_waves[SAW_WAVE]->pushSample(sample);
                out_resampler->ccrma(in_samples_osc_waves[SAW_WAVE], out_samples_osc_waves[SAW_WAVE], rho, false);
            }
            else {
                out_samples_osc_waves[SAW_WAVE]->pushSample(sample);
            }
            offset = my_fmin(offset, out_samples_osc_waves[SAW_WAVE]->offset());
        }
        // Oscillator Rectangular
        if (properties->audio_out_osc1_rectangular_connected || properties->cv_out_osc1_rectangular_connected ||
            properties->audio_out_osc2_rectangular_connected || properties->cv_out_osc2_rectangular_connected ||
            properties->audio_out_osc3_rectangular_connected || properties->cv_out_osc3_rectangular_connected ) {
            float4x32 sample = zeros;
            if (voices[cur_voice]->is_on) {
                sample = routing->get_osc_output(RECT_WAVE, cur_voice);
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_waves[RECT_WAVE]->pushSample(sample);
                out_resampler->ccrma(in_samples_osc_waves[RECT_WAVE], out_samples_osc_waves[RECT_WAVE], rho, false);
            }
            else {
                out_samples_osc_waves[RECT_WAVE]->pushSample(sample);
            }
            offset = my_fmin(offset, out_samples_osc_waves[RECT_WAVE]->offset());
        }
        // Oscillator VK-1
        if (properties->audio_out_osc1_variable_connected || properties->cv_out_osc1_variable_connected ||
            properties->audio_out_osc2_variable_connected || properties->cv_out_osc2_variable_connected ||
            properties->audio_out_osc3_variable_connected || properties->cv_out_osc3_variable_connected ) {
            float4x32 sample = zeros;
            if (voices[cur_voice]->is_on) {
                sample = routing->get_osc_output(VK_1_WAVE, cur_voice);
            }
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_osc_waves[VK_1_WAVE]->pushSample(sample);
                out_resampler->ccrma(in_samples_osc_waves[VK_1_WAVE], out_samples_osc_waves[VK_1_WAVE], rho, false);
            }
            else {
                out_samples_osc_waves[VK_1_WAVE]->pushSample(sample);
            }
            offset = my_fmin(offset, out_samples_osc_waves[VK_1_WAVE]->offset());
        }
        // Mod Bus
        if (properties->audio_out_mod_bus_1_connected || properties->cv_out_mod_bus_1_connected ||
            properties->audio_out_mod_bus_2_connected || properties->cv_out_mod_bus_2_connected) {
            TJBox_Float32 mod_bus_1 = routing->get_matrix_output(MIX1_SELECTION_MOD_BUS_1, 100.0f, cur_voice)[0];
            TJBox_Float32 mod_bus_2 = routing->get_matrix_output(MIX1_SELECTION_MOD_BUS_2, 100.0f, cur_voice)[0];
            float4x32 signal = zeros;
            signal[0] = mod_bus_1;
            signal[1] = mod_bus_2;
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_mod_bus->pushSample(signal);
                out_resampler->ccrma(in_samples_mod_bus, out_samples_mod_bus, rho, false);
            }
            else {
                out_samples_mod_bus->pushSample(signal);
            }
            offset = my_fmin(offset, out_samples_mod_bus->offset());
        }
        // Mixer/Filters
        if (properties->audio_out_mixer_1_connected || properties->cv_out_mixer_1_connected ||
            properties->audio_out_mixer_2_connected || properties->cv_out_mixer_2_connected ||
            properties->audio_out_filter_1_connected || properties->audio_out_filter_2_connected) {
            float4x32 mixer = routing->get_matrix_output(MIX1_SELECTION_MIXER, 100.0f, cur_voice);
            float4x32 filters = routing->get_matrix_output(MIX1_SELECTION_FILTERS, 100.0f, cur_voice);
            float4x32 signal = mixer;
            signal[2] = filters[0];
            signal[3] = filters[1];
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_mixer_filters->pushSample(signal);
                out_resampler->ccrma(in_samples_mixer_filters, out_samples_mixer_filters, rho, false);
            }
            else {
                out_samples_mixer_filters->pushSample(signal);
            }
            offset = my_fmin(offset, out_samples_mixer_filters->offset());
        }
        // Amp
        if (true) {
            float4x32 amp_vec = {0.0, 0.0, 0.0, 0.0};
            for (int voice = 0; voice < polyphony; voice++) {
                amp_vec += routing->get_matrix_output(MIX1_SELECTION_AMP, 100.0f, voice);
            }
            amp_vec = effects->tick(amp_vec);
            if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
                in_samples_amp->pushSample(amp_vec);
                out_resampler->ccrma(in_samples_amp, out_samples_amp, rho, true);
            }
            else {
                out_samples_amp->pushSample(amp_vec);
            }
            offset = my_fmin(offset, out_samples_amp->offset());
        }
        lfos->waveform_tick();
        ((data_t *const)properties)->tick(6, INTERNAL_SAMPLE_RATE/44100.0f);
        my_counter++;
        my_counter %= MY_COUNTER_MOD;
        if (offset >= batch_size) {
            break;
        }
    }
    process_notes(out_samples_amp->offset()); // needed if offset skips values
    note_changed = false;
    
    // Oscillator Sine
    if (properties->audio_out_osc1_sine_connected || properties->cv_out_osc1_sine_connected ||
        properties->audio_out_osc2_sine_connected || properties->cv_out_osc2_sine_connected ||
        properties->audio_out_osc3_sine_connected || properties->cv_out_osc3_sine_connected ) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_osc_waves[SINE_WAVE]->popSample();
            output_buffers[AUDIO_OUT_OSC1_SINE][i] = sample[OSC1];
            output_buffers[AUDIO_OUT_OSC2_SINE][i] = sample[OSC2];
            output_buffers[AUDIO_OUT_OSC3_SINE][i] = sample[OSC3];
        }
        outputs->cv_out_osc1_sine = output_buffers[AUDIO_OUT_OSC1_SINE][0];
        outputs->cv_out_osc2_sine = output_buffers[AUDIO_OUT_OSC2_SINE][0];
        outputs->cv_out_osc3_sine = output_buffers[AUDIO_OUT_OSC3_SINE][0];
    }
    // Oscillator Triangular
    if (properties->audio_out_osc1_triangular_connected || properties->cv_out_osc1_triangular_connected ||
        properties->audio_out_osc2_triangular_connected || properties->cv_out_osc2_triangular_connected ||
        properties->audio_out_osc3_triangular_connected || properties->cv_out_osc3_triangular_connected ) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_osc_waves[TRI_WAVE]->popSample();
            output_buffers[AUDIO_OUT_OSC1_TRIANGULAR][i] = sample[OSC1];
            output_buffers[AUDIO_OUT_OSC2_TRIANGULAR][i] = sample[OSC2];
            output_buffers[AUDIO_OUT_OSC3_TRIANGULAR][i] = sample[OSC3];
        }
        outputs->cv_out_osc1_triangular = output_buffers[AUDIO_OUT_OSC1_TRIANGULAR][0];
        outputs->cv_out_osc2_triangular = output_buffers[AUDIO_OUT_OSC2_TRIANGULAR][0];
        outputs->cv_out_osc3_triangular = output_buffers[AUDIO_OUT_OSC3_TRIANGULAR][0];
    }
    // Oscillator Sawtooth
    if (properties->audio_out_osc1_sawtooth_connected || properties->cv_out_osc1_sawtooth_connected ||
        properties->audio_out_osc2_sawtooth_connected || properties->cv_out_osc2_sawtooth_connected ||
        properties->audio_out_osc3_sawtooth_connected || properties->cv_out_osc3_sawtooth_connected ) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_osc_waves[SAW_WAVE]->popSample();
            output_buffers[AUDIO_OUT_OSC1_SAWTOOTH][i] = sample[OSC1];
            output_buffers[AUDIO_OUT_OSC2_SAWTOOTH][i] = sample[OSC2];
            output_buffers[AUDIO_OUT_OSC3_SAWTOOTH][i] = sample[OSC3];
        }
        outputs->cv_out_osc1_sawtooth = output_buffers[AUDIO_OUT_OSC1_SAWTOOTH][0];
        outputs->cv_out_osc2_sawtooth = output_buffers[AUDIO_OUT_OSC2_SAWTOOTH][0];
        outputs->cv_out_osc3_sawtooth = output_buffers[AUDIO_OUT_OSC3_SAWTOOTH][0];
    }
    // Oscillator Rectangular
    if (properties->audio_out_osc1_rectangular_connected || properties->cv_out_osc1_rectangular_connected ||
        properties->audio_out_osc2_rectangular_connected || properties->cv_out_osc2_rectangular_connected ||
        properties->audio_out_osc3_rectangular_connected || properties->cv_out_osc3_rectangular_connected ) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_osc_waves[RECT_WAVE]->popSample();
            output_buffers[AUDIO_OUT_OSC1_RECTANGULAR][i] = sample[OSC1];
            output_buffers[AUDIO_OUT_OSC2_RECTANGULAR][i] = sample[OSC2];
            output_buffers[AUDIO_OUT_OSC3_RECTANGULAR][i] = sample[OSC3];
        }
        outputs->cv_out_osc1_rectangular = output_buffers[AUDIO_OUT_OSC1_RECTANGULAR][0];
        outputs->cv_out_osc2_rectangular = output_buffers[AUDIO_OUT_OSC2_RECTANGULAR][0];
        outputs->cv_out_osc3_rectangular = output_buffers[AUDIO_OUT_OSC3_RECTANGULAR][0];
    }
    // Oscillator VK-1
    if (properties->audio_out_osc1_variable_connected || properties->cv_out_osc1_variable_connected ||
        properties->audio_out_osc2_variable_connected || properties->cv_out_osc2_variable_connected ||
        properties->audio_out_osc3_variable_connected || properties->cv_out_osc3_variable_connected ) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_osc_waves[VK_1_WAVE]->popSample();
            output_buffers[AUDIO_OUT_OSC1_VARIABLE][i] = sample[OSC1];
            output_buffers[AUDIO_OUT_OSC2_VARIABLE][i] = sample[OSC2];
            output_buffers[AUDIO_OUT_OSC3_VARIABLE][i] = sample[OSC3];
        }
        outputs->cv_out_osc1_variable = output_buffers[AUDIO_OUT_OSC1_VARIABLE][0];
        outputs->cv_out_osc2_variable = output_buffers[AUDIO_OUT_OSC2_VARIABLE][0];
        outputs->cv_out_osc3_variable = output_buffers[AUDIO_OUT_OSC3_VARIABLE][0];
    }
    // Mod Bus
    if (properties->audio_out_mod_bus_1_connected || properties->cv_out_mod_bus_1_connected ||
        properties->audio_out_mod_bus_2_connected || properties->cv_out_mod_bus_2_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_mod_bus->popSample();
            output_buffers[AUDIO_OUT_MOD_BUS_1][i] = sample[0];
            output_buffers[AUDIO_OUT_MOD_BUS_2][i] = sample[1];
        }
        outputs->cv_out_mod_bus_1 = output_buffers[AUDIO_OUT_MOD_BUS_1][0];
        outputs->cv_out_mod_bus_2 = output_buffers[AUDIO_OUT_MOD_BUS_2][0];
    }
    // Mixer/Filters
    if (properties->audio_out_mixer_1_connected || properties->cv_out_mixer_1_connected ||
        properties->audio_out_mixer_2_connected || properties->cv_out_mixer_2_connected ||
        properties->audio_out_filter_1_connected || properties->audio_out_filter_2_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_mixer_filters->popSample();
            output_buffers[AUDIO_OUT_MIXER_1][i] = sample[0];
            output_buffers[AUDIO_OUT_MIXER_2][i] = sample[1];
            output_buffers[AUDIO_OUT_FILTER_1][i] = sample[2];
            output_buffers[AUDIO_OUT_FILTER_2][i] = sample[3];
        }
        outputs->cv_out_mixer_1 = output_buffers[AUDIO_OUT_MIXER_1][0];
        outputs->cv_out_mixer_2 = output_buffers[AUDIO_OUT_MIXER_2][0];
    }
    // Noise
    if (properties->audio_out_pink_noise_connected) {
        for (int i = 0; i < batch_size; i++) {
            TJBox_Float32 pink_noise_sample = pink_filter->tick(noise->tick());
            output_buffers[AUDIO_OUT_PINK_NOISE][i] = pink_noise_sample;
        }
    }
    if (properties->audio_out_white_noise_connected) {
        for (int i = 0; i < batch_size; i++) {
            TJBox_Float32 white_noise_sample = noise->tick();
            output_buffers[AUDIO_OUT_WHITE_NOISE][i] = white_noise_sample;
        }
    }
    // Amp
    if (true) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = out_samples_amp->popSample();
            output_buffers[AUDIO_OUT_AMP_1][i] = sample[0];
            output_buffers[AUDIO_OUT_AMP_2][i] = sample[1];
        }
        outputs->cv_out_amp_1 = output_buffers[AUDIO_OUT_AMP_1][0];
        outputs->cv_out_amp_2 = output_buffers[AUDIO_OUT_AMP_2][0];
    }
    
    // CV Outputs
    // EG 1
    outputs->cv_out_envelope_1 = routing->get_matrix_output(MIX1_SELECTION_EG_1, 100.0f, cur_voice)[0];
    
    // EG 2
    outputs->cv_out_envelope_2 = routing->get_matrix_output(MIX1_SELECTION_EG_2, 100.0f, cur_voice)[0];
    
    // LFO 1
    outputs->cv_out_lfo_1_sine = routing->get_matrix_output(MIX1_SELECTION_LFO1_SINE, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_tri = routing->get_matrix_output(MIX1_SELECTION_LFO1_TRI, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_ramp = routing->get_matrix_output(MIX1_SELECTION_LFO1_RAMP, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_saw = routing->get_matrix_output(MIX1_SELECTION_LFO1_SAW, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_sqr = routing->get_matrix_output(MIX1_SELECTION_LFO1_SQR, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_sh_1 = routing->get_matrix_output(MIX1_SELECTION_LFO1_SH_1, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_1_sh_2 = routing->get_matrix_output(MIX1_SELECTION_LFO1_SH_2, 100.0f, cur_voice)[0];
    
    // LFO 2
    outputs->cv_out_lfo_2_sine = routing->get_matrix_output(MIX1_SELECTION_LFO2_SINE, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_tri = routing->get_matrix_output(MIX1_SELECTION_LFO2_TRI, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_ramp = routing->get_matrix_output(MIX1_SELECTION_LFO2_RAMP, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_saw = routing->get_matrix_output(MIX1_SELECTION_LFO2_SAW, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_sqr = routing->get_matrix_output(MIX1_SELECTION_LFO2_SQR, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_sh_1 = routing->get_matrix_output(MIX1_SELECTION_LFO2_SH_1, 100.0f, cur_voice)[0];
    outputs->cv_out_lfo_2_sh_2 = routing->get_matrix_output(MIX1_SELECTION_LFO2_SH_2, 100.0f, cur_voice)[0];
    
    // Note On lamp
    outputs->note_on = 0;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        if (voices[voice]->held) {
            outputs->note_on = 10;
        }
    }
}

bool dsp_t::osc_connection_change(void) {
    bool change = false;
    if (properties->audio_out_osc1_sine_connected != audio_out_osc1_sine_connected_prev ||
        properties->audio_out_osc2_sine_connected != audio_out_osc2_sine_connected_prev ||
        properties->audio_out_osc3_sine_connected != audio_out_osc3_sine_connected_prev ||
       
        properties->audio_out_osc1_triangular_connected != audio_out_osc1_triangular_connected_prev ||
        properties->audio_out_osc2_triangular_connected != audio_out_osc2_triangular_connected_prev ||
        properties->audio_out_osc3_triangular_connected != audio_out_osc3_triangular_connected_prev ||
       
        properties->audio_out_osc1_sawtooth_connected != audio_out_osc1_sawtooth_connected_prev ||
        properties->audio_out_osc2_sawtooth_connected != audio_out_osc2_sawtooth_connected_prev ||
        properties->audio_out_osc3_sawtooth_connected != audio_out_osc3_sawtooth_connected_prev ||
       
        properties->audio_out_osc1_rectangular_connected != audio_out_osc1_rectangular_connected_prev ||
        properties->audio_out_osc2_rectangular_connected != audio_out_osc2_rectangular_connected_prev ||
        properties->audio_out_osc3_rectangular_connected != audio_out_osc3_rectangular_connected_prev ||
       
        properties->audio_out_osc1_variable_connected != audio_out_osc1_variable_connected_prev ||
        properties->audio_out_osc2_variable_connected != audio_out_osc2_variable_connected_prev ||
        properties->audio_out_osc3_variable_connected != audio_out_osc3_variable_connected_prev ||
       
        properties->cv_out_osc1_sine_connected != cv_out_osc1_sine_connected_prev ||
        properties->cv_out_osc2_sine_connected != cv_out_osc2_sine_connected_prev ||
        properties->cv_out_osc3_sine_connected != cv_out_osc3_sine_connected_prev ||
       
        properties->cv_out_osc1_triangular_connected != cv_out_osc1_triangular_connected_prev ||
        properties->cv_out_osc2_triangular_connected != cv_out_osc2_triangular_connected_prev ||
        properties->cv_out_osc3_triangular_connected != cv_out_osc3_triangular_connected_prev ||
       
        properties->cv_out_osc1_sawtooth_connected != cv_out_osc1_sawtooth_connected_prev ||
        properties->cv_out_osc2_sawtooth_connected != cv_out_osc2_sawtooth_connected_prev ||
        properties->cv_out_osc3_sawtooth_connected != cv_out_osc3_sawtooth_connected_prev ||
       
        properties->cv_out_osc1_rectangular_connected != cv_out_osc1_rectangular_connected_prev ||
        properties->cv_out_osc2_rectangular_connected != cv_out_osc2_rectangular_connected_prev ||
        properties->cv_out_osc3_rectangular_connected != cv_out_osc3_rectangular_connected_prev ||
       
        properties->cv_out_osc1_variable_connected != cv_out_osc1_variable_connected_prev ||
        properties->cv_out_osc2_variable_connected != cv_out_osc2_variable_connected_prev ||
        properties->cv_out_osc3_variable_connected != cv_out_osc3_variable_connected_prev) {
        change = true;
    }
    audio_out_osc1_sine_connected_prev = properties->audio_out_osc1_sine_connected;
    audio_out_osc2_sine_connected_prev = properties->audio_out_osc2_sine_connected;
    audio_out_osc3_sine_connected_prev = properties->audio_out_osc3_sine_connected;
    
    audio_out_osc1_triangular_connected_prev = properties->audio_out_osc1_triangular_connected;
    audio_out_osc2_triangular_connected_prev = properties->audio_out_osc2_triangular_connected;
    audio_out_osc3_triangular_connected_prev = properties->audio_out_osc3_triangular_connected;
    
    audio_out_osc1_sawtooth_connected_prev = properties->audio_out_osc1_sawtooth_connected;
    audio_out_osc2_sawtooth_connected_prev = properties->audio_out_osc2_sawtooth_connected;
    audio_out_osc3_sawtooth_connected_prev = properties->audio_out_osc3_sawtooth_connected;
    
    audio_out_osc1_rectangular_connected_prev = properties->audio_out_osc1_rectangular_connected;
    audio_out_osc2_rectangular_connected_prev = properties->audio_out_osc2_rectangular_connected;
    audio_out_osc3_rectangular_connected_prev = properties->audio_out_osc3_rectangular_connected;
    
    audio_out_osc1_variable_connected_prev = properties->audio_out_osc1_variable_connected;
    audio_out_osc2_variable_connected_prev = properties->audio_out_osc2_variable_connected;
    audio_out_osc3_variable_connected_prev = properties->audio_out_osc3_variable_connected;
    
    cv_out_osc1_sine_connected_prev = properties->cv_out_osc1_sine_connected;
    cv_out_osc2_sine_connected_prev = properties->cv_out_osc2_sine_connected;
    cv_out_osc3_sine_connected_prev = properties->cv_out_osc3_sine_connected;
    
    cv_out_osc1_triangular_connected_prev = properties->cv_out_osc1_triangular_connected;
    cv_out_osc2_triangular_connected_prev = properties->cv_out_osc2_triangular_connected;
    cv_out_osc3_triangular_connected_prev = properties->cv_out_osc3_triangular_connected;
    
    cv_out_osc1_sawtooth_connected_prev = properties->cv_out_osc1_sawtooth_connected;
    cv_out_osc2_sawtooth_connected_prev = properties->cv_out_osc2_sawtooth_connected;
    cv_out_osc3_sawtooth_connected_prev = properties->cv_out_osc3_sawtooth_connected;
    
    cv_out_osc1_rectangular_connected_prev = properties->cv_out_osc1_rectangular_connected;
    cv_out_osc2_rectangular_connected_prev = properties->cv_out_osc2_rectangular_connected;
    cv_out_osc3_rectangular_connected_prev = properties->cv_out_osc3_rectangular_connected;
    
    cv_out_osc1_variable_connected_prev = properties->cv_out_osc1_variable_connected;
    cv_out_osc2_variable_connected_prev = properties->cv_out_osc2_variable_connected;
    cv_out_osc3_variable_connected_prev = properties->cv_out_osc3_variable_connected;
    
    return change;
}

void *dsp_t::create_native_object(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iOperation[0] && iParamCount > 0) {
        TJBox_Value sample_value = iParams[0];
        TJBox_SampleInfo sample_info = JBox_GetSampleInfo(sample_value);
        WriteDebug("create_native_object: sample, channels: %d, frame count: %lld, resident frame count: %lld\n", sample_info.fChannels, sample_info.fFrameCount, sample_info.fResidentFrameCount);
        TJBox_Float32 *sample_buffer = new TJBox_Float32[256*2048];
        memset(sample_buffer, 0, 256*2048*sizeof(TJBox_Float32));
        int number_of_frames = (int)sample_info.fFrameCount/2048;
        if (number_of_frames > 256) {
            number_of_frames = 256;
        }
        if (number_of_frames == 1) {
            // no morph
            TJBox_Float32 section_size = 256.0f/number_of_frames;
            for (int i = 0; i < 256; i++) {
                int j = (int)(i/section_size);
                JBox_GetSampleData(sample_value, 2048*j, 2048*j + 2048, sample_buffer + i*2048);
            }
        }
        else if (number_of_frames == 91 || number_of_frames == 256) {
            JBox_GetSampleData(sample_value, 0, (TJBox_AudioFramePos)sample_info.fFrameCount, sample_buffer);
        }
        else {
            /*
            // morph
            TJBox_Float32 section_size = 256.0f/(number_of_frames-1);
            TJBox_Float32 samples_0[2048];
            TJBox_Float32 samples_1[2048];
            complex_t complex_values_0[1024];
            complex_t complex_values_1[1024];
            TJBox_Float32 section_begin = 0.0;
            int j_prev = -1;
            for (int i = 0; i < 256; i++) {
                int j = (int)(i/section_size);
                if (j != j_prev) {
                    section_begin = j*section_size;
                    JBox_GetSampleData(sample_value, 2048*(j+0), 2048*(j+0) + 2048, samples_0);
                    JBox_GetSampleData(sample_value, 2048*(j+1), 2048*(j+1) + 2048, samples_1);
                    JBox_FFTRealForward(11, samples_0);
                    JBox_FFTRealForward(11, samples_1);
                    for (int k = 0; k < 1024; k++) {
                        complex_values_0[k].a = samples_0[2*k+0];
                        complex_values_0[k].b = samples_0[2*k+1];
                        complex_values_0[k].calc_polar();
                        complex_values_1[k].a = samples_1[2*k+0];
                        complex_values_1[k].b = samples_1[2*k+1];
                        complex_values_1[k].calc_polar();
                        if (complex_values_0[k].mag < 1e-4) {
                            complex_values_0[k].arg = complex_values_1[k].arg;
                        }
                    }
                    j_prev = j;
                }
                // morph
                TJBox_Float32 cross_fader = (i - section_begin)/section_size;
                complex_t complex_values_morph[1024];
                for (int k = 0; k < 1024; k++) {
                    complex_values_morph[k].mag = (1.0f - cross_fader)*complex_values_0[k].mag + cross_fader*complex_values_1[k].mag;
                    complex_values_morph[k].arg = (1.0f - cross_fader)*complex_values_0[k].arg + cross_fader*complex_values_1[k].arg;
                    complex_values_morph[k].calc_cartesian();
                    sample_buffer[i*2048+2*k+0] = complex_values_morph[k].a;
                    sample_buffer[i*2048+2*k+1] = complex_values_morph[k].b;
                }
                JBox_FFTRealInverse(11, sample_buffer+i*2048);
            }
            */
        }
        WriteDebug("Sample buffer @ %x\n", (unsigned int)(unsigned long)sample_buffer);
        return sample_buffer;
    }
    else {
        return NULL;
    }
}
