// VK-2 Viking Synthesizer Main
// Copyright 2016 Blamsoft, Inc.
#include <cmath>
#include <stdlib.h>
#include <string.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"
#include "simd.h"

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance_index] = (int)propertyTag;
    // Panel Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "panel_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[panel_selection_index] = (int)propertyTag;
    // OSC 1 Sync Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_sync_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_sync_time_index] = (int)propertyTag;
    // OSC 1 Low Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_low_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_low_octave_index] = (int)propertyTag;
    // OSC 1 Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_semi_index] = (int)propertyTag;
    // OSC 1 Sync Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_sync_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_sync_fine_index] = (int)propertyTag;
    // OSC 1 Low Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_low_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_low_semitones_index] = (int)propertyTag;
    // OSC 1 Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_fine_index] = (int)propertyTag;
    // OSC 1 Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_range_index] = (int)propertyTag;
    // OSC 1 Shape
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_shape");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_shape_index] = (int)propertyTag;
    // OSC 1 Frequency Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_frequency_mod_1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_frequency_mod_1_amount_index] = (int)propertyTag;
    // OSC 1 Frequency Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_frequency_mod_1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_frequency_mod_1_selection_index] = (int)propertyTag;
    // OSC 1 Frequency Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_frequency_mod_2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_frequency_mod_2_amount_index] = (int)propertyTag;
    // OSC 1 Frequency Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_frequency_mod_2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_frequency_mod_2_selection_index] = (int)propertyTag;
    // OSC 1 Linear FM Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_linear_fm_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_linear_fm_mod_amount_index] = (int)propertyTag;
    // OSC 1 Linear FM Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_linear_fm_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_linear_fm_mod_selection_index] = (int)propertyTag;
    // OSC 1 Shape Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_shape_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_shape_mod_amount_index] = (int)propertyTag;
    // OSC 1 Shape Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_shape_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_shape_mod_selection_index] = (int)propertyTag;
    // OSC 2 Sync Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_sync_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_sync_time_index] = (int)propertyTag;
    // OSC 2 Low Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_low_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_low_octave_index] = (int)propertyTag;
    // OSC 2 Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_semi_index] = (int)propertyTag;
    // OSC 2 Sync Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_sync_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_sync_fine_index] = (int)propertyTag;
    // OSC 2 Low Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_low_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_low_semitones_index] = (int)propertyTag;
    // OSC 2 Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_fine_index] = (int)propertyTag;
    // OSC 2 Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_range_index] = (int)propertyTag;
    // OSC 2 Hard Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_hard_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_hard_sync_index] = (int)propertyTag;
    // OSC 2 Shape
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_shape");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_shape_index] = (int)propertyTag;
    // OSC 2 Frequency Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_frequency_mod_1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_frequency_mod_1_amount_index] = (int)propertyTag;
    // OSC 2 Frequency Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_frequency_mod_1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_frequency_mod_1_selection_index] = (int)propertyTag;
    // OSC 2 Frequency Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_frequency_mod_2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_frequency_mod_2_amount_index] = (int)propertyTag;
    // OSC 2 Frequency Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_frequency_mod_2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_frequency_mod_2_selection_index] = (int)propertyTag;
    // OSC 2 Linear FM Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_linear_fm_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_linear_fm_mod_amount_index] = (int)propertyTag;
    // OSC 2 Linear FM Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_linear_fm_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_linear_fm_mod_selection_index] = (int)propertyTag;
    // OSC 2 Shape Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_shape_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_shape_mod_amount_index] = (int)propertyTag;
    // OSC 2 Shape Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_shape_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_shape_mod_selection_index] = (int)propertyTag;
    // OSC 3 Sync Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_sync_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_sync_time_index] = (int)propertyTag;
    // OSC 3 Low Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_low_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_low_octave_index] = (int)propertyTag;
    // OSC 3 Coarse
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_semi_index] = (int)propertyTag;
    // OSC 3 Sync Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_sync_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_sync_fine_index] = (int)propertyTag;
    // OSC 3 Low Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_low_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_low_semitones_index] = (int)propertyTag;
    // OSC 3 Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_fine_index] = (int)propertyTag;
    // OSC 3 Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_range_index] = (int)propertyTag;
    // OSC 3 Hard Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_hard_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_hard_sync_index] = (int)propertyTag;
    // OSC 3 Shape
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_shape");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_shape_index] = (int)propertyTag;
    // OSC 3 Frequency Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_frequency_mod_1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_frequency_mod_1_amount_index] = (int)propertyTag;
    // OSC 3 Frequency Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_frequency_mod_1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_frequency_mod_1_selection_index] = (int)propertyTag;
    // OSC 3 Frequency Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_frequency_mod_2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_frequency_mod_2_amount_index] = (int)propertyTag;
    // OSC 3 Frequency Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_frequency_mod_2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_frequency_mod_2_selection_index] = (int)propertyTag;
    // OSC 3 Linear FM Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_linear_fm_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_linear_fm_mod_amount_index] = (int)propertyTag;
    // OSC 3 Linear FM Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_linear_fm_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_linear_fm_mod_selection_index] = (int)propertyTag;
    // OSC 3 Shape Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_shape_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_shape_mod_amount_index] = (int)propertyTag;
    // OSC 3 Shape Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_shape_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_shape_mod_selection_index] = (int)propertyTag;
    // Mix 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix1_amount_index] = (int)propertyTag;
    // Mix 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix1_selection_index] = (int)propertyTag;
    // Mix 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix2_amount_index] = (int)propertyTag;
    // Mix 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix2_selection_index] = (int)propertyTag;
    // Mix 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix3_amount_index] = (int)propertyTag;
    // Mix 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix3_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix3_selection_index] = (int)propertyTag;
    // Mix 4 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix4_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix4_amount_index] = (int)propertyTag;
    // Mix 4 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix4_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix4_selection_index] = (int)propertyTag;
    // Mixer Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mixer_drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mixer_drive_index] = (int)propertyTag;
    // Filters Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_index] = (int)propertyTag;
    // Filters Resonance
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_resonance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_resonance_index] = (int)propertyTag;
    // Filters Spacing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_spacing");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_spacing_index] = (int)propertyTag;
    // Filters Bandwidth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_bandwidth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_bandwidth_index] = (int)propertyTag;
    // Filters Crossfade
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_crossfade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_crossfade_index] = (int)propertyTag;
    // Filters LP Poles
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_lp_poles");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_lp_poles_index] = (int)propertyTag;
    // Filters HP Poles
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_hp_poles");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_hp_poles_index] = (int)propertyTag;
    // Filters Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_mode_index] = (int)propertyTag;
    // Filters Algorithm
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_algorithm");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_algorithm_index] = (int)propertyTag;
    // Filters Frequency Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_1_amount_index] = (int)propertyTag;
    // Filters Frequency Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_1_selection_index] = (int)propertyTag;
    // Filters Frequency Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_2_amount_index] = (int)propertyTag;
    // Filters Frequency Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_2_selection_index] = (int)propertyTag;
    // Filters Frequency Mod 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_3_amount_index] = (int)propertyTag;
    // Filters Frequency Mod 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_frequency_mod_3_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_frequency_mod_3_selection_index] = (int)propertyTag;
    // Filters Signal Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_signal_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_signal_mod_selection_index] = (int)propertyTag;
    // Envelope 1 Attack
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_attack");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_attack_index] = (int)propertyTag;
    // Envelope 1 Attack Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_attack_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_attack_synced_index] = (int)propertyTag;
    // Envelope 1 Decay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_decay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_decay_index] = (int)propertyTag;
    // Envelope 1 Decay Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_decay_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_decay_synced_index] = (int)propertyTag;
    // Envelope 1 Sustain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_sustain_index] = (int)propertyTag;
    // Envelope 1 Release
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_release");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_release_index] = (int)propertyTag;
    // Envelope 1 Release Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_release_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_release_synced_index] = (int)propertyTag;
    // Envelope 1 Velocity Sensitivity
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_velocity_sensitivity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_velocity_sensitivity_index] = (int)propertyTag;
    // Envelope 1 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_curve");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_curve_index] = (int)propertyTag;
    // Envelope 1 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env1_mode_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env1_mode_selection_index] = (int)propertyTag;
    // Envelope 2 Attack
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_attack");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_attack_index] = (int)propertyTag;
    // Envelope 2 Attack Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_attack_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_attack_synced_index] = (int)propertyTag;
    // Envelope 2 Decay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_decay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_decay_index] = (int)propertyTag;
    // Envelope 2 Decay Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_decay_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_decay_synced_index] = (int)propertyTag;
    // Envelope 2 Sustain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_sustain_index] = (int)propertyTag;
    // Envelope 2 Release
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_release");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_release_index] = (int)propertyTag;
    // Envelope 2 Release Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_release_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_release_synced_index] = (int)propertyTag;
    // Envelope 2 Velocity Sensitivity
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_velocity_sensitivity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_velocity_sensitivity_index] = (int)propertyTag;
    // Envelope 2 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_curve");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_curve_index] = (int)propertyTag;
    // Envelope 2 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env2_mode_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env2_mode_selection_index] = (int)propertyTag;
    // Amp Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_level_db");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_level_db_index] = (int)propertyTag;
    // Amp Level Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_level_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_level_mode_index] = (int)propertyTag;
    // Amp Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_drive_index] = (int)propertyTag;
    // Amp Control Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_control_mod_1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_control_mod_1_amount_index] = (int)propertyTag;
    // Amp Control Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_control_mod_1_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_control_mod_1_selection_index] = (int)propertyTag;
    // Amp Control Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_control_mod_2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_control_mod_2_amount_index] = (int)propertyTag;
    // Amp Control Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_control_mod_2_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_control_mod_2_selection_index] = (int)propertyTag;
    // Amp Pan Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_pan_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_pan_mod_amount_index] = (int)propertyTag;
    // Amp Pan Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_pan_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_pan_mod_selection_index] = (int)propertyTag;
    // Amp Signal Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_signal_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_signal_mod_selection_index] = (int)propertyTag;
    // Note On LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_on_index] = (int)propertyTag;
    // Pitch Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend_index] = (int)propertyTag;
    // Mod Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_wheel");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_wheel_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "expression");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[expression_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "aftertouch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[aftertouch_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "breath_control");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[breath_control_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sustain_pedal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sustain_pedal_index] = (int)propertyTag;
    // Bend Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "bend_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[bend_range_index] = (int)propertyTag;
    // Pitch Mod Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_mod_amount_index] = (int)propertyTag;
    // Pitch Mod Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_mod_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_mod_selection_index] = (int)propertyTag;
    // Polyphony
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "polyphony");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[polyphony_index] = (int)propertyTag;
    // Keyboard Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "keyboard_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[keyboard_mode_index] = (int)propertyTag;
    // Glide Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "glide_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[glide_amount_index] = (int)propertyTag;
    // Unison Density
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "unison_density");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[unison_density_index] = (int)propertyTag;
    // Unison Detune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "unison_detune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[unison_detune_index] = (int)propertyTag;
    // Unison Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "unison_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[unison_spread_index] = (int)propertyTag;
    // Modulation Bus 1 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus1_source_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus1_source_selection_index] = (int)propertyTag;
    // Modulation Bus 1 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus1_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus1_scale_amount_index] = (int)propertyTag;
    // Modulation Bus 1 Scale Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus1_scale_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus1_scale_selection_index] = (int)propertyTag;
    // Modulation Bus 2 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus2_source_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus2_source_selection_index] = (int)propertyTag;
    // Modulation Bus 2 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus2_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus2_scale_amount_index] = (int)propertyTag;
    // Modulation Bus 2 Scale Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "modbus2_scale_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[modbus2_scale_selection_index] = (int)propertyTag;
    // LFO 1 Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_rate_index] = (int)propertyTag;
    // LFO 1 Sync Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_sync_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_sync_time_index] = (int)propertyTag;
    // LFO 1 Mode Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_mode_index] = (int)propertyTag;
    // LFO 1 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_lamp");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_lamp_index] = (int)propertyTag;
    // LFO 2 Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_rate_index] = (int)propertyTag;
    // LFO 2 Sync Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_sync_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_sync_time_index] = (int)propertyTag;
    // LFO 2 Mode Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_mode_index] = (int)propertyTag;
    // LFO 2 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_lamp");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_lamp_index] = (int)propertyTag;
    // Chorus Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_enable_index] = (int)propertyTag;
    // Chorus Delay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_delay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_delay_index] = (int)propertyTag;
    // Chorus Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_rate_index] = (int)propertyTag;
    // Chorus Depth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_depth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_depth_index] = (int)propertyTag;
    // Chorus Feedback
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_feedback");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_feedback_index] = (int)propertyTag;
    // Chorus Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_mix_index] = (int)propertyTag;
    // Phaser Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_enable_index] = (int)propertyTag;
    // Phaser Number of Notches
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_notches");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_notches_index] = (int)propertyTag;
    // Phaser Notch Width
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_width");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_width_index] = (int)propertyTag;
    // Phaser Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_frequency_index] = (int)propertyTag;
    // Phaser Modulation Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_mod_amount_index] = (int)propertyTag;
    // Phaser Feedback
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_feedback");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_feedback_index] = (int)propertyTag;
    // Phaser Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_rate_index] = (int)propertyTag;
    // Phaser Phase Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_offset_index] = (int)propertyTag;
    // Phaser Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_mix_index] = (int)propertyTag;
    // Distortion Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_enable_index] = (int)propertyTag;
    // Distortion Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_drive_index] = (int)propertyTag;
    // Distortion Low Cut
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_low_cut");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_low_cut_index] = (int)propertyTag;
    // Distortion High Cut
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_high_cut");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_high_cut_index] = (int)propertyTag;
    // Distortion Type
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_type");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_type_index] = (int)propertyTag;
    // Distortion Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_level");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_level_index] = (int)propertyTag;
    // Distortion Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_mix_index] = (int)propertyTag;
    // Delay Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_enable_index] = (int)propertyTag;
    // Delay Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mode_index] = (int)propertyTag;
    // Delay Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_time_index] = (int)propertyTag;
    // Delay Tone
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_tone");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_tone_index] = (int)propertyTag;
    // Delay Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_drive_index] = (int)propertyTag;
    // Delay Feedback
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_feedback");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_feedback_index] = (int)propertyTag;
    // Delay Modulation Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mod_amount_index] = (int)propertyTag;
    // Delay Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mod_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mod_rate_index] = (int)propertyTag;
    // Delay Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mix_index] = (int)propertyTag;
    // Reverb Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_enable_index] = (int)propertyTag;
    // Reverb Low Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_low_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_low_time_index] = (int)propertyTag;
    // Reverb Mid Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mid_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mid_time_index] = (int)propertyTag;
    // Reverb Low-Mid Crossover
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_crossover");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_crossover_index] = (int)propertyTag;
    // Reverb Damping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_damping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_damping_index] = (int)propertyTag;
    // Reverb Input Delay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_delay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_delay_index] = (int)propertyTag;
    // Reverb Modulation Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mod_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mod_amount_index] = (int)propertyTag;
    // Reverb Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mod_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mod_rate_index] = (int)propertyTag;
    // Reverb Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mix_index] = (int)propertyTag;
    // Chorus Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_chorus_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_chorus_slot_index] = (int)propertyTag;
    // Phaser Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_slot_index] = (int)propertyTag;
    // Distortion Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_distortion_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_distortion_slot_index] = (int)propertyTag;
    // Delay Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_slot_index] = (int)propertyTag;
    // Reverb Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_slot_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sine_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sine_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sine_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sine_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "tri_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[tri_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "tri_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[tri_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "saw_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[saw_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "saw_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[saw_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "rect_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[rect_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "rect_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[rect_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "var_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[var_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "var_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[var_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_sample_index] = (int)propertyTag;
    // Audio Input OSC1 Frequency Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc1_frequency_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc1_frequency_trim_index] = (int)propertyTag;
    // Audio Input OSC1 Linear FM Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc1_linear_fm_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc1_linear_fm_trim_index] = (int)propertyTag;
    // Audio Input OSC1 Shape Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc1_shape_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc1_shape_trim_index] = (int)propertyTag;
    // Audio Input OSC2 Frequency Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc2_frequency_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc2_frequency_trim_index] = (int)propertyTag;
    // Audio Input OSC2 Linear FM Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc2_linear_fm_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc2_linear_fm_trim_index] = (int)propertyTag;
    // Audio Input OSC2 Shape Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc2_shape_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc2_shape_trim_index] = (int)propertyTag;
    // Audio Input OSC3 Frequency Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc3_frequency_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc3_frequency_trim_index] = (int)propertyTag;
    // Audio Input OSC3 Linear FM Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc3_linear_fm_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc3_linear_fm_trim_index] = (int)propertyTag;
    // Audio Input OSC3 Shape Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_osc3_shape_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_osc3_shape_trim_index] = (int)propertyTag;
    // Audio Input Filter Frequency Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_filter_frequency_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_filter_frequency_trim_index] = (int)propertyTag;
    // Audio Input Filter Resonance Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_filter_resonance_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_filter_resonance_trim_index] = (int)propertyTag;
    // CV Input Amp Control Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cv_in_amp_control_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cv_in_amp_control_trim_index] = (int)propertyTag;
    // Audio Input Amp Control Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_amp_control_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_amp_control_trim_index] = (int)propertyTag;
    // Audio Input Amp Pan Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_amp_pan_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_amp_pan_trim_index] = (int)propertyTag;
    // Version
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "version");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[version_index] = (int)propertyTag;
    // Oscillator 1 Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_tracking");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_tracking_index] = (int)propertyTag;
    // Oscillator 2 Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_tracking");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_tracking_index] = (int)propertyTag;
    // Oscillator 3 Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_tracking");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_tracking_index] = (int)propertyTag;
    // Drive CPU Usage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drive_cpu");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drive_cpu_index] = (int)propertyTag;
    // Oscillator CPU Usage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_cpu");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_cpu_index] = (int)propertyTag;
    // Oscillator Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_mode_index] = (int)propertyTag;
    // Oscillator Jitter
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_jitter");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_jitter_index] = (int)propertyTag;
    // Oscillator Drift
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_drift");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_drift_index] = (int)propertyTag;
    // Filters Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_drive_index] = (int)propertyTag;
    // Filters Resonance Compensation
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filters_compensation");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filters_compensation_index] = (int)propertyTag;
    // Drive Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mixer_drive_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mixer_drive_mode_index] = (int)propertyTag;
    // Drive Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_drive_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_drive_mode_index] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_osc1_frequency_samples;
    TJBox_AudioSample *audio_in_osc1_frequency_samples_prev;
    TJBox_AudioSample *audio_in_osc1_linear_fm_samples;
    TJBox_AudioSample *audio_in_osc1_linear_fm_samples_prev;
    TJBox_AudioSample *audio_in_osc1_shape_samples;
    TJBox_AudioSample *audio_in_osc1_shape_samples_prev;
    TJBox_AudioSample *audio_in_osc2_frequency_samples;
    TJBox_AudioSample *audio_in_osc2_frequency_samples_prev;
    TJBox_AudioSample *audio_in_osc2_linear_fm_samples;
    TJBox_AudioSample *audio_in_osc2_linear_fm_samples_prev;
    TJBox_AudioSample *audio_in_osc2_shape_samples;
    TJBox_AudioSample *audio_in_osc2_shape_samples_prev;
    TJBox_AudioSample *audio_in_osc3_frequency_samples;
    TJBox_AudioSample *audio_in_osc3_frequency_samples_prev;
    TJBox_AudioSample *audio_in_osc3_linear_fm_samples;
    TJBox_AudioSample *audio_in_osc3_linear_fm_samples_prev;
    TJBox_AudioSample *audio_in_osc3_shape_samples;
    TJBox_AudioSample *audio_in_osc3_shape_samples_prev;
    TJBox_AudioSample *audio_in_filter_frequency_samples;
    TJBox_AudioSample *audio_in_filter_frequency_samples_prev;
    TJBox_AudioSample *audio_in_filter_resonance_samples;
    TJBox_AudioSample *audio_in_filter_resonance_samples_prev;
    TJBox_AudioSample *audio_in_filter_signal_1_samples;
    TJBox_AudioSample *audio_in_filter_signal_1_samples_prev;
    TJBox_AudioSample *audio_in_filter_signal_2_samples;
    TJBox_AudioSample *audio_in_filter_signal_2_samples_prev;
    TJBox_AudioSample *audio_in_amp_control_samples;
    TJBox_AudioSample *audio_in_amp_control_samples_prev;
    TJBox_AudioSample *audio_in_amp_pan_samples;
    TJBox_AudioSample *audio_in_amp_pan_samples_prev;
    TJBox_AudioSample *audio_in_amp_signal_1_samples;
    TJBox_AudioSample *audio_in_amp_signal_1_samples_prev;
    TJBox_AudioSample *audio_in_amp_signal_2_samples;
    TJBox_AudioSample *audio_in_amp_signal_2_samples_prev;
    TJBox_AudioSample *audio_in_general_1_samples;
    TJBox_AudioSample *audio_in_general_1_samples_prev;
    TJBox_AudioSample *audio_in_general_2_samples;
    TJBox_AudioSample *audio_in_general_2_samples_prev;
    TJBox_AudioSample *audio_in_general_3_samples;
    TJBox_AudioSample *audio_in_general_3_samples_prev;
    TJBox_AudioSample *audio_in_general_4_samples;
    TJBox_AudioSample *audio_in_general_4_samples_prev;
    TJBox_AudioSample *audio_in_general_5_samples;
    TJBox_AudioSample *audio_in_general_5_samples_prev;
    TJBox_AudioSample *audio_in_general_6_samples;
    TJBox_AudioSample *audio_in_general_6_samples_prev;
    TJBox_AudioSample *audio_out_osc1_sine_samples;
    TJBox_AudioSample *audio_out_osc1_sine_samples_prev;
    TJBox_AudioSample *audio_out_osc1_triangular_samples;
    TJBox_AudioSample *audio_out_osc1_triangular_samples_prev;
    TJBox_AudioSample *audio_out_osc1_sawtooth_samples;
    TJBox_AudioSample *audio_out_osc1_sawtooth_samples_prev;
    TJBox_AudioSample *audio_out_osc1_rectangular_samples;
    TJBox_AudioSample *audio_out_osc1_rectangular_samples_prev;
    TJBox_AudioSample *audio_out_osc1_variable_samples;
    TJBox_AudioSample *audio_out_osc1_variable_samples_prev;
    TJBox_AudioSample *audio_out_osc2_sine_samples;
    TJBox_AudioSample *audio_out_osc2_sine_samples_prev;
    TJBox_AudioSample *audio_out_osc2_triangular_samples;
    TJBox_AudioSample *audio_out_osc2_triangular_samples_prev;
    TJBox_AudioSample *audio_out_osc2_sawtooth_samples;
    TJBox_AudioSample *audio_out_osc2_sawtooth_samples_prev;
    TJBox_AudioSample *audio_out_osc2_rectangular_samples;
    TJBox_AudioSample *audio_out_osc2_rectangular_samples_prev;
    TJBox_AudioSample *audio_out_osc2_variable_samples;
    TJBox_AudioSample *audio_out_osc2_variable_samples_prev;
    TJBox_AudioSample *audio_out_osc3_sine_samples;
    TJBox_AudioSample *audio_out_osc3_sine_samples_prev;
    TJBox_AudioSample *audio_out_osc3_triangular_samples;
    TJBox_AudioSample *audio_out_osc3_triangular_samples_prev;
    TJBox_AudioSample *audio_out_osc3_sawtooth_samples;
    TJBox_AudioSample *audio_out_osc3_sawtooth_samples_prev;
    TJBox_AudioSample *audio_out_osc3_rectangular_samples;
    TJBox_AudioSample *audio_out_osc3_rectangular_samples_prev;
    TJBox_AudioSample *audio_out_osc3_variable_samples;
    TJBox_AudioSample *audio_out_osc3_variable_samples_prev;
    TJBox_AudioSample *audio_out_mixer_1_samples;
    TJBox_AudioSample *audio_out_mixer_1_samples_prev;
    TJBox_AudioSample *audio_out_mixer_2_samples;
    TJBox_AudioSample *audio_out_mixer_2_samples_prev;
    TJBox_AudioSample *audio_out_pink_noise_samples;
    TJBox_AudioSample *audio_out_pink_noise_samples_prev;
    TJBox_AudioSample *audio_out_white_noise_samples;
    TJBox_AudioSample *audio_out_white_noise_samples_prev;
    TJBox_AudioSample *audio_out_filter_1_samples;
    TJBox_AudioSample *audio_out_filter_1_samples_prev;
    TJBox_AudioSample *audio_out_filter_2_samples;
    TJBox_AudioSample *audio_out_filter_2_samples_prev;
    TJBox_AudioSample *audio_out_amp_1_samples;
    TJBox_AudioSample *audio_out_amp_1_samples_prev;
    TJBox_AudioSample *audio_out_amp_2_samples;
    TJBox_AudioSample *audio_out_amp_2_samples_prev;
    TJBox_AudioSample *audio_out_mod_bus_1_samples;
    TJBox_AudioSample *audio_out_mod_bus_1_samples_prev;
    TJBox_AudioSample *audio_out_mod_bus_2_samples;
    TJBox_AudioSample *audio_out_mod_bus_2_samples_prev;
    TJBox_Value audio_in_osc1_frequency_buffer;
    TJBox_Value audio_in_osc1_linear_fm_buffer;
    TJBox_Value audio_in_osc1_shape_buffer;
    TJBox_Value audio_in_osc2_frequency_buffer;
    TJBox_Value audio_in_osc2_linear_fm_buffer;
    TJBox_Value audio_in_osc2_shape_buffer;
    TJBox_Value audio_in_osc3_frequency_buffer;
    TJBox_Value audio_in_osc3_linear_fm_buffer;
    TJBox_Value audio_in_osc3_shape_buffer;
    TJBox_Value audio_in_filter_frequency_buffer;
    TJBox_Value audio_in_filter_resonance_buffer;
    TJBox_Value audio_in_filter_signal_1_buffer;
    TJBox_Value audio_in_filter_signal_2_buffer;
    TJBox_Value audio_in_amp_control_buffer;
    TJBox_Value audio_in_amp_pan_buffer;
    TJBox_Value audio_in_amp_signal_1_buffer;
    TJBox_Value audio_in_amp_signal_2_buffer;
    TJBox_Value audio_in_general_1_buffer;
    TJBox_Value audio_in_general_2_buffer;
    TJBox_Value audio_in_general_3_buffer;
    TJBox_Value audio_in_general_4_buffer;
    TJBox_Value audio_in_general_5_buffer;
    TJBox_Value audio_in_general_6_buffer;
    TJBox_Value audio_out_osc1_sine_buffer;
    TJBox_Value audio_out_osc1_triangular_buffer;
    TJBox_Value audio_out_osc1_sawtooth_buffer;
    TJBox_Value audio_out_osc1_rectangular_buffer;
    TJBox_Value audio_out_osc1_variable_buffer;
    TJBox_Value audio_out_osc2_sine_buffer;
    TJBox_Value audio_out_osc2_triangular_buffer;
    TJBox_Value audio_out_osc2_sawtooth_buffer;
    TJBox_Value audio_out_osc2_rectangular_buffer;
    TJBox_Value audio_out_osc2_variable_buffer;
    TJBox_Value audio_out_osc3_sine_buffer;
    TJBox_Value audio_out_osc3_triangular_buffer;
    TJBox_Value audio_out_osc3_sawtooth_buffer;
    TJBox_Value audio_out_osc3_rectangular_buffer;
    TJBox_Value audio_out_osc3_variable_buffer;
    TJBox_Value audio_out_mixer_1_buffer;
    TJBox_Value audio_out_mixer_2_buffer;
    TJBox_Value audio_out_pink_noise_buffer;
    TJBox_Value audio_out_white_noise_buffer;
    TJBox_Value audio_out_filter_1_buffer;
    TJBox_Value audio_out_filter_2_buffer;
    TJBox_Value audio_out_amp_1_buffer;
    TJBox_Value audio_out_amp_2_buffer;
    TJBox_Value audio_out_mod_bus_1_buffer;
    TJBox_Value audio_out_mod_bus_2_buffer;
    int audio_in_osc1_frequency_sample_count;
    int audio_in_osc1_linear_fm_sample_count;
    int audio_in_osc1_shape_sample_count;
    int audio_in_osc2_frequency_sample_count;
    int audio_in_osc2_linear_fm_sample_count;
    int audio_in_osc2_shape_sample_count;
    int audio_in_osc3_frequency_sample_count;
    int audio_in_osc3_linear_fm_sample_count;
    int audio_in_osc3_shape_sample_count;
    int audio_in_filter_frequency_sample_count;
    int audio_in_filter_resonance_sample_count;
    int audio_in_filter_signal_1_sample_count;
    int audio_in_filter_signal_2_sample_count;
    int audio_in_amp_control_sample_count;
    int audio_in_amp_pan_sample_count;
    int audio_in_amp_signal_1_sample_count;
    int audio_in_amp_signal_2_sample_count;
    int audio_in_general_1_sample_count;
    int audio_in_general_2_sample_count;
    int audio_in_general_3_sample_count;
    int audio_in_general_4_sample_count;
    int audio_in_general_5_sample_count;
    int audio_in_general_6_sample_count;
    int audio_out_osc1_sine_sample_count;
    int audio_out_osc1_triangular_sample_count;
    int audio_out_osc1_sawtooth_sample_count;
    int audio_out_osc1_rectangular_sample_count;
    int audio_out_osc1_variable_sample_count;
    int audio_out_osc2_sine_sample_count;
    int audio_out_osc2_triangular_sample_count;
    int audio_out_osc2_sawtooth_sample_count;
    int audio_out_osc2_rectangular_sample_count;
    int audio_out_osc2_variable_sample_count;
    int audio_out_osc3_sine_sample_count;
    int audio_out_osc3_triangular_sample_count;
    int audio_out_osc3_sawtooth_sample_count;
    int audio_out_osc3_rectangular_sample_count;
    int audio_out_osc3_variable_sample_count;
    int audio_out_mixer_1_sample_count;
    int audio_out_mixer_2_sample_count;
    int audio_out_pink_noise_sample_count;
    int audio_out_white_noise_sample_count;
    int audio_out_filter_1_sample_count;
    int audio_out_filter_2_sample_count;
    int audio_out_amp_1_sample_count;
    int audio_out_amp_2_sample_count;
    int audio_out_mod_bus_1_sample_count;
    int audio_out_mod_bus_2_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    bool crossfade;
    TJBox_Float32 crossfade_counter;
    TJBox_Float32 crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    if (*iOperation == 'I' && iParamCount == 0) {
        SetupDebug();
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
        // instance
        instance_t *myInstance = NULL;
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_osc1_frequency_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_frequency_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc1_frequency_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_frequency_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc1_linear_fm_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_linear_fm_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc1_linear_fm_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_linear_fm_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc1_shape_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_shape_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc1_shape_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc1_shape_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_frequency_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_frequency_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_frequency_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_frequency_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_linear_fm_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_linear_fm_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_linear_fm_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_linear_fm_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_shape_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_shape_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc2_shape_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc2_shape_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_frequency_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_frequency_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_frequency_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_frequency_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_linear_fm_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_linear_fm_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_linear_fm_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_linear_fm_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_shape_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_shape_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_osc3_shape_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_osc3_shape_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_frequency_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_frequency_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_frequency_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_frequency_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_resonance_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_resonance_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_resonance_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_resonance_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_signal_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_signal_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_signal_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_signal_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_signal_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_signal_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_filter_signal_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_filter_signal_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_control_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_control_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_control_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_control_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_pan_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_pan_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_pan_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_pan_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_signal_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_signal_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_signal_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_signal_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_signal_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_signal_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_amp_signal_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_amp_signal_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_3_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_3_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_4_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_4_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_5_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_5_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_6_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_general_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_general_6_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_sine_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_sine_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_sine_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_sine_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_triangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_triangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_triangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_triangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_sawtooth_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_sawtooth_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_sawtooth_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_sawtooth_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_rectangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_rectangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_rectangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_rectangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_variable_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_variable_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc1_variable_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc1_variable_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_sine_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_sine_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_sine_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_sine_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_triangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_triangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_triangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_triangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_sawtooth_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_sawtooth_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_sawtooth_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_sawtooth_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_rectangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_rectangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_rectangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_rectangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_variable_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_variable_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc2_variable_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc2_variable_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_sine_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_sine_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_sine_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_sine_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_triangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_triangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_triangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_triangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_sawtooth_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_sawtooth_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_sawtooth_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_sawtooth_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_rectangular_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_rectangular_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_rectangular_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_rectangular_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_variable_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_variable_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_osc3_variable_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_osc3_variable_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mixer_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mixer_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mixer_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mixer_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mixer_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mixer_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mixer_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mixer_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_pink_noise_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_pink_noise_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_pink_noise_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_pink_noise_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_white_noise_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_white_noise_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_white_noise_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_white_noise_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_filter_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_filter_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_filter_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_filter_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_filter_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_filter_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_filter_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_filter_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_amp_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_amp_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_amp_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_amp_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_amp_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_amp_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_amp_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_amp_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mod_bus_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mod_bus_1_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mod_bus_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mod_bus_1_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mod_bus_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mod_bus_2_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_mod_bus_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mod_bus_2_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->crossfade = false;
        //WriteDebug("Created instance! myInstance @ %x\n", myInstance);
        return myInstance;
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
        return dsp_t::create_native_object(iOperation, iParams, iParamCount);
        //return NULL;
    }
}

#if BLAM_DEBUG
const char *const bool_names[] = {
    "False",
    "True",
};
#endif

#if BLAM_DEBUG
const char* const panel_selection_names[] = {
    "     Mod Busses / LFOs",
    "     Chorus",
    "     Phaser",
    "     Distortion",
    "     Delay",
    "     Reverb",
};
#endif

#if BLAM_DEBUG
const char* const osc1_sync_time_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const osc1_range_names[] = {
    "Sync",
    "Low",
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};
#endif

#if BLAM_DEBUG
const char* const osc1_frequency_mod_1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc1_frequency_mod_2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc1_linear_fm_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc1_shape_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc2_sync_time_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const osc2_range_names[] = {
    "Sync",
    "Low",
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};
#endif

#if BLAM_DEBUG
const char* const osc2_hard_sync_names[] = {
    "Off",
    "OSC 1 Hard Sync",
    "OSC 1 Reverse Sync",
};
#endif

#if BLAM_DEBUG
const char* const osc2_frequency_mod_1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc2_frequency_mod_2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc2_linear_fm_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc2_shape_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc3_sync_time_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const osc3_range_names[] = {
    "Sync",
    "Low",
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};
#endif

#if BLAM_DEBUG
const char* const osc3_hard_sync_names[] = {
    "Off",
    "OSC 1 Hard Sync",
    "OSC 1 Reverse Sync",
};
#endif

#if BLAM_DEBUG
const char* const osc3_frequency_mod_1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc3_frequency_mod_2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc3_linear_fm_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const osc3_shape_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const mix1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const mix2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const mix3_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const mix4_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const filters_lp_poles_names[] = {
    "1",
    "2",
    "3",
    "4",
};
#endif

#if BLAM_DEBUG
const char* const filters_hp_poles_names[] = {
    "1",
    "2",
    "3",
    "4",
};
#endif

#if BLAM_DEBUG
const char* const filters_mode_names[] = {
    "Dual LP",
    "HP / LP",
    "Notch",
};
#endif

#if BLAM_DEBUG
const char* const filters_algorithm_names[] = {
    "Supersaver",
    "Normal",
    "Ultra",
};
#endif

#if BLAM_DEBUG
const char* const filters_frequency_mod_1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const filters_frequency_mod_2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const filters_frequency_mod_3_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const filters_signal_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const env1_attack_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env1_decay_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env1_release_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env1_mode_selection_names[] = {
    "Legato",
    "Retrig",
    "Loop AD",
    "Loop ADR",
    "Loop S",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
};
#endif

#if BLAM_DEBUG
const char* const env2_attack_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env2_decay_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env2_release_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
};
#endif

#if BLAM_DEBUG
const char* const env2_mode_selection_names[] = {
    "Legato",
    "Retrig",
    "Loop AD",
    "Loop ADR",
    "Loop S",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
};
#endif

#if BLAM_DEBUG
const char* const amp_level_mode_names[] = {
    "Linear",
    "Exponential",
};
#endif

#if BLAM_DEBUG
const char* const amp_control_mod_1_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const amp_control_mod_2_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const amp_pan_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const amp_signal_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1-2",
    "Audio In 3-4",
    "Audio In 5-6",
};
#endif

#if BLAM_DEBUG
const char* const bend_range_names[] = {
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
};
#endif

#if BLAM_DEBUG
const char* const pitch_mod_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const polyphony_names[] = {
    "Mono",
    "Modular",
    "2 Voice",
    "3 Voice",
    "4 Voice",
    "5 Voice",
    "6 Voice",
};
#endif

#if BLAM_DEBUG
const char* const keyboard_mode_names[] = {
    "Last",
    "Lowest",
    "Highest",
    "Single",
};
#endif

#if BLAM_DEBUG
const char* const modbus1_source_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const modbus1_scale_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const modbus2_source_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const modbus2_scale_selection_names[] = {
    "Off",
    "Note",
    "Velocity",
    "A. Touch",
    "M. Wheel",
    "P. Wheel",
    "Constant",
    "Random",
    "OSC1 Sine",
    "OSC1 Tri",
    "OSC1 Saw",
    "OSC1 Rect",
    "OSC1 VK-1",
    "OSC2 Sine",
    "OSC2 Tri",
    "OSC2 Saw",
    "OSC2 Rect",
    "OSC2 VK-1",
    "OSC3 Sine",
    "OSC3 Tri",
    "OSC3 Saw",
    "OSC3 Rect",
    "OSC3 VK-1",
    "Mixer",
    "Filters",
    "Amp",
    "P. Noise",
    "W. Noise",
    "LFO1 Sine",
    "LFO1 Tri",
    "LFO1 Ramp",
    "LFO1 Saw",
    "LFO1 Sqr",
    "LFO1 SH 1",
    "LFO1 SH 2",
    "LFO2 Sine",
    "LFO2 Tri",
    "LFO2 Ramp",
    "LFO2 Saw",
    "LFO2 Sqr",
    "LFO2 SH 1",
    "LFO2 SH 2",
    "EG 1",
    "EG 2",
    "Mod Bus 1",
    "Mod Bus 1*MW",
    "Mod Bus 2",
    "Mod Bus 2*MW",
    "CV In 1",
    "CV In 2",
    "CV In 3",
    "CV In 4",
    "CV In 5",
    "CV In 6",
    "Audio In 1",
    "Audio In 2",
    "Audio In 3",
    "Audio In 4",
    "Audio In 5",
    "Audio In 6",
};
#endif

#if BLAM_DEBUG
const char* const lfo1_sync_time_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const lfo1_mode_names[] = {
    "Free",
    "Reset",
    "One Shot",
    "Sync",
};
#endif

#if BLAM_DEBUG
const char* const lfo2_sync_time_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const lfo2_mode_names[] = {
    "Free",
    "Reset",
    "One Shot",
    "Sync",
};
#endif

#if BLAM_DEBUG
const char* const fx_chorus_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_notches_names[] = {
    "2",
    "3",
    "6",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_rate_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const fx_distortion_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_distortion_type_names[] = {
    "Saturate",
    "Soft Clip",
    "Hard Clip",
    "Fold Back",
    "Sine",
    "Decimate",
    "Quantize",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_time_names[] = {
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "12.5 ms",
    "8.0 ms",
};
#endif

#if BLAM_DEBUG
const char* const fx_reverb_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const version_names[] = {
    "1",
    "2",
};
#endif

#if BLAM_DEBUG
const char* const drive_cpu_names[] = {
    "Low",
    "Medium",
    "High",
};
#endif

#if BLAM_DEBUG
const char* const osc_cpu_names[] = {
    "Low",
    "Medium",
    "High",
};
#endif

#if BLAM_DEBUG
const char* const osc_mode_names[] = {
    "Clean",
    "Mini",
    "921",
};
#endif

#if BLAM_DEBUG
const char* const mixer_drive_mode_names[] = {
    "Saturation",
    "Soft Clip",
    "CP-3 Negative",
    "CP-3 Positive",
};
#endif

#if BLAM_DEBUG
const char* const amp_drive_mode_names[] = {
    "Saturation",
    "Soft Clip",
    "CP-3 Negative",
    "CP-3 Positive",
};
#endif

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    // Get Native Objects
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    TJBox_Value noValue;
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[sine_native_object_index]);
    curData->sine_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[tri_native_object_index]);
    curData->tri_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[saw_native_object_index]);
    curData->saw_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[rect_native_object_index]);
    curData->rect_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[var_native_object_index]);
    curData->var_native_object = JBox_GetNativeObjectRO(noValue);
    bool play_pos_updated = false;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/custom_properties")) {
                if (myInstance->tags[instance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    WriteDebug("Instance! myInstance @ %x\n", (unsigned int)(unsigned long int)myInstance);
                    continue;
                }
                if (myInstance->tags[panel_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value panel_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->panel_selection = (int)JBox_GetNumber(panel_selection);
                    WriteDebug("Panel Selection: %s\n", panel_selection_names[curData->panel_selection]);
                    continue;
                }
                if (myInstance->tags[osc1_sync_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_sync_time = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_sync_time = (int)JBox_GetNumber(osc1_sync_time);
                    WriteDebug("OSC 1 Sync Time: %s\n", osc1_sync_time_names[curData->osc1_sync_time]);
                    continue;
                }
                if (myInstance->tags[osc1_low_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_low_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_low_octave = (int)JBox_GetNumber(osc1_low_octave);
                    WriteDebug("OSC 1 Low Coarse: %d\n", curData->osc1_low_octave);
                    continue;
                }
                if (myInstance->tags[osc1_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_semi = (int)JBox_GetNumber(osc1_semi);
                    WriteDebug("OSC 1 Coarse: %d\n", curData->osc1_semi);
                    continue;
                }
                if (myInstance->tags[osc1_sync_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_sync_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_sync_fine = (TJBox_Float32)JBox_GetNumber(osc1_sync_fine);
                    WriteDebug("OSC 1 Sync Fine: %f\n", curData->osc1_sync_fine);
                    continue;
                }
                if (myInstance->tags[osc1_low_semitones_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_low_semitones = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_low_semitones = (TJBox_Float32)JBox_GetNumber(osc1_low_semitones);
                    WriteDebug("OSC 1 Low Fine: %f\n", curData->osc1_low_semitones);
                    continue;
                }
                if (myInstance->tags[osc1_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_fine = (TJBox_Float32)JBox_GetNumber(osc1_fine);
                    WriteDebug("OSC 1 Fine: %f\n", curData->osc1_fine);
                    continue;
                }
                if (myInstance->tags[osc1_range_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_range = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_range = (int)JBox_GetNumber(osc1_range);
                    WriteDebug("OSC 1 Range: %s\n", osc1_range_names[curData->osc1_range]);
                    continue;
                }
                if (myInstance->tags[osc1_shape_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_shape = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_shape = (TJBox_Float32)JBox_GetNumber(osc1_shape);
                    WriteDebug("OSC 1 Shape: %f\n", curData->osc1_shape);
                    continue;
                }
                if (myInstance->tags[osc1_frequency_mod_1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_frequency_mod_1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_frequency_mod_1_amount = (TJBox_Float32)JBox_GetNumber(osc1_frequency_mod_1_amount);
                    WriteDebug("OSC 1 Frequency Mod 1 Amount: %f\n", curData->osc1_frequency_mod_1_amount);
                    continue;
                }
                if (myInstance->tags[osc1_frequency_mod_1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_frequency_mod_1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_frequency_mod_1_selection = (int)JBox_GetNumber(osc1_frequency_mod_1_selection);
                    WriteDebug("OSC 1 Frequency Mod 1 Selection: %s\n", osc1_frequency_mod_1_selection_names[curData->osc1_frequency_mod_1_selection]);
                    continue;
                }
                if (myInstance->tags[osc1_frequency_mod_2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_frequency_mod_2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_frequency_mod_2_amount = (TJBox_Float32)JBox_GetNumber(osc1_frequency_mod_2_amount);
                    WriteDebug("OSC 1 Frequency Mod 2 Amount: %f\n", curData->osc1_frequency_mod_2_amount);
                    continue;
                }
                if (myInstance->tags[osc1_frequency_mod_2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_frequency_mod_2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_frequency_mod_2_selection = (int)JBox_GetNumber(osc1_frequency_mod_2_selection);
                    WriteDebug("OSC 1 Frequency Mod 2 Selection: %s\n", osc1_frequency_mod_2_selection_names[curData->osc1_frequency_mod_2_selection]);
                    continue;
                }
                if (myInstance->tags[osc1_linear_fm_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_linear_fm_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_linear_fm_mod_amount = (TJBox_Float32)JBox_GetNumber(osc1_linear_fm_mod_amount);
                    WriteDebug("OSC 1 Linear FM Mod Amount: %f\n", curData->osc1_linear_fm_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc1_linear_fm_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_linear_fm_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_linear_fm_mod_selection = (int)JBox_GetNumber(osc1_linear_fm_mod_selection);
                    WriteDebug("OSC 1 Linear FM Mod Selection: %s\n", osc1_linear_fm_mod_selection_names[curData->osc1_linear_fm_mod_selection]);
                    continue;
                }
                if (myInstance->tags[osc1_shape_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_shape_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_shape_mod_amount = (TJBox_Float32)JBox_GetNumber(osc1_shape_mod_amount);
                    WriteDebug("OSC 1 Shape Mod Amount: %f\n", curData->osc1_shape_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc1_shape_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_shape_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_shape_mod_selection = (int)JBox_GetNumber(osc1_shape_mod_selection);
                    WriteDebug("OSC 1 Shape Mod Selection: %s\n", osc1_shape_mod_selection_names[curData->osc1_shape_mod_selection]);
                    continue;
                }
                if (myInstance->tags[osc2_sync_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_sync_time = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_sync_time = (int)JBox_GetNumber(osc2_sync_time);
                    WriteDebug("OSC 2 Sync Time: %s\n", osc2_sync_time_names[curData->osc2_sync_time]);
                    continue;
                }
                if (myInstance->tags[osc2_low_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_low_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_low_octave = (int)JBox_GetNumber(osc2_low_octave);
                    WriteDebug("OSC 2 Low Coarse: %d\n", curData->osc2_low_octave);
                    continue;
                }
                if (myInstance->tags[osc2_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_semi = (int)JBox_GetNumber(osc2_semi);
                    WriteDebug("OSC 2 Coarse: %d\n", curData->osc2_semi);
                    continue;
                }
                if (myInstance->tags[osc2_sync_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_sync_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_sync_fine = (TJBox_Float32)JBox_GetNumber(osc2_sync_fine);
                    WriteDebug("OSC 2 Sync Fine: %f\n", curData->osc2_sync_fine);
                    continue;
                }
                if (myInstance->tags[osc2_low_semitones_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_low_semitones = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_low_semitones = (TJBox_Float32)JBox_GetNumber(osc2_low_semitones);
                    WriteDebug("OSC 2 Low Fine: %f\n", curData->osc2_low_semitones);
                    continue;
                }
                if (myInstance->tags[osc2_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_fine = (TJBox_Float32)JBox_GetNumber(osc2_fine);
                    WriteDebug("OSC 2 Fine: %f\n", curData->osc2_fine);
                    continue;
                }
                if (myInstance->tags[osc2_range_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_range = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_range = (int)JBox_GetNumber(osc2_range);
                    WriteDebug("OSC 2 Range: %s\n", osc2_range_names[curData->osc2_range]);
                    continue;
                }
                if (myInstance->tags[osc2_hard_sync_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_hard_sync = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_hard_sync = (int)JBox_GetNumber(osc2_hard_sync);
                    WriteDebug("OSC 2 Hard Sync: %s\n", osc2_hard_sync_names[curData->osc2_hard_sync]);
                    continue;
                }
                if (myInstance->tags[osc2_shape_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_shape = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_shape = (TJBox_Float32)JBox_GetNumber(osc2_shape);
                    WriteDebug("OSC 2 Shape: %f\n", curData->osc2_shape);
                    continue;
                }
                if (myInstance->tags[osc2_frequency_mod_1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_frequency_mod_1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_frequency_mod_1_amount = (TJBox_Float32)JBox_GetNumber(osc2_frequency_mod_1_amount);
                    WriteDebug("OSC 2 Frequency Mod 1 Amount: %f\n", curData->osc2_frequency_mod_1_amount);
                    continue;
                }
                if (myInstance->tags[osc2_frequency_mod_1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_frequency_mod_1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_frequency_mod_1_selection = (int)JBox_GetNumber(osc2_frequency_mod_1_selection);
                    WriteDebug("OSC 2 Frequency Mod 1 Selection: %s\n", osc2_frequency_mod_1_selection_names[curData->osc2_frequency_mod_1_selection]);
                    continue;
                }
                if (myInstance->tags[osc2_frequency_mod_2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_frequency_mod_2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_frequency_mod_2_amount = (TJBox_Float32)JBox_GetNumber(osc2_frequency_mod_2_amount);
                    WriteDebug("OSC 2 Frequency Mod 2 Amount: %f\n", curData->osc2_frequency_mod_2_amount);
                    continue;
                }
                if (myInstance->tags[osc2_frequency_mod_2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_frequency_mod_2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_frequency_mod_2_selection = (int)JBox_GetNumber(osc2_frequency_mod_2_selection);
                    WriteDebug("OSC 2 Frequency Mod 2 Selection: %s\n", osc2_frequency_mod_2_selection_names[curData->osc2_frequency_mod_2_selection]);
                    continue;
                }
                if (myInstance->tags[osc2_linear_fm_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_linear_fm_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_linear_fm_mod_amount = (TJBox_Float32)JBox_GetNumber(osc2_linear_fm_mod_amount);
                    WriteDebug("OSC 2 Linear FM Mod Amount: %f\n", curData->osc2_linear_fm_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc2_linear_fm_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_linear_fm_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_linear_fm_mod_selection = (int)JBox_GetNumber(osc2_linear_fm_mod_selection);
                    WriteDebug("OSC 2 Linear FM Mod Selection: %s\n", osc2_linear_fm_mod_selection_names[curData->osc2_linear_fm_mod_selection]);
                    continue;
                }
                if (myInstance->tags[osc2_shape_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_shape_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_shape_mod_amount = (TJBox_Float32)JBox_GetNumber(osc2_shape_mod_amount);
                    WriteDebug("OSC 2 Shape Mod Amount: %f\n", curData->osc2_shape_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc2_shape_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_shape_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_shape_mod_selection = (int)JBox_GetNumber(osc2_shape_mod_selection);
                    WriteDebug("OSC 2 Shape Mod Selection: %s\n", osc2_shape_mod_selection_names[curData->osc2_shape_mod_selection]);
                    continue;
                }
                if (myInstance->tags[osc3_sync_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_sync_time = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_sync_time = (int)JBox_GetNumber(osc3_sync_time);
                    WriteDebug("OSC 3 Sync Time: %s\n", osc3_sync_time_names[curData->osc3_sync_time]);
                    continue;
                }
                if (myInstance->tags[osc3_low_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_low_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_low_octave = (int)JBox_GetNumber(osc3_low_octave);
                    WriteDebug("OSC 3 Low Coarse: %d\n", curData->osc3_low_octave);
                    continue;
                }
                if (myInstance->tags[osc3_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_semi = (int)JBox_GetNumber(osc3_semi);
                    WriteDebug("OSC 3 Coarse: %d\n", curData->osc3_semi);
                    continue;
                }
                if (myInstance->tags[osc3_sync_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_sync_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_sync_fine = (TJBox_Float32)JBox_GetNumber(osc3_sync_fine);
                    WriteDebug("OSC 3 Sync Fine: %f\n", curData->osc3_sync_fine);
                    continue;
                }
                if (myInstance->tags[osc3_low_semitones_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_low_semitones = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_low_semitones = (TJBox_Float32)JBox_GetNumber(osc3_low_semitones);
                    WriteDebug("OSC 3 Low Fine: %f\n", curData->osc3_low_semitones);
                    continue;
                }
                if (myInstance->tags[osc3_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_fine = (TJBox_Float32)JBox_GetNumber(osc3_fine);
                    WriteDebug("OSC 3 Fine: %f\n", curData->osc3_fine);
                    continue;
                }
                if (myInstance->tags[osc3_range_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_range = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_range = (int)JBox_GetNumber(osc3_range);
                    WriteDebug("OSC 3 Range: %s\n", osc3_range_names[curData->osc3_range]);
                    continue;
                }
                if (myInstance->tags[osc3_hard_sync_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_hard_sync = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_hard_sync = (int)JBox_GetNumber(osc3_hard_sync);
                    WriteDebug("OSC 3 Hard Sync: %s\n", osc3_hard_sync_names[curData->osc3_hard_sync]);
                    continue;
                }
                if (myInstance->tags[osc3_shape_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_shape = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_shape = (TJBox_Float32)JBox_GetNumber(osc3_shape);
                    WriteDebug("OSC 3 Shape: %f\n", curData->osc3_shape);
                    continue;
                }
                if (myInstance->tags[osc3_frequency_mod_1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_frequency_mod_1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_frequency_mod_1_amount = (TJBox_Float32)JBox_GetNumber(osc3_frequency_mod_1_amount);
                    WriteDebug("OSC 3 Frequency Mod 1 Amount: %f\n", curData->osc3_frequency_mod_1_amount);
                    continue;
                }
                if (myInstance->tags[osc3_frequency_mod_1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_frequency_mod_1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_frequency_mod_1_selection = (int)JBox_GetNumber(osc3_frequency_mod_1_selection);
                    WriteDebug("OSC 3 Frequency Mod 1 Selection: %s\n", osc3_frequency_mod_1_selection_names[curData->osc3_frequency_mod_1_selection]);
                    continue;
                }
                if (myInstance->tags[osc3_frequency_mod_2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_frequency_mod_2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_frequency_mod_2_amount = (TJBox_Float32)JBox_GetNumber(osc3_frequency_mod_2_amount);
                    WriteDebug("OSC 3 Frequency Mod 2 Amount: %f\n", curData->osc3_frequency_mod_2_amount);
                    continue;
                }
                if (myInstance->tags[osc3_frequency_mod_2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_frequency_mod_2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_frequency_mod_2_selection = (int)JBox_GetNumber(osc3_frequency_mod_2_selection);
                    WriteDebug("OSC 3 Frequency Mod 2 Selection: %s\n", osc3_frequency_mod_2_selection_names[curData->osc3_frequency_mod_2_selection]);
                    continue;
                }
                if (myInstance->tags[osc3_linear_fm_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_linear_fm_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_linear_fm_mod_amount = (TJBox_Float32)JBox_GetNumber(osc3_linear_fm_mod_amount);
                    WriteDebug("OSC 3 Linear FM Mod Amount: %f\n", curData->osc3_linear_fm_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc3_linear_fm_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_linear_fm_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_linear_fm_mod_selection = (int)JBox_GetNumber(osc3_linear_fm_mod_selection);
                    WriteDebug("OSC 3 Linear FM Mod Selection: %s\n", osc3_linear_fm_mod_selection_names[curData->osc3_linear_fm_mod_selection]);
                    continue;
                }
                if (myInstance->tags[osc3_shape_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_shape_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_shape_mod_amount = (TJBox_Float32)JBox_GetNumber(osc3_shape_mod_amount);
                    WriteDebug("OSC 3 Shape Mod Amount: %f\n", curData->osc3_shape_mod_amount);
                    continue;
                }
                if (myInstance->tags[osc3_shape_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_shape_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_shape_mod_selection = (int)JBox_GetNumber(osc3_shape_mod_selection);
                    WriteDebug("OSC 3 Shape Mod Selection: %s\n", osc3_shape_mod_selection_names[curData->osc3_shape_mod_selection]);
                    continue;
                }
                if (myInstance->tags[mix1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mix1_amount = (TJBox_Float32)JBox_GetNumber(mix1_amount);
                    WriteDebug("Mix 1 Amount: %f\n", curData->mix1_amount);
                    continue;
                }
                if (myInstance->tags[mix1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->mix1_selection = (int)JBox_GetNumber(mix1_selection);
                    WriteDebug("Mix 1 Selection: %s\n", mix1_selection_names[curData->mix1_selection]);
                    continue;
                }
                if (myInstance->tags[mix2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mix2_amount = (TJBox_Float32)JBox_GetNumber(mix2_amount);
                    WriteDebug("Mix 2 Amount: %f\n", curData->mix2_amount);
                    continue;
                }
                if (myInstance->tags[mix2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->mix2_selection = (int)JBox_GetNumber(mix2_selection);
                    WriteDebug("Mix 2 Selection: %s\n", mix2_selection_names[curData->mix2_selection]);
                    continue;
                }
                if (myInstance->tags[mix3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mix3_amount = (TJBox_Float32)JBox_GetNumber(mix3_amount);
                    WriteDebug("Mix 3 Amount: %f\n", curData->mix3_amount);
                    continue;
                }
                if (myInstance->tags[mix3_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix3_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->mix3_selection = (int)JBox_GetNumber(mix3_selection);
                    WriteDebug("Mix 3 Selection: %s\n", mix3_selection_names[curData->mix3_selection]);
                    continue;
                }
                if (myInstance->tags[mix4_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix4_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mix4_amount = (TJBox_Float32)JBox_GetNumber(mix4_amount);
                    WriteDebug("Mix 4 Amount: %f\n", curData->mix4_amount);
                    continue;
                }
                if (myInstance->tags[mix4_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mix4_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->mix4_selection = (int)JBox_GetNumber(mix4_selection);
                    WriteDebug("Mix 4 Selection: %s\n", mix4_selection_names[curData->mix4_selection]);
                    continue;
                }
                if (myInstance->tags[mixer_drive_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mixer_drive = iPropertyDiffs[i].fCurrentValue;
                    curData->mixer_drive = (TJBox_Float32)JBox_GetNumber(mixer_drive);
                    WriteDebug("Mixer Drive: %f\n", curData->mixer_drive);
                    continue;
                }
                if (myInstance->tags[filters_frequency_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency = (TJBox_Float32)JBox_GetNumber(filters_frequency);
                    WriteDebug("Filters Frequency: %f\n", curData->filters_frequency);
                    continue;
                }
                if (myInstance->tags[filters_resonance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_resonance = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_resonance = (TJBox_Float32)JBox_GetNumber(filters_resonance);
                    WriteDebug("Filters Resonance: %f\n", curData->filters_resonance);
                    continue;
                }
                if (myInstance->tags[filters_spacing_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_spacing = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_spacing = (TJBox_Float32)JBox_GetNumber(filters_spacing);
                    WriteDebug("Filters Spacing: %f\n", curData->filters_spacing);
                    continue;
                }
                if (myInstance->tags[filters_bandwidth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_bandwidth = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_bandwidth = (TJBox_Float32)JBox_GetNumber(filters_bandwidth);
                    WriteDebug("Filters Bandwidth: %f\n", curData->filters_bandwidth);
                    continue;
                }
                if (myInstance->tags[filters_crossfade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_crossfade = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_crossfade = (TJBox_Float32)JBox_GetNumber(filters_crossfade);
                    WriteDebug("Filters Crossfade: %f\n", curData->filters_crossfade);
                    continue;
                }
                if (myInstance->tags[filters_lp_poles_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_lp_poles = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_lp_poles = (int)JBox_GetNumber(filters_lp_poles);
                    WriteDebug("Filters LP Poles: %s\n", filters_lp_poles_names[curData->filters_lp_poles]);
                    continue;
                }
                if (myInstance->tags[filters_hp_poles_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_hp_poles = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_hp_poles = (int)JBox_GetNumber(filters_hp_poles);
                    WriteDebug("Filters HP Poles: %s\n", filters_hp_poles_names[curData->filters_hp_poles]);
                    continue;
                }
                if (myInstance->tags[filters_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_mode = (int)JBox_GetNumber(filters_mode);
                    WriteDebug("Filters Mode: %s\n", filters_mode_names[curData->filters_mode]);
                    continue;
                }
                if (myInstance->tags[filters_algorithm_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_algorithm = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_algorithm = (int)JBox_GetNumber(filters_algorithm);
                    WriteDebug("Filters Algorithm: %s\n", filters_algorithm_names[curData->filters_algorithm]);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_1_amount = (TJBox_Float32)JBox_GetNumber(filters_frequency_mod_1_amount);
                    WriteDebug("Filters Frequency Mod 1 Amount: %f\n", curData->filters_frequency_mod_1_amount);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_1_selection = (int)JBox_GetNumber(filters_frequency_mod_1_selection);
                    WriteDebug("Filters Frequency Mod 1 Selection: %s\n", filters_frequency_mod_1_selection_names[curData->filters_frequency_mod_1_selection]);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_2_amount = (TJBox_Float32)JBox_GetNumber(filters_frequency_mod_2_amount);
                    WriteDebug("Filters Frequency Mod 2 Amount: %f\n", curData->filters_frequency_mod_2_amount);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_2_selection = (int)JBox_GetNumber(filters_frequency_mod_2_selection);
                    WriteDebug("Filters Frequency Mod 2 Selection: %s\n", filters_frequency_mod_2_selection_names[curData->filters_frequency_mod_2_selection]);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_3_amount = (TJBox_Float32)JBox_GetNumber(filters_frequency_mod_3_amount);
                    WriteDebug("Filters Frequency Mod 3 Amount: %f\n", curData->filters_frequency_mod_3_amount);
                    continue;
                }
                if (myInstance->tags[filters_frequency_mod_3_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_frequency_mod_3_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_frequency_mod_3_selection = (int)JBox_GetNumber(filters_frequency_mod_3_selection);
                    WriteDebug("Filters Frequency Mod 3 Selection: %s\n", filters_frequency_mod_3_selection_names[curData->filters_frequency_mod_3_selection]);
                    continue;
                }
                if (myInstance->tags[filters_signal_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_signal_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_signal_mod_selection = (int)JBox_GetNumber(filters_signal_mod_selection);
                    WriteDebug("Filters Signal Mod Selection: %s\n", filters_signal_mod_selection_names[curData->filters_signal_mod_selection]);
                    continue;
                }
                if (myInstance->tags[env1_attack_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_attack = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_attack = (TJBox_Float32)JBox_GetNumber(env1_attack);
                    WriteDebug("Envelope 1 Attack: %f\n", curData->env1_attack);
                    continue;
                }
                if (myInstance->tags[env1_attack_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_attack_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_attack_synced = (int)JBox_GetNumber(env1_attack_synced);
                    WriteDebug("Envelope 1 Attack Synced: %s\n", env1_attack_synced_names[curData->env1_attack_synced]);
                    continue;
                }
                if (myInstance->tags[env1_decay_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_decay = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_decay = (TJBox_Float32)JBox_GetNumber(env1_decay);
                    WriteDebug("Envelope 1 Decay: %f\n", curData->env1_decay);
                    continue;
                }
                if (myInstance->tags[env1_decay_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_decay_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_decay_synced = (int)JBox_GetNumber(env1_decay_synced);
                    WriteDebug("Envelope 1 Decay Synced: %s\n", env1_decay_synced_names[curData->env1_decay_synced]);
                    continue;
                }
                if (myInstance->tags[env1_sustain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_sustain = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_sustain = (TJBox_Float32)JBox_GetNumber(env1_sustain);
                    WriteDebug("Envelope 1 Sustain: %f\n", curData->env1_sustain);
                    continue;
                }
                if (myInstance->tags[env1_release_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_release = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_release = (TJBox_Float32)JBox_GetNumber(env1_release);
                    WriteDebug("Envelope 1 Release: %f\n", curData->env1_release);
                    continue;
                }
                if (myInstance->tags[env1_release_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_release_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_release_synced = (int)JBox_GetNumber(env1_release_synced);
                    WriteDebug("Envelope 1 Release Synced: %s\n", env1_release_synced_names[curData->env1_release_synced]);
                    continue;
                }
                if (myInstance->tags[env1_velocity_sensitivity_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_velocity_sensitivity = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_velocity_sensitivity = (TJBox_Float32)JBox_GetNumber(env1_velocity_sensitivity);
                    WriteDebug("Envelope 1 Velocity Sensitivity: %f\n", curData->env1_velocity_sensitivity);
                    continue;
                }
                if (myInstance->tags[env1_curve_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_curve = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_curve = (TJBox_Float32)JBox_GetNumber(env1_curve);
                    WriteDebug("Envelope 1 Curve: %f\n", curData->env1_curve);
                    continue;
                }
                if (myInstance->tags[env1_mode_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env1_mode_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->env1_mode_selection = (int)JBox_GetNumber(env1_mode_selection);
                    WriteDebug("Envelope 1 Mode: %s\n", env1_mode_selection_names[curData->env1_mode_selection]);
                    continue;
                }
                if (myInstance->tags[env2_attack_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_attack = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_attack = (TJBox_Float32)JBox_GetNumber(env2_attack);
                    WriteDebug("Envelope 2 Attack: %f\n", curData->env2_attack);
                    continue;
                }
                if (myInstance->tags[env2_attack_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_attack_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_attack_synced = (int)JBox_GetNumber(env2_attack_synced);
                    WriteDebug("Envelope 2 Attack Synced: %s\n", env2_attack_synced_names[curData->env2_attack_synced]);
                    continue;
                }
                if (myInstance->tags[env2_decay_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_decay = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_decay = (TJBox_Float32)JBox_GetNumber(env2_decay);
                    WriteDebug("Envelope 2 Decay: %f\n", curData->env2_decay);
                    continue;
                }
                if (myInstance->tags[env2_decay_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_decay_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_decay_synced = (int)JBox_GetNumber(env2_decay_synced);
                    WriteDebug("Envelope 2 Decay Synced: %s\n", env2_decay_synced_names[curData->env2_decay_synced]);
                    continue;
                }
                if (myInstance->tags[env2_sustain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_sustain = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_sustain = (TJBox_Float32)JBox_GetNumber(env2_sustain);
                    WriteDebug("Envelope 2 Sustain: %f\n", curData->env2_sustain);
                    continue;
                }
                if (myInstance->tags[env2_release_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_release = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_release = (TJBox_Float32)JBox_GetNumber(env2_release);
                    WriteDebug("Envelope 2 Release: %f\n", curData->env2_release);
                    continue;
                }
                if (myInstance->tags[env2_release_synced_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_release_synced = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_release_synced = (int)JBox_GetNumber(env2_release_synced);
                    WriteDebug("Envelope 2 Release Synced: %s\n", env2_release_synced_names[curData->env2_release_synced]);
                    continue;
                }
                if (myInstance->tags[env2_velocity_sensitivity_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_velocity_sensitivity = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_velocity_sensitivity = (TJBox_Float32)JBox_GetNumber(env2_velocity_sensitivity);
                    WriteDebug("Envelope 2 Velocity Sensitivity: %f\n", curData->env2_velocity_sensitivity);
                    continue;
                }
                if (myInstance->tags[env2_curve_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_curve = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_curve = (TJBox_Float32)JBox_GetNumber(env2_curve);
                    WriteDebug("Envelope 2 Curve: %f\n", curData->env2_curve);
                    continue;
                }
                if (myInstance->tags[env2_mode_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env2_mode_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->env2_mode_selection = (int)JBox_GetNumber(env2_mode_selection);
                    WriteDebug("Envelope 2 Mode: %s\n", env2_mode_selection_names[curData->env2_mode_selection]);
                    continue;
                }
                if (myInstance->tags[amp_level_db_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_level_db = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_level_db = (TJBox_Float32)JBox_GetNumber(amp_level_db);
                    WriteDebug("Amp Level: %f\n", curData->amp_level_db);
                    continue;
                }
                if (myInstance->tags[amp_level_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_level_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_level_mode = (int)JBox_GetNumber(amp_level_mode);
                    WriteDebug("Amp Level Mode: %s\n", amp_level_mode_names[curData->amp_level_mode]);
                    continue;
                }
                if (myInstance->tags[amp_drive_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_drive = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_drive = (TJBox_Float32)JBox_GetNumber(amp_drive);
                    WriteDebug("Amp Drive: %f\n", curData->amp_drive);
                    continue;
                }
                if (myInstance->tags[amp_control_mod_1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_control_mod_1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_control_mod_1_amount = (TJBox_Float32)JBox_GetNumber(amp_control_mod_1_amount);
                    WriteDebug("Amp Control Mod 1 Amount: %f\n", curData->amp_control_mod_1_amount);
                    continue;
                }
                if (myInstance->tags[amp_control_mod_1_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_control_mod_1_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_control_mod_1_selection = (int)JBox_GetNumber(amp_control_mod_1_selection);
                    WriteDebug("Amp Control Mod 1 Selection: %s\n", amp_control_mod_1_selection_names[curData->amp_control_mod_1_selection]);
                    continue;
                }
                if (myInstance->tags[amp_control_mod_2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_control_mod_2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_control_mod_2_amount = (TJBox_Float32)JBox_GetNumber(amp_control_mod_2_amount);
                    WriteDebug("Amp Control Mod 2 Amount: %f\n", curData->amp_control_mod_2_amount);
                    continue;
                }
                if (myInstance->tags[amp_control_mod_2_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_control_mod_2_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_control_mod_2_selection = (int)JBox_GetNumber(amp_control_mod_2_selection);
                    WriteDebug("Amp Control Mod 2 Selection: %s\n", amp_control_mod_2_selection_names[curData->amp_control_mod_2_selection]);
                    continue;
                }
                if (myInstance->tags[amp_pan_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_pan_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_pan_mod_amount = (TJBox_Float32)JBox_GetNumber(amp_pan_mod_amount);
                    WriteDebug("Amp Pan Mod Amount: %f\n", curData->amp_pan_mod_amount);
                    continue;
                }
                if (myInstance->tags[amp_pan_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_pan_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_pan_mod_selection = (int)JBox_GetNumber(amp_pan_mod_selection);
                    WriteDebug("Amp Pan Mod Selection: %s\n", amp_pan_mod_selection_names[curData->amp_pan_mod_selection]);
                    continue;
                }
                if (myInstance->tags[amp_signal_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_signal_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_signal_mod_selection = (int)JBox_GetNumber(amp_signal_mod_selection);
                    WriteDebug("Amp Signal Mod Selection: %s\n", amp_signal_mod_selection_names[curData->amp_signal_mod_selection]);
                    continue;
                }
                if (myInstance->tags[note_on_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[pitch_bend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                    curData->pitch_bend = (TJBox_Float32)JBox_GetNumber(pitch_bend);
                    WriteDebug("Pitch Wheel: %f\n", curData->pitch_bend);
                    continue;
                }
                if (myInstance->tags[mod_wheel_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_wheel = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_wheel = (TJBox_Float32)JBox_GetNumber(mod_wheel);
                    WriteDebug("Mod Wheel: %f\n", curData->mod_wheel);
                    continue;
                }
                if (myInstance->tags[expression_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value expression = iPropertyDiffs[i].fCurrentValue;
                    curData->expression = (TJBox_Float32)JBox_GetNumber(expression);
                    WriteDebug("Expression: %f\n", curData->expression);
                    continue;
                }
                if (myInstance->tags[aftertouch_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value aftertouch = iPropertyDiffs[i].fCurrentValue;
                    curData->aftertouch = (TJBox_Float32)JBox_GetNumber(aftertouch);
                    WriteDebug("Aftertouch: %f\n", curData->aftertouch);
                    continue;
                }
                if (myInstance->tags[breath_control_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value breath_control = iPropertyDiffs[i].fCurrentValue;
                    curData->breath_control = (TJBox_Float32)JBox_GetNumber(breath_control);
                    WriteDebug("Breath_control: %f\n", curData->breath_control);
                    continue;
                }
                if (myInstance->tags[sustain_pedal_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value sustain_pedal = iPropertyDiffs[i].fCurrentValue;
                    curData->sustain_pedal = (TJBox_Float32)JBox_GetNumber(sustain_pedal);
                    WriteDebug("Sustain_pedal: %f\n", curData->sustain_pedal);
                    continue;
                }
                if (myInstance->tags[bend_range_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value bend_range = iPropertyDiffs[i].fCurrentValue;
                    curData->bend_range = (int)JBox_GetNumber(bend_range);
                    WriteDebug("Bend Range: %s\n", bend_range_names[curData->bend_range]);
                    continue;
                }
                if (myInstance->tags[pitch_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value pitch_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->pitch_mod_amount = (TJBox_Float32)JBox_GetNumber(pitch_mod_amount);
                    WriteDebug("Pitch Mod Amount: %f\n", curData->pitch_mod_amount);
                    continue;
                }
                if (myInstance->tags[pitch_mod_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value pitch_mod_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->pitch_mod_selection = (int)JBox_GetNumber(pitch_mod_selection);
                    WriteDebug("Pitch Mod Selection: %s\n", pitch_mod_selection_names[curData->pitch_mod_selection]);
                    continue;
                }
                if (myInstance->tags[polyphony_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value polyphony = iPropertyDiffs[i].fCurrentValue;
                    curData->polyphony = (int)JBox_GetNumber(polyphony);
                    WriteDebug("Polyphony: %s\n", polyphony_names[curData->polyphony]);
                    continue;
                }
                if (myInstance->tags[keyboard_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value keyboard_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->keyboard_mode = (int)JBox_GetNumber(keyboard_mode);
                    WriteDebug("Keyboard Mode: %s\n", keyboard_mode_names[curData->keyboard_mode]);
                    continue;
                }
                if (myInstance->tags[glide_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value glide_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->glide_amount = (TJBox_Float32)JBox_GetNumber(glide_amount);
                    WriteDebug("Glide Amount: %f\n", curData->glide_amount);
                    continue;
                }
                if (myInstance->tags[unison_density_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value unison_density = iPropertyDiffs[i].fCurrentValue;
                    curData->unison_density = (int)JBox_GetNumber(unison_density);
                    WriteDebug("Unison Density: %d\n", curData->unison_density);
                    continue;
                }
                if (myInstance->tags[unison_detune_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value unison_detune = iPropertyDiffs[i].fCurrentValue;
                    curData->unison_detune = (TJBox_Float32)JBox_GetNumber(unison_detune);
                    WriteDebug("Unison Detune: %f\n", curData->unison_detune);
                    continue;
                }
                if (myInstance->tags[unison_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value unison_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->unison_spread = (TJBox_Float32)JBox_GetNumber(unison_spread);
                    WriteDebug("Unison Spread: %f\n", curData->unison_spread);
                    continue;
                }
                if (myInstance->tags[modbus1_source_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus1_source_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus1_source_selection = (int)JBox_GetNumber(modbus1_source_selection);
                    WriteDebug("Modulation Bus 1 Source Selection: %s\n", modbus1_source_selection_names[curData->modbus1_source_selection]);
                    continue;
                }
                if (myInstance->tags[modbus1_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus1_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus1_scale_amount = (TJBox_Float32)JBox_GetNumber(modbus1_scale_amount);
                    WriteDebug("Modulation Bus 1 Scale Amount: %f\n", curData->modbus1_scale_amount);
                    continue;
                }
                if (myInstance->tags[modbus1_scale_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus1_scale_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus1_scale_selection = (int)JBox_GetNumber(modbus1_scale_selection);
                    WriteDebug("Modulation Bus 1 Scale Selection: %s\n", modbus1_scale_selection_names[curData->modbus1_scale_selection]);
                    continue;
                }
                if (myInstance->tags[modbus2_source_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus2_source_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus2_source_selection = (int)JBox_GetNumber(modbus2_source_selection);
                    WriteDebug("Modulation Bus 2 Source Selection: %s\n", modbus2_source_selection_names[curData->modbus2_source_selection]);
                    continue;
                }
                if (myInstance->tags[modbus2_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus2_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus2_scale_amount = (TJBox_Float32)JBox_GetNumber(modbus2_scale_amount);
                    WriteDebug("Modulation Bus 2 Scale Amount: %f\n", curData->modbus2_scale_amount);
                    continue;
                }
                if (myInstance->tags[modbus2_scale_selection_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value modbus2_scale_selection = iPropertyDiffs[i].fCurrentValue;
                    curData->modbus2_scale_selection = (int)JBox_GetNumber(modbus2_scale_selection);
                    WriteDebug("Modulation Bus 2 Scale Selection: %s\n", modbus2_scale_selection_names[curData->modbus2_scale_selection]);
                    continue;
                }
                if (myInstance->tags[lfo1_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_rate = (TJBox_Float32)JBox_GetNumber(lfo1_rate);
                    WriteDebug("LFO 1 Rate: %f\n", curData->lfo1_rate);
                    continue;
                }
                if (myInstance->tags[lfo1_sync_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_sync_time = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_sync_time = (int)JBox_GetNumber(lfo1_sync_time);
                    WriteDebug("LFO 1 Sync Time: %s\n", lfo1_sync_time_names[curData->lfo1_sync_time]);
                    continue;
                }
                if (myInstance->tags[lfo1_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_mode = (int)JBox_GetNumber(lfo1_mode);
                    WriteDebug("LFO 1 Mode Selection: %s\n", lfo1_mode_names[curData->lfo1_mode]);
                    continue;
                }
                if (myInstance->tags[lfo1_lamp_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo2_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_rate = (TJBox_Float32)JBox_GetNumber(lfo2_rate);
                    WriteDebug("LFO 2 Rate: %f\n", curData->lfo2_rate);
                    continue;
                }
                if (myInstance->tags[lfo2_sync_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_sync_time = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_sync_time = (int)JBox_GetNumber(lfo2_sync_time);
                    WriteDebug("LFO 2 Sync Time: %s\n", lfo2_sync_time_names[curData->lfo2_sync_time]);
                    continue;
                }
                if (myInstance->tags[lfo2_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_mode = (int)JBox_GetNumber(lfo2_mode);
                    WriteDebug("LFO 2 Mode Selection: %s\n", lfo2_mode_names[curData->lfo2_mode]);
                    continue;
                }
                if (myInstance->tags[lfo2_lamp_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[fx_chorus_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_enable = (int)JBox_GetNumber(fx_chorus_enable);
                    WriteDebug("Chorus Enable: %s\n", fx_chorus_enable_names[curData->fx_chorus_enable]);
                    continue;
                }
                if (myInstance->tags[fx_chorus_delay_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_delay = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_delay = (TJBox_Float32)JBox_GetNumber(fx_chorus_delay);
                    WriteDebug("Chorus Delay: %f\n", curData->fx_chorus_delay);
                    continue;
                }
                if (myInstance->tags[fx_chorus_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_rate = (TJBox_Float32)JBox_GetNumber(fx_chorus_rate);
                    WriteDebug("Chorus Rate: %f\n", curData->fx_chorus_rate);
                    continue;
                }
                if (myInstance->tags[fx_chorus_depth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_depth = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_depth = (TJBox_Float32)JBox_GetNumber(fx_chorus_depth);
                    WriteDebug("Chorus Depth: %f\n", curData->fx_chorus_depth);
                    continue;
                }
                if (myInstance->tags[fx_chorus_feedback_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_feedback = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_feedback = (TJBox_Float32)JBox_GetNumber(fx_chorus_feedback);
                    WriteDebug("Chorus Feedback: %f\n", curData->fx_chorus_feedback);
                    continue;
                }
                if (myInstance->tags[fx_chorus_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_mix = (TJBox_Float32)JBox_GetNumber(fx_chorus_mix);
                    WriteDebug("Chorus Mix: %f\n", curData->fx_chorus_mix);
                    continue;
                }
                if (myInstance->tags[fx_phaser_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_enable = (int)JBox_GetNumber(fx_phaser_enable);
                    WriteDebug("Phaser Enable: %s\n", fx_phaser_enable_names[curData->fx_phaser_enable]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_notches_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_notches = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_notches = (int)JBox_GetNumber(fx_phaser_notches);
                    WriteDebug("Phaser Number of Notches: %s\n", fx_phaser_notches_names[curData->fx_phaser_notches]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_width_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_width = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_width = (TJBox_Float32)JBox_GetNumber(fx_phaser_width);
                    WriteDebug("Phaser Notch Width: %f\n", curData->fx_phaser_width);
                    continue;
                }
                if (myInstance->tags[fx_phaser_frequency_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_frequency = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_frequency = (TJBox_Float32)JBox_GetNumber(fx_phaser_frequency);
                    WriteDebug("Phaser Frequency: %f\n", curData->fx_phaser_frequency);
                    continue;
                }
                if (myInstance->tags[fx_phaser_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_mod_amount = (TJBox_Float32)JBox_GetNumber(fx_phaser_mod_amount);
                    WriteDebug("Phaser Modulation Amount: %f\n", curData->fx_phaser_mod_amount);
                    continue;
                }
                if (myInstance->tags[fx_phaser_feedback_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_feedback = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_feedback = (TJBox_Float32)JBox_GetNumber(fx_phaser_feedback);
                    WriteDebug("Phaser Feedback: %f\n", curData->fx_phaser_feedback);
                    continue;
                }
                if (myInstance->tags[fx_phaser_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_rate = (int)JBox_GetNumber(fx_phaser_rate);
                    WriteDebug("Phaser Modulation Rate: %s\n", fx_phaser_rate_names[curData->fx_phaser_rate]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_offset = (TJBox_Float32)JBox_GetNumber(fx_phaser_offset);
                    WriteDebug("Phaser Phase Offset: %f\n", curData->fx_phaser_offset);
                    continue;
                }
                if (myInstance->tags[fx_phaser_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_mix = (TJBox_Float32)JBox_GetNumber(fx_phaser_mix);
                    WriteDebug("Phaser Mix: %f\n", curData->fx_phaser_mix);
                    continue;
                }
                if (myInstance->tags[fx_distortion_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_enable = (int)JBox_GetNumber(fx_distortion_enable);
                    WriteDebug("Distortion Enable: %s\n", fx_distortion_enable_names[curData->fx_distortion_enable]);
                    continue;
                }
                if (myInstance->tags[fx_distortion_drive_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_drive = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_drive = (TJBox_Float32)JBox_GetNumber(fx_distortion_drive);
                    WriteDebug("Distortion Drive: %f\n", curData->fx_distortion_drive);
                    continue;
                }
                if (myInstance->tags[fx_distortion_low_cut_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_low_cut = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_low_cut = (TJBox_Float32)JBox_GetNumber(fx_distortion_low_cut);
                    WriteDebug("Distortion Low Cut: %f\n", curData->fx_distortion_low_cut);
                    continue;
                }
                if (myInstance->tags[fx_distortion_high_cut_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_high_cut = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_high_cut = (TJBox_Float32)JBox_GetNumber(fx_distortion_high_cut);
                    WriteDebug("Distortion High Cut: %f\n", curData->fx_distortion_high_cut);
                    continue;
                }
                if (myInstance->tags[fx_distortion_type_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_type = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_type = (int)JBox_GetNumber(fx_distortion_type);
                    WriteDebug("Distortion Type: %s\n", fx_distortion_type_names[curData->fx_distortion_type]);
                    continue;
                }
                if (myInstance->tags[fx_distortion_level_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_level = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_level = (TJBox_Float32)JBox_GetNumber(fx_distortion_level);
                    WriteDebug("Distortion Level: %f\n", curData->fx_distortion_level);
                    continue;
                }
                if (myInstance->tags[fx_distortion_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_mix = (TJBox_Float32)JBox_GetNumber(fx_distortion_mix);
                    WriteDebug("Distortion Mix: %f\n", curData->fx_distortion_mix);
                    continue;
                }
                if (myInstance->tags[fx_delay_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_enable = (int)JBox_GetNumber(fx_delay_enable);
                    WriteDebug("Delay Enable: %s\n", fx_delay_enable_names[curData->fx_delay_enable]);
                    continue;
                }
                if (myInstance->tags[fx_delay_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mode = (TJBox_Float32)JBox_GetNumber(fx_delay_mode);
                    WriteDebug("Delay Mode: %f\n", curData->fx_delay_mode);
                    continue;
                }
                if (myInstance->tags[fx_delay_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_time = (int)JBox_GetNumber(fx_delay_time);
                    WriteDebug("Delay Time: %s\n", fx_delay_time_names[curData->fx_delay_time]);
                    continue;
                }
                if (myInstance->tags[fx_delay_tone_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_tone = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_tone = (TJBox_Float32)JBox_GetNumber(fx_delay_tone);
                    WriteDebug("Delay Tone: %f\n", curData->fx_delay_tone);
                    continue;
                }
                if (myInstance->tags[fx_delay_drive_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_drive = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_drive = (TJBox_Float32)JBox_GetNumber(fx_delay_drive);
                    WriteDebug("Delay Drive: %f\n", curData->fx_delay_drive);
                    continue;
                }
                if (myInstance->tags[fx_delay_feedback_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_feedback = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_feedback = (TJBox_Float32)JBox_GetNumber(fx_delay_feedback);
                    WriteDebug("Delay Feedback: %f\n", curData->fx_delay_feedback);
                    continue;
                }
                if (myInstance->tags[fx_delay_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mod_amount = (TJBox_Float32)JBox_GetNumber(fx_delay_mod_amount);
                    WriteDebug("Delay Modulation Amount: %f\n", curData->fx_delay_mod_amount);
                    continue;
                }
                if (myInstance->tags[fx_delay_mod_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mod_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mod_rate = (TJBox_Float32)JBox_GetNumber(fx_delay_mod_rate);
                    WriteDebug("Delay Modulation Rate: %f\n", curData->fx_delay_mod_rate);
                    continue;
                }
                if (myInstance->tags[fx_delay_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mix = (TJBox_Float32)JBox_GetNumber(fx_delay_mix);
                    WriteDebug("Delay Mix: %f\n", curData->fx_delay_mix);
                    continue;
                }
                if (myInstance->tags[fx_reverb_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_enable = (int)JBox_GetNumber(fx_reverb_enable);
                    WriteDebug("Reverb Enable: %s\n", fx_reverb_enable_names[curData->fx_reverb_enable]);
                    continue;
                }
                if (myInstance->tags[fx_reverb_low_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_low_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_low_time = (TJBox_Float32)JBox_GetNumber(fx_reverb_low_time);
                    WriteDebug("Reverb Low Time: %f\n", curData->fx_reverb_low_time);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mid_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mid_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mid_time = (TJBox_Float32)JBox_GetNumber(fx_reverb_mid_time);
                    WriteDebug("Reverb Mid Time: %f\n", curData->fx_reverb_mid_time);
                    continue;
                }
                if (myInstance->tags[fx_reverb_crossover_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_crossover = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_crossover = (TJBox_Float32)JBox_GetNumber(fx_reverb_crossover);
                    WriteDebug("Reverb Low-Mid Crossover: %f\n", curData->fx_reverb_crossover);
                    continue;
                }
                if (myInstance->tags[fx_reverb_damping_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_damping = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_damping = (TJBox_Float32)JBox_GetNumber(fx_reverb_damping);
                    WriteDebug("Reverb Damping: %f\n", curData->fx_reverb_damping);
                    continue;
                }
                if (myInstance->tags[fx_reverb_delay_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_delay = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_delay = (TJBox_Float32)JBox_GetNumber(fx_reverb_delay);
                    WriteDebug("Reverb Input Delay: %f\n", curData->fx_reverb_delay);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mod_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mod_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mod_amount = (TJBox_Float32)JBox_GetNumber(fx_reverb_mod_amount);
                    WriteDebug("Reverb Modulation Amount: %f\n", curData->fx_reverb_mod_amount);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mod_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mod_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mod_rate = (TJBox_Float32)JBox_GetNumber(fx_reverb_mod_rate);
                    WriteDebug("Reverb Modulation Rate: %f\n", curData->fx_reverb_mod_rate);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mix = (TJBox_Float32)JBox_GetNumber(fx_reverb_mix);
                    WriteDebug("Reverb Mix: %f\n", curData->fx_reverb_mix);
                    continue;
                }
                if (myInstance->tags[fx_chorus_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_chorus_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_chorus_slot = (int)JBox_GetNumber(fx_chorus_slot);
                    WriteDebug("Chorus Slot: %d\n", curData->fx_chorus_slot);
                    continue;
                }
                if (myInstance->tags[fx_phaser_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_slot = (int)JBox_GetNumber(fx_phaser_slot);
                    WriteDebug("Phaser Slot: %d\n", curData->fx_phaser_slot);
                    continue;
                }
                if (myInstance->tags[fx_distortion_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_distortion_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_distortion_slot = (int)JBox_GetNumber(fx_distortion_slot);
                    WriteDebug("Distortion Slot: %d\n", curData->fx_distortion_slot);
                    continue;
                }
                if (myInstance->tags[fx_delay_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_slot = (int)JBox_GetNumber(fx_delay_slot);
                    WriteDebug("Delay Slot: %d\n", curData->fx_delay_slot);
                    continue;
                }
                if (myInstance->tags[fx_reverb_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_slot = (int)JBox_GetNumber(fx_reverb_slot);
                    WriteDebug("Reverb Slot: %d\n", curData->fx_reverb_slot);
                    continue;
                }
                if (myInstance->tags[sine_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[sine_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[sine_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[tri_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[tri_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[tri_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[saw_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[saw_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[saw_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[rect_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[rect_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[rect_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[var_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[var_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[var_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[audio_in_osc1_frequency_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc1_frequency_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_frequency_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc1_frequency_trim);
                    WriteDebug("Audio Input OSC1 Frequency Trim: %f\n", curData->audio_in_osc1_frequency_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc1_linear_fm_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc1_linear_fm_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_linear_fm_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc1_linear_fm_trim);
                    WriteDebug("Audio Input OSC1 Linear FM Trim: %f\n", curData->audio_in_osc1_linear_fm_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc1_shape_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc1_shape_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_shape_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc1_shape_trim);
                    WriteDebug("Audio Input OSC1 Shape Trim: %f\n", curData->audio_in_osc1_shape_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc2_frequency_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc2_frequency_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_frequency_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc2_frequency_trim);
                    WriteDebug("Audio Input OSC2 Frequency Trim: %f\n", curData->audio_in_osc2_frequency_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc2_linear_fm_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc2_linear_fm_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_linear_fm_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc2_linear_fm_trim);
                    WriteDebug("Audio Input OSC2 Linear FM Trim: %f\n", curData->audio_in_osc2_linear_fm_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc2_shape_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc2_shape_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_shape_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc2_shape_trim);
                    WriteDebug("Audio Input OSC2 Shape Trim: %f\n", curData->audio_in_osc2_shape_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc3_frequency_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc3_frequency_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_frequency_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc3_frequency_trim);
                    WriteDebug("Audio Input OSC3 Frequency Trim: %f\n", curData->audio_in_osc3_frequency_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc3_linear_fm_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc3_linear_fm_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_linear_fm_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc3_linear_fm_trim);
                    WriteDebug("Audio Input OSC3 Linear FM Trim: %f\n", curData->audio_in_osc3_linear_fm_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_osc3_shape_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_osc3_shape_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_shape_trim = (TJBox_Float32)JBox_GetNumber(audio_in_osc3_shape_trim);
                    WriteDebug("Audio Input OSC3 Shape Trim: %f\n", curData->audio_in_osc3_shape_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_filter_frequency_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_filter_frequency_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_frequency_trim = (TJBox_Float32)JBox_GetNumber(audio_in_filter_frequency_trim);
                    WriteDebug("Audio Input Filter Frequency Trim: %f\n", curData->audio_in_filter_frequency_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_filter_resonance_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_filter_resonance_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_resonance_trim = (TJBox_Float32)JBox_GetNumber(audio_in_filter_resonance_trim);
                    WriteDebug("Audio Input Filter Resonance Trim: %f\n", curData->audio_in_filter_resonance_trim);
                    continue;
                }
                if (myInstance->tags[cv_in_amp_control_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cv_in_amp_control_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_control_trim = (TJBox_Float32)JBox_GetNumber(cv_in_amp_control_trim);
                    WriteDebug("CV Input Amp Control Trim: %f\n", curData->cv_in_amp_control_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_amp_control_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_amp_control_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_control_trim = (TJBox_Float32)JBox_GetNumber(audio_in_amp_control_trim);
                    WriteDebug("Audio Input Amp Control Trim: %f\n", curData->audio_in_amp_control_trim);
                    continue;
                }
                if (myInstance->tags[audio_in_amp_pan_trim_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value audio_in_amp_pan_trim = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_pan_trim = (TJBox_Float32)JBox_GetNumber(audio_in_amp_pan_trim);
                    WriteDebug("Audio Input Amp Pan Trim: %f\n", curData->audio_in_amp_pan_trim);
                    continue;
                }
                if (myInstance->tags[version_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value version = iPropertyDiffs[i].fCurrentValue;
                    curData->version = (int)JBox_GetNumber(version);
                    WriteDebug("Version: %s\n", version_names[curData->version]);
                    continue;
                }
                if (myInstance->tags[osc1_tracking_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_tracking = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_tracking = (TJBox_Float32)JBox_GetNumber(osc1_tracking);
                    WriteDebug("Oscillator 1 Tracking: %f\n", curData->osc1_tracking);
                    continue;
                }
                if (myInstance->tags[osc2_tracking_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_tracking = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_tracking = (TJBox_Float32)JBox_GetNumber(osc2_tracking);
                    WriteDebug("Oscillator 2 Tracking: %f\n", curData->osc2_tracking);
                    continue;
                }
                if (myInstance->tags[osc3_tracking_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_tracking = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_tracking = (TJBox_Float32)JBox_GetNumber(osc3_tracking);
                    WriteDebug("Oscillator 3 Tracking: %f\n", curData->osc3_tracking);
                    continue;
                }
                if (myInstance->tags[drive_cpu_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value drive_cpu = iPropertyDiffs[i].fCurrentValue;
                    curData->drive_cpu = (int)JBox_GetNumber(drive_cpu);
                    WriteDebug("Drive CPU Usage: %s\n", drive_cpu_names[curData->drive_cpu]);
                    continue;
                }
                if (myInstance->tags[osc_cpu_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_cpu = iPropertyDiffs[i].fCurrentValue;
                    curData->osc_cpu = (int)JBox_GetNumber(osc_cpu);
                    WriteDebug("Oscillator CPU Usage: %s\n", osc_cpu_names[curData->osc_cpu]);
                    continue;
                }
                if (myInstance->tags[osc_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->osc_mode = (int)JBox_GetNumber(osc_mode);
                    WriteDebug("Oscillator Mode: %s\n", osc_mode_names[curData->osc_mode]);
                    continue;
                }
                if (myInstance->tags[osc_jitter_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_jitter = iPropertyDiffs[i].fCurrentValue;
                    curData->osc_jitter = (TJBox_Float32)JBox_GetNumber(osc_jitter);
                    WriteDebug("Oscillator Jitter: %f\n", curData->osc_jitter);
                    continue;
                }
                if (myInstance->tags[osc_drift_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_drift = iPropertyDiffs[i].fCurrentValue;
                    curData->osc_drift = (TJBox_Float32)JBox_GetNumber(osc_drift);
                    WriteDebug("Oscillator Drift: %f\n", curData->osc_drift);
                    continue;
                }
                if (myInstance->tags[filters_drive_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_drive = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_drive = (TJBox_Float32)JBox_GetNumber(filters_drive);
                    WriteDebug("Filters Drive: %f\n", curData->filters_drive);
                    continue;
                }
                if (myInstance->tags[filters_compensation_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filters_compensation = iPropertyDiffs[i].fCurrentValue;
                    curData->filters_compensation = (TJBox_Float32)JBox_GetNumber(filters_compensation);
                    WriteDebug("Filters Resonance Compensation: %f\n", curData->filters_compensation);
                    continue;
                }
                if (myInstance->tags[mixer_drive_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mixer_drive_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->mixer_drive_mode = (int)JBox_GetNumber(mixer_drive_mode);
                    WriteDebug("Drive Mode: %s\n", mixer_drive_mode_names[curData->mixer_drive_mode]);
                    continue;
                }
                if (myInstance->tags[amp_drive_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_drive_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_drive_mode = (int)JBox_GetNumber(amp_drive_mode);
                    WriteDebug("Drive Mode: %s\n", amp_drive_mode_names[curData->amp_drive_mode]);
                    continue;
                }
            }
            // update environment
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/environment")) {
                if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                    curData->master_tune = (int)JBox_GetNumber(master_tune);
                    curData->master_tune_value = 440*powf(2, curData->master_tune/1200.0f);
                    WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
                    continue;
                }
                if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                    WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
                    continue;
                }
                if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                    WriteDebug("Instance ID!\n");
                    continue;
                }
            }
            // update transport
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/transport")) {
                if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                    TJBox_Float32 play_pos = (TJBox_Float32)JBox_GetNumber(value);
                    curData->play_pos = play_pos;
                    curDSP->transport(play_pos);
                    play_pos_updated = true;
                    continue;
                }
                if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                    curData->tempo = (TJBox_Float32)JBox_GetNumber(tempo);
                    WriteDebug("Tempo: %f\n", curData->tempo);
                    continue;
                }
                if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                    curDSP->reset();
                    continue;
                }
            }
            if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC1 Frequency Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc1_frequency_buffer = value;
                    myBuffers->audio_in_osc1_frequency_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC1 Linear FM Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc1_linear_fm_buffer = value;
                    myBuffers->audio_in_osc1_linear_fm_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC1 Shape Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc1_shape_buffer = value;
                    myBuffers->audio_in_osc1_shape_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC2 Frequency Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc2_frequency_buffer = value;
                    myBuffers->audio_in_osc2_frequency_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC2 Linear FM Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc2_linear_fm_buffer = value;
                    myBuffers->audio_in_osc2_linear_fm_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC2 Shape Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc2_shape_buffer = value;
                    myBuffers->audio_in_osc2_shape_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC3 Frequency Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc3_frequency_buffer = value;
                    myBuffers->audio_in_osc3_frequency_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC3 Linear FM Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc3_linear_fm_buffer = value;
                    myBuffers->audio_in_osc3_linear_fm_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input OSC3 Shape Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_osc3_shape_buffer = value;
                    myBuffers->audio_in_osc3_shape_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Filter Frequency Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_filter_frequency_buffer = value;
                    myBuffers->audio_in_filter_frequency_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Filter Resonance Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_filter_resonance_buffer = value;
                    myBuffers->audio_in_filter_resonance_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Filter Signal 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_filter_signal_1_buffer = value;
                    myBuffers->audio_in_filter_signal_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Filter Signal 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_filter_signal_2_buffer = value;
                    myBuffers->audio_in_filter_signal_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_control");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Amp Control Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_amp_control_buffer = value;
                    myBuffers->audio_in_amp_control_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Amp Pan Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_amp_pan_buffer = value;
                    myBuffers->audio_in_amp_pan_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Amp Signal 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_amp_signal_1_buffer = value;
                    myBuffers->audio_in_amp_signal_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Amp Signal 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_amp_signal_2_buffer = value;
                    myBuffers->audio_in_amp_signal_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_1_buffer = value;
                    myBuffers->audio_in_general_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_2_buffer = value;
                    myBuffers->audio_in_general_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 3 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_3_buffer = value;
                    myBuffers->audio_in_general_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 4 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_4_buffer = value;
                    myBuffers->audio_in_general_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 5 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_5_buffer = value;
                    myBuffers->audio_in_general_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input General 6 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_general_6_buffer = value;
                    myBuffers->audio_in_general_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc1_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_frequency_connected = JBox_GetBoolean(audio_in_osc1_frequency_connected) != 0;
                    WriteDebug("Audio Input OSC1 Frequency Connected: %s\n", bool_names[curData->audio_in_osc1_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc1_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_linear_fm_connected = JBox_GetBoolean(audio_in_osc1_linear_fm_connected) != 0;
                    WriteDebug("Audio Input OSC1 Linear FM Connected: %s\n", bool_names[curData->audio_in_osc1_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc1_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc1_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc1_shape_connected = JBox_GetBoolean(audio_in_osc1_shape_connected) != 0;
                    WriteDebug("Audio Input OSC1 Shape Connected: %s\n", bool_names[curData->audio_in_osc1_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc2_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_frequency_connected = JBox_GetBoolean(audio_in_osc2_frequency_connected) != 0;
                    WriteDebug("Audio Input OSC2 Frequency Connected: %s\n", bool_names[curData->audio_in_osc2_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc2_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_linear_fm_connected = JBox_GetBoolean(audio_in_osc2_linear_fm_connected) != 0;
                    WriteDebug("Audio Input OSC2 Linear FM Connected: %s\n", bool_names[curData->audio_in_osc2_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc2_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc2_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc2_shape_connected = JBox_GetBoolean(audio_in_osc2_shape_connected) != 0;
                    WriteDebug("Audio Input OSC2 Shape Connected: %s\n", bool_names[curData->audio_in_osc2_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc3_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_frequency_connected = JBox_GetBoolean(audio_in_osc3_frequency_connected) != 0;
                    WriteDebug("Audio Input OSC3 Frequency Connected: %s\n", bool_names[curData->audio_in_osc3_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc3_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_linear_fm_connected = JBox_GetBoolean(audio_in_osc3_linear_fm_connected) != 0;
                    WriteDebug("Audio Input OSC3 Linear FM Connected: %s\n", bool_names[curData->audio_in_osc3_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_osc3_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_osc3_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_osc3_shape_connected = JBox_GetBoolean(audio_in_osc3_shape_connected) != 0;
                    WriteDebug("Audio Input OSC3 Shape Connected: %s\n", bool_names[curData->audio_in_osc3_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_filter_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_frequency_connected = JBox_GetBoolean(audio_in_filter_frequency_connected) != 0;
                    WriteDebug("Audio Input Filter Frequency Connected: %s\n", bool_names[curData->audio_in_filter_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_filter_resonance_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_resonance_connected = JBox_GetBoolean(audio_in_filter_resonance_connected) != 0;
                    WriteDebug("Audio Input Filter Resonance Connected: %s\n", bool_names[curData->audio_in_filter_resonance_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_filter_signal_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_signal_1_connected = JBox_GetBoolean(audio_in_filter_signal_1_connected) != 0;
                    WriteDebug("Audio Input Filter Signal 1 Connected: %s\n", bool_names[curData->audio_in_filter_signal_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_filter_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_filter_signal_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_filter_signal_2_connected = JBox_GetBoolean(audio_in_filter_signal_2_connected) != 0;
                    WriteDebug("Audio Input Filter Signal 2 Connected: %s\n", bool_names[curData->audio_in_filter_signal_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_control");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_amp_control_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_control_connected = JBox_GetBoolean(audio_in_amp_control_connected) != 0;
                    WriteDebug("Audio Input Amp Control Connected: %s\n", bool_names[curData->audio_in_amp_control_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_amp_pan_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_pan_connected = JBox_GetBoolean(audio_in_amp_pan_connected) != 0;
                    WriteDebug("Audio Input Amp Pan Connected: %s\n", bool_names[curData->audio_in_amp_pan_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_amp_signal_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_signal_1_connected = JBox_GetBoolean(audio_in_amp_signal_1_connected) != 0;
                    WriteDebug("Audio Input Amp Signal 1 Connected: %s\n", bool_names[curData->audio_in_amp_signal_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_amp_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_amp_signal_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_amp_signal_2_connected = JBox_GetBoolean(audio_in_amp_signal_2_connected) != 0;
                    WriteDebug("Audio Input Amp Signal 2 Connected: %s\n", bool_names[curData->audio_in_amp_signal_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_1_connected = JBox_GetBoolean(audio_in_general_1_connected) != 0;
                    WriteDebug("Audio Input General 1 Connected: %s\n", bool_names[curData->audio_in_general_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_2_connected = JBox_GetBoolean(audio_in_general_2_connected) != 0;
                    WriteDebug("Audio Input General 2 Connected: %s\n", bool_names[curData->audio_in_general_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_3_connected = JBox_GetBoolean(audio_in_general_3_connected) != 0;
                    WriteDebug("Audio Input General 3 Connected: %s\n", bool_names[curData->audio_in_general_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_4_connected = JBox_GetBoolean(audio_in_general_4_connected) != 0;
                    WriteDebug("Audio Input General 4 Connected: %s\n", bool_names[curData->audio_in_general_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_5_connected = JBox_GetBoolean(audio_in_general_5_connected) != 0;
                    WriteDebug("Audio Input General 5 Connected: %s\n", bool_names[curData->audio_in_general_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_general_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_general_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_general_6_connected = JBox_GetBoolean(audio_in_general_6_connected) != 0;
                    WriteDebug("Audio Input General 6 Connected: %s\n", bool_names[curData->audio_in_general_6_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC1 Sine Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc1_sine_buffer = value;
                    myBuffers->audio_out_osc1_sine_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC1 Triangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc1_triangular_buffer = value;
                    myBuffers->audio_out_osc1_triangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC1 Sawtooth Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc1_sawtooth_buffer = value;
                    myBuffers->audio_out_osc1_sawtooth_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC1 Rectangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc1_rectangular_buffer = value;
                    myBuffers->audio_out_osc1_rectangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC1 VK-1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc1_variable_buffer = value;
                    myBuffers->audio_out_osc1_variable_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC2 Sine Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc2_sine_buffer = value;
                    myBuffers->audio_out_osc2_sine_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC2 Triangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc2_triangular_buffer = value;
                    myBuffers->audio_out_osc2_triangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("AudioCV Output OSC2 Sawtooth Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc2_sawtooth_buffer = value;
                    myBuffers->audio_out_osc2_sawtooth_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC2 Rectangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc2_rectangular_buffer = value;
                    myBuffers->audio_out_osc2_rectangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC2 VK-1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc2_variable_buffer = value;
                    myBuffers->audio_out_osc2_variable_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC3 Sine Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc3_sine_buffer = value;
                    myBuffers->audio_out_osc3_sine_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC3 Triangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc3_triangular_buffer = value;
                    myBuffers->audio_out_osc3_triangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC3 Sawtooth Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc3_sawtooth_buffer = value;
                    myBuffers->audio_out_osc3_sawtooth_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC3 Rectangular Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc3_rectangular_buffer = value;
                    myBuffers->audio_out_osc3_rectangular_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output OSC3 VK-1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_osc3_variable_buffer = value;
                    myBuffers->audio_out_osc3_variable_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mixer 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_mixer_1_buffer = value;
                    myBuffers->audio_out_mixer_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mixer 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_mixer_2_buffer = value;
                    myBuffers->audio_out_mixer_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_pink_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Pink Noise Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_pink_noise_buffer = value;
                    myBuffers->audio_out_pink_noise_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_white_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output White Noise Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_white_noise_buffer = value;
                    myBuffers->audio_out_white_noise_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Filter 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_filter_1_buffer = value;
                    myBuffers->audio_out_filter_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Filter 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_filter_2_buffer = value;
                    myBuffers->audio_out_filter_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Amp 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_amp_1_buffer = value;
                    myBuffers->audio_out_amp_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Amp 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_amp_2_buffer = value;
                    myBuffers->audio_out_amp_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mod Bus 1 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_mod_bus_1_buffer = value;
                    myBuffers->audio_out_mod_bus_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mod Bus 2 Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_mod_bus_2_buffer = value;
                    myBuffers->audio_out_mod_bus_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc1_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc1_sine_connected = JBox_GetBoolean(audio_out_osc1_sine_connected) != 0;
                    WriteDebug("Audio Output OSC1 Sine Connected: %s\n", bool_names[curData->audio_out_osc1_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc1_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc1_triangular_connected = JBox_GetBoolean(audio_out_osc1_triangular_connected) != 0;
                    WriteDebug("Audio Output OSC1 Triangular Connected: %s\n", bool_names[curData->audio_out_osc1_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc1_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc1_sawtooth_connected = JBox_GetBoolean(audio_out_osc1_sawtooth_connected) != 0;
                    WriteDebug("Audio Output OSC1 Sawtooth Connected: %s\n", bool_names[curData->audio_out_osc1_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc1_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc1_rectangular_connected = JBox_GetBoolean(audio_out_osc1_rectangular_connected) != 0;
                    WriteDebug("Audio Output OSC1 Rectangular Connected: %s\n", bool_names[curData->audio_out_osc1_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc1_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc1_variable_connected = JBox_GetBoolean(audio_out_osc1_variable_connected) != 0;
                    WriteDebug("Audio Output OSC1 VK-1 Connected: %s\n", bool_names[curData->audio_out_osc1_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc2_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc2_sine_connected = JBox_GetBoolean(audio_out_osc2_sine_connected) != 0;
                    WriteDebug("Audio Output OSC2 Sine Connected: %s\n", bool_names[curData->audio_out_osc2_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc2_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc2_triangular_connected = JBox_GetBoolean(audio_out_osc2_triangular_connected) != 0;
                    WriteDebug("Audio Output OSC2 Triangular Connected: %s\n", bool_names[curData->audio_out_osc2_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc2_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc2_sawtooth_connected = JBox_GetBoolean(audio_out_osc2_sawtooth_connected) != 0;
                    WriteDebug("AudioCV Output OSC2 Sawtooth Connected: %s\n", bool_names[curData->audio_out_osc2_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc2_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc2_rectangular_connected = JBox_GetBoolean(audio_out_osc2_rectangular_connected) != 0;
                    WriteDebug("Audio Output OSC2 Rectangular Connected: %s\n", bool_names[curData->audio_out_osc2_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc2_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc2_variable_connected = JBox_GetBoolean(audio_out_osc2_variable_connected) != 0;
                    WriteDebug("Audio Output OSC2 VK-1 Connected: %s\n", bool_names[curData->audio_out_osc2_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc3_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc3_sine_connected = JBox_GetBoolean(audio_out_osc3_sine_connected) != 0;
                    WriteDebug("Audio Output OSC3 Sine Connected: %s\n", bool_names[curData->audio_out_osc3_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc3_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc3_triangular_connected = JBox_GetBoolean(audio_out_osc3_triangular_connected) != 0;
                    WriteDebug("Audio Output OSC3 Triangular Connected: %s\n", bool_names[curData->audio_out_osc3_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc3_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc3_sawtooth_connected = JBox_GetBoolean(audio_out_osc3_sawtooth_connected) != 0;
                    WriteDebug("Audio Output OSC3 Sawtooth Connected: %s\n", bool_names[curData->audio_out_osc3_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc3_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc3_rectangular_connected = JBox_GetBoolean(audio_out_osc3_rectangular_connected) != 0;
                    WriteDebug("Audio Output OSC3 Rectangular Connected: %s\n", bool_names[curData->audio_out_osc3_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_osc3_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_osc3_variable_connected = JBox_GetBoolean(audio_out_osc3_variable_connected) != 0;
                    WriteDebug("Audio Output OSC3 VK-1 Connected: %s\n", bool_names[curData->audio_out_osc3_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mixer_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mixer_1_connected = JBox_GetBoolean(audio_out_mixer_1_connected) != 0;
                    WriteDebug("Audio Output Mixer 1 Connected: %s\n", bool_names[curData->audio_out_mixer_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mixer_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mixer_2_connected = JBox_GetBoolean(audio_out_mixer_2_connected) != 0;
                    WriteDebug("Audio Output Mixer 2 Connected: %s\n", bool_names[curData->audio_out_mixer_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_pink_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_pink_noise_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_pink_noise_connected = JBox_GetBoolean(audio_out_pink_noise_connected) != 0;
                    WriteDebug("Audio Output Pink Noise Connected: %s\n", bool_names[curData->audio_out_pink_noise_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_white_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_white_noise_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_white_noise_connected = JBox_GetBoolean(audio_out_white_noise_connected) != 0;
                    WriteDebug("Audio Output White Noise Connected: %s\n", bool_names[curData->audio_out_white_noise_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_filter_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_filter_1_connected = JBox_GetBoolean(audio_out_filter_1_connected) != 0;
                    WriteDebug("Audio Output Filter 1 Connected: %s\n", bool_names[curData->audio_out_filter_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_filter_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_filter_2_connected = JBox_GetBoolean(audio_out_filter_2_connected) != 0;
                    WriteDebug("Audio Output Filter 2 Connected: %s\n", bool_names[curData->audio_out_filter_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_amp_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_amp_1_connected = JBox_GetBoolean(audio_out_amp_1_connected) != 0;
                    WriteDebug("Audio Output Amp 1 Connected: %s\n", bool_names[curData->audio_out_amp_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_amp_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_amp_2_connected = JBox_GetBoolean(audio_out_amp_2_connected) != 0;
                    WriteDebug("Audio Output Amp 2 Connected: %s\n", bool_names[curData->audio_out_amp_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mod_bus_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mod_bus_1_connected = JBox_GetBoolean(audio_out_mod_bus_1_connected) != 0;
                    WriteDebug("Audio Output Mod Bus 1 Connected: %s\n", bool_names[curData->audio_out_mod_bus_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mod_bus_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mod_bus_2_connected = JBox_GetBoolean(audio_out_mod_bus_2_connected) != 0;
                    WriteDebug("Audio Output Mod Bus 2 Connected: %s\n", bool_names[curData->audio_out_mod_bus_2_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC1 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC1 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC1 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC1 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC1 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC2 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC2 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("AudioCV Output OSC2 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC2 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC2 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC3 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC3 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC3 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC3 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output OSC3 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mixer 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mixer 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_pink_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Pink Noise DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_white_noise");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output White Noise DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Filter 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_filter_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Filter 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Amp 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Amp 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mod Bus 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mod Bus 2 DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_frequency_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_frequency_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_frequency_value);
                    if (curData->cv_in_osc1_frequency_value > 1.0) curData->cv_in_osc1_frequency_value = 1.0;
                    if (curData->cv_in_osc1_frequency_value < -1.0) curData->cv_in_osc1_frequency_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_linear_fm_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_linear_fm_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_linear_fm_value);
                    if (curData->cv_in_osc1_linear_fm_value > 1.0) curData->cv_in_osc1_linear_fm_value = 1.0;
                    if (curData->cv_in_osc1_linear_fm_value < -1.0) curData->cv_in_osc1_linear_fm_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_shape_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_shape_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_shape_value);
                    if (curData->cv_in_osc1_shape_value > 1.0) curData->cv_in_osc1_shape_value = 1.0;
                    if (curData->cv_in_osc1_shape_value < -1.0) curData->cv_in_osc1_shape_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_frequency_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_frequency_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_frequency_value);
                    if (curData->cv_in_osc2_frequency_value > 1.0) curData->cv_in_osc2_frequency_value = 1.0;
                    if (curData->cv_in_osc2_frequency_value < -1.0) curData->cv_in_osc2_frequency_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_linear_fm_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_linear_fm_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_linear_fm_value);
                    if (curData->cv_in_osc2_linear_fm_value > 1.0) curData->cv_in_osc2_linear_fm_value = 1.0;
                    if (curData->cv_in_osc2_linear_fm_value < -1.0) curData->cv_in_osc2_linear_fm_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_shape_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_shape_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_shape_value);
                    if (curData->cv_in_osc2_shape_value > 1.0) curData->cv_in_osc2_shape_value = 1.0;
                    if (curData->cv_in_osc2_shape_value < -1.0) curData->cv_in_osc2_shape_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_frequency_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_frequency_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_frequency_value);
                    if (curData->cv_in_osc3_frequency_value > 1.0) curData->cv_in_osc3_frequency_value = 1.0;
                    if (curData->cv_in_osc3_frequency_value < -1.0) curData->cv_in_osc3_frequency_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_linear_fm_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_linear_fm_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_linear_fm_value);
                    if (curData->cv_in_osc3_linear_fm_value > 1.0) curData->cv_in_osc3_linear_fm_value = 1.0;
                    if (curData->cv_in_osc3_linear_fm_value < -1.0) curData->cv_in_osc3_linear_fm_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_shape_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_shape_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_shape_value);
                    if (curData->cv_in_osc3_shape_value > 1.0) curData->cv_in_osc3_shape_value = 1.0;
                    if (curData->cv_in_osc3_shape_value < -1.0) curData->cv_in_osc3_shape_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_filter_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_filter_frequency_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_filter_frequency_value = (TJBox_Float32)JBox_GetNumber(cv_in_filter_frequency_value);
                    if (curData->cv_in_filter_frequency_value > 1.0) curData->cv_in_filter_frequency_value = 1.0;
                    if (curData->cv_in_filter_frequency_value < -1.0) curData->cv_in_filter_frequency_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_filter_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_filter_resonance_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_filter_resonance_value = (TJBox_Float32)JBox_GetNumber(cv_in_filter_resonance_value);
                    if (curData->cv_in_filter_resonance_value > 1.0) curData->cv_in_filter_resonance_value = 1.0;
                    if (curData->cv_in_filter_resonance_value < -1.0) curData->cv_in_filter_resonance_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_control");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_control_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_control_value = (TJBox_Float32)JBox_GetNumber(cv_in_amp_control_value);
                    if (curData->cv_in_amp_control_value > 1.0) curData->cv_in_amp_control_value = 1.0;
                    if (curData->cv_in_amp_control_value < -1.0) curData->cv_in_amp_control_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_pan_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_pan_value = (TJBox_Float32)JBox_GetNumber(cv_in_amp_pan_value);
                    if (curData->cv_in_amp_pan_value > 1.0) curData->cv_in_amp_pan_value = 1.0;
                    if (curData->cv_in_amp_pan_value < -1.0) curData->cv_in_amp_pan_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_signal_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_signal_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_amp_signal_1_value);
                    if (curData->cv_in_amp_signal_1_value > 1.0) curData->cv_in_amp_signal_1_value = 1.0;
                    if (curData->cv_in_amp_signal_1_value < -1.0) curData->cv_in_amp_signal_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_signal_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_signal_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_amp_signal_2_value);
                    if (curData->cv_in_amp_signal_2_value > 1.0) curData->cv_in_amp_signal_2_value = 1.0;
                    if (curData->cv_in_amp_signal_2_value < -1.0) curData->cv_in_amp_signal_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (TJBox_Float32)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (TJBox_Float32)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pw_value = (TJBox_Float32)JBox_GetNumber(cv_in_pw_value);
                    if (curData->cv_in_pw_value > 1.0) curData->cv_in_pw_value = 1.0;
                    if (curData->cv_in_pw_value < -1.0) curData->cv_in_pw_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_value = (TJBox_Float32)JBox_GetNumber(cv_in_mw_value);
                    if (curData->cv_in_mw_value > 1.0) curData->cv_in_mw_value = 1.0;
                    if (curData->cv_in_mw_value < -1.0) curData->cv_in_mw_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_at");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_at_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_at_value = (TJBox_Float32)JBox_GetNumber(cv_in_at_value);
                    if (curData->cv_in_at_value > 1.0) curData->cv_in_at_value = 1.0;
                    if (curData->cv_in_at_value < -1.0) curData->cv_in_at_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sust");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sust_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sust_value = (TJBox_Float32)JBox_GetNumber(cv_in_sust_value);
                    if (curData->cv_in_sust_value > 1.0) curData->cv_in_sust_value = 1.0;
                    if (curData->cv_in_sust_value < -1.0) curData->cv_in_sust_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_1_value);
                    if (curData->cv_in_general_1_value > 1.0) curData->cv_in_general_1_value = 1.0;
                    if (curData->cv_in_general_1_value < -1.0) curData->cv_in_general_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_2_value);
                    if (curData->cv_in_general_2_value > 1.0) curData->cv_in_general_2_value = 1.0;
                    if (curData->cv_in_general_2_value < -1.0) curData->cv_in_general_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_3_value);
                    if (curData->cv_in_general_3_value > 1.0) curData->cv_in_general_3_value = 1.0;
                    if (curData->cv_in_general_3_value < -1.0) curData->cv_in_general_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_4_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_4_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_4_value);
                    if (curData->cv_in_general_4_value > 1.0) curData->cv_in_general_4_value = 1.0;
                    if (curData->cv_in_general_4_value < -1.0) curData->cv_in_general_4_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_5_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_5_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_5_value);
                    if (curData->cv_in_general_5_value > 1.0) curData->cv_in_general_5_value = 1.0;
                    if (curData->cv_in_general_5_value < -1.0) curData->cv_in_general_5_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_6_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_6_value = (TJBox_Float32)JBox_GetNumber(cv_in_general_6_value);
                    if (curData->cv_in_general_6_value > 1.0) curData->cv_in_general_6_value = 1.0;
                    if (curData->cv_in_general_6_value < -1.0) curData->cv_in_general_6_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_frequency_connected = JBox_GetBoolean(cv_in_osc1_frequency_connected) != 0;
                    WriteDebug("CV Input OSC1 Frequency Connected: %s\n", bool_names[curData->cv_in_osc1_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_linear_fm_connected = JBox_GetBoolean(cv_in_osc1_linear_fm_connected) != 0;
                    WriteDebug("CV Input OSC1 Linear FM Connected: %s\n", bool_names[curData->cv_in_osc1_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_shape_connected = JBox_GetBoolean(cv_in_osc1_shape_connected) != 0;
                    WriteDebug("CV Input OSC1 Shape Connected: %s\n", bool_names[curData->cv_in_osc1_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_frequency_connected = JBox_GetBoolean(cv_in_osc2_frequency_connected) != 0;
                    WriteDebug("CV Input OSC2 Frequency Connected: %s\n", bool_names[curData->cv_in_osc2_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_linear_fm_connected = JBox_GetBoolean(cv_in_osc2_linear_fm_connected) != 0;
                    WriteDebug("CV Input OSC2 Linear FM Connected: %s\n", bool_names[curData->cv_in_osc2_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_shape_connected = JBox_GetBoolean(cv_in_osc2_shape_connected) != 0;
                    WriteDebug("CV Input OSC2 Shape Connected: %s\n", bool_names[curData->cv_in_osc2_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_frequency_connected = JBox_GetBoolean(cv_in_osc3_frequency_connected) != 0;
                    WriteDebug("CV Input OSC3 Frequency Connected: %s\n", bool_names[curData->cv_in_osc3_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_linear_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_linear_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_linear_fm_connected = JBox_GetBoolean(cv_in_osc3_linear_fm_connected) != 0;
                    WriteDebug("CV Input OSC3 Linear FM Connected: %s\n", bool_names[curData->cv_in_osc3_linear_fm_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_shape");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_shape_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_shape_connected = JBox_GetBoolean(cv_in_osc3_shape_connected) != 0;
                    WriteDebug("CV Input OSC3 Shape Connected: %s\n", bool_names[curData->cv_in_osc3_shape_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_filter_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_filter_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_filter_frequency_connected = JBox_GetBoolean(cv_in_filter_frequency_connected) != 0;
                    WriteDebug("CV Input Filter Frequency Connected: %s\n", bool_names[curData->cv_in_filter_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_filter_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_filter_resonance_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_filter_resonance_connected = JBox_GetBoolean(cv_in_filter_resonance_connected) != 0;
                    WriteDebug("CV Input Filter Resonance Connected: %s\n", bool_names[curData->cv_in_filter_resonance_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_control");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_control_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_control_connected = JBox_GetBoolean(cv_in_amp_control_connected) != 0;
                    WriteDebug("CV Input Amp Control Connected: %s\n", bool_names[curData->cv_in_amp_control_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_pan_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_pan_connected = JBox_GetBoolean(cv_in_amp_pan_connected) != 0;
                    WriteDebug("CV Input Amp Pan Connected: %s\n", bool_names[curData->cv_in_amp_pan_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_signal_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_signal_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_signal_1_connected = JBox_GetBoolean(cv_in_amp_signal_1_connected) != 0;
                    WriteDebug("CV Input Amp Signal 1 Connected: %s\n", bool_names[curData->cv_in_amp_signal_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp_signal_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_signal_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_signal_2_connected = JBox_GetBoolean(cv_in_amp_signal_2_connected) != 0;
                    WriteDebug("CV Input Amp Signal 2 Connected: %s\n", bool_names[curData->cv_in_amp_signal_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pw_connected = JBox_GetBoolean(cv_in_pw_connected) != 0;
                    WriteDebug("CV Input Pitch Bend Connected: %s\n", bool_names[curData->cv_in_pw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_connected = JBox_GetBoolean(cv_in_mw_connected) != 0;
                    WriteDebug("CV Input Mod Wheel Connected: %s\n", bool_names[curData->cv_in_mw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_at");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_at_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_at_connected = JBox_GetBoolean(cv_in_at_connected) != 0;
                    WriteDebug("CV Input Aftertouch Connected: %s\n", bool_names[curData->cv_in_at_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sust");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sust_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sust_connected = JBox_GetBoolean(cv_in_sust_connected) != 0;
                    WriteDebug("CV Input Sustain Pedal Connected: %s\n", bool_names[curData->cv_in_sust_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_1_connected = JBox_GetBoolean(cv_in_general_1_connected) != 0;
                    WriteDebug("CV Input General 1 Connected: %s\n", bool_names[curData->cv_in_general_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_2_connected = JBox_GetBoolean(cv_in_general_2_connected) != 0;
                    WriteDebug("CV Input General 2 Connected: %s\n", bool_names[curData->cv_in_general_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_3_connected = JBox_GetBoolean(cv_in_general_3_connected) != 0;
                    WriteDebug("CV Input General 3 Connected: %s\n", bool_names[curData->cv_in_general_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_4_connected = JBox_GetBoolean(cv_in_general_4_connected) != 0;
                    WriteDebug("CV Input General 4 Connected: %s\n", bool_names[curData->cv_in_general_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_5_connected = JBox_GetBoolean(cv_in_general_5_connected) != 0;
                    WriteDebug("CV Input General 5 Connected: %s\n", bool_names[curData->cv_in_general_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_general_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_general_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_general_6_connected = JBox_GetBoolean(cv_in_general_6_connected) != 0;
                    WriteDebug("CV Input General 6 Connected: %s\n", bool_names[curData->cv_in_general_6_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Sine Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Triangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Sawtooth Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Rectangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 VK-1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Sine Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Triangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Sawtooth Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Rectangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 VK-1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Sine Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Triangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Sawtooth Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Rectangular Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 VK-1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mixer 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mixer 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Envelope 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Envelope 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Amp 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Amp 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mod Bus 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mod Bus 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sine Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Triangle Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Ramp Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Saw Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Square Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sample and Hold 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sample and Hold 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sine Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Triangle Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Ramp Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Saw Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Square Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sample and Hold 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sample and Hold 2 Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc1_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc1_sine_connected = JBox_GetBoolean(cv_out_osc1_sine_connected) != 0;
                    WriteDebug("CV Output OSC1 Sine Connected: %s\n", bool_names[curData->cv_out_osc1_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc1_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc1_triangular_connected = JBox_GetBoolean(cv_out_osc1_triangular_connected) != 0;
                    WriteDebug("CV Output OSC1 Triangular Connected: %s\n", bool_names[curData->cv_out_osc1_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc1_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc1_sawtooth_connected = JBox_GetBoolean(cv_out_osc1_sawtooth_connected) != 0;
                    WriteDebug("CV Output OSC1 Sawtooth Connected: %s\n", bool_names[curData->cv_out_osc1_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc1_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc1_rectangular_connected = JBox_GetBoolean(cv_out_osc1_rectangular_connected) != 0;
                    WriteDebug("CV Output OSC1 Rectangular Connected: %s\n", bool_names[curData->cv_out_osc1_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc1_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc1_variable_connected = JBox_GetBoolean(cv_out_osc1_variable_connected) != 0;
                    WriteDebug("CV Output OSC1 VK-1 Connected: %s\n", bool_names[curData->cv_out_osc1_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc2_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc2_sine_connected = JBox_GetBoolean(cv_out_osc2_sine_connected) != 0;
                    WriteDebug("CV Output OSC2 Sine Connected: %s\n", bool_names[curData->cv_out_osc2_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc2_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc2_triangular_connected = JBox_GetBoolean(cv_out_osc2_triangular_connected) != 0;
                    WriteDebug("CV Output OSC2 Triangular Connected: %s\n", bool_names[curData->cv_out_osc2_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc2_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc2_sawtooth_connected = JBox_GetBoolean(cv_out_osc2_sawtooth_connected) != 0;
                    WriteDebug("CV Output OSC2 Sawtooth Connected: %s\n", bool_names[curData->cv_out_osc2_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc2_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc2_rectangular_connected = JBox_GetBoolean(cv_out_osc2_rectangular_connected) != 0;
                    WriteDebug("CV Output OSC2 Rectangular Connected: %s\n", bool_names[curData->cv_out_osc2_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc2_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc2_variable_connected = JBox_GetBoolean(cv_out_osc2_variable_connected) != 0;
                    WriteDebug("CV Output OSC2 VK-1 Connected: %s\n", bool_names[curData->cv_out_osc2_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc3_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc3_sine_connected = JBox_GetBoolean(cv_out_osc3_sine_connected) != 0;
                    WriteDebug("CV Output OSC3 Sine Connected: %s\n", bool_names[curData->cv_out_osc3_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc3_triangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc3_triangular_connected = JBox_GetBoolean(cv_out_osc3_triangular_connected) != 0;
                    WriteDebug("CV Output OSC3 Triangular Connected: %s\n", bool_names[curData->cv_out_osc3_triangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc3_sawtooth_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc3_sawtooth_connected = JBox_GetBoolean(cv_out_osc3_sawtooth_connected) != 0;
                    WriteDebug("CV Output OSC3 Sawtooth Connected: %s\n", bool_names[curData->cv_out_osc3_sawtooth_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc3_rectangular_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc3_rectangular_connected = JBox_GetBoolean(cv_out_osc3_rectangular_connected) != 0;
                    WriteDebug("CV Output OSC3 Rectangular Connected: %s\n", bool_names[curData->cv_out_osc3_rectangular_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_osc3_variable_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_osc3_variable_connected = JBox_GetBoolean(cv_out_osc3_variable_connected) != 0;
                    WriteDebug("CV Output OSC3 VK-1 Connected: %s\n", bool_names[curData->cv_out_osc3_variable_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mixer_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mixer_1_connected = JBox_GetBoolean(cv_out_mixer_1_connected) != 0;
                    WriteDebug("CV Output Mixer 1 Connected: %s\n", bool_names[curData->cv_out_mixer_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mixer_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mixer_2_connected = JBox_GetBoolean(cv_out_mixer_2_connected) != 0;
                    WriteDebug("CV Output Mixer 2 Connected: %s\n", bool_names[curData->cv_out_mixer_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_envelope_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_envelope_1_connected = JBox_GetBoolean(cv_out_envelope_1_connected) != 0;
                    WriteDebug("CV Output Envelope 1 Connected: %s\n", bool_names[curData->cv_out_envelope_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_envelope_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_envelope_2_connected = JBox_GetBoolean(cv_out_envelope_2_connected) != 0;
                    WriteDebug("CV Output Envelope 2 Connected: %s\n", bool_names[curData->cv_out_envelope_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_amp_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_amp_1_connected = JBox_GetBoolean(cv_out_amp_1_connected) != 0;
                    WriteDebug("CV Output Amp 1 Connected: %s\n", bool_names[curData->cv_out_amp_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_amp_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_amp_2_connected = JBox_GetBoolean(cv_out_amp_2_connected) != 0;
                    WriteDebug("CV Output Amp 2 Connected: %s\n", bool_names[curData->cv_out_amp_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mod_bus_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mod_bus_1_connected = JBox_GetBoolean(cv_out_mod_bus_1_connected) != 0;
                    WriteDebug("CV Output Mod Bus 1 Connected: %s\n", bool_names[curData->cv_out_mod_bus_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mod_bus_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mod_bus_2_connected = JBox_GetBoolean(cv_out_mod_bus_2_connected) != 0;
                    WriteDebug("CV Output Mod Bus 2 Connected: %s\n", bool_names[curData->cv_out_mod_bus_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_sine_connected = JBox_GetBoolean(cv_out_lfo_1_sine_connected) != 0;
                    WriteDebug("CV Output LFO 1 Sine Connected: %s\n", bool_names[curData->cv_out_lfo_1_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_tri_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_tri_connected = JBox_GetBoolean(cv_out_lfo_1_tri_connected) != 0;
                    WriteDebug("CV Output LFO 1 Triangle Connected: %s\n", bool_names[curData->cv_out_lfo_1_tri_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_ramp_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_ramp_connected = JBox_GetBoolean(cv_out_lfo_1_ramp_connected) != 0;
                    WriteDebug("CV Output LFO 1 Ramp Connected: %s\n", bool_names[curData->cv_out_lfo_1_ramp_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_saw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_saw_connected = JBox_GetBoolean(cv_out_lfo_1_saw_connected) != 0;
                    WriteDebug("CV Output LFO 1 Saw Connected: %s\n", bool_names[curData->cv_out_lfo_1_saw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_sqr_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_sqr_connected = JBox_GetBoolean(cv_out_lfo_1_sqr_connected) != 0;
                    WriteDebug("CV Output LFO 1 Square Connected: %s\n", bool_names[curData->cv_out_lfo_1_sqr_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_sh_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_sh_1_connected = JBox_GetBoolean(cv_out_lfo_1_sh_1_connected) != 0;
                    WriteDebug("CV Output LFO 1 Sample and Hold 1 Connected: %s\n", bool_names[curData->cv_out_lfo_1_sh_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_sh_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_sh_2_connected = JBox_GetBoolean(cv_out_lfo_1_sh_2_connected) != 0;
                    WriteDebug("CV Output LFO 1 Sample and Hold 2 Connected: %s\n", bool_names[curData->cv_out_lfo_1_sh_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_sine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_sine_connected = JBox_GetBoolean(cv_out_lfo_2_sine_connected) != 0;
                    WriteDebug("CV Output LFO 2 Sine Connected: %s\n", bool_names[curData->cv_out_lfo_2_sine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_tri_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_tri_connected = JBox_GetBoolean(cv_out_lfo_2_tri_connected) != 0;
                    WriteDebug("CV Output LFO 2 Triangle Connected: %s\n", bool_names[curData->cv_out_lfo_2_tri_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_ramp_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_ramp_connected = JBox_GetBoolean(cv_out_lfo_2_ramp_connected) != 0;
                    WriteDebug("CV Output LFO 2 Ramp Connected: %s\n", bool_names[curData->cv_out_lfo_2_ramp_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_saw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_saw_connected = JBox_GetBoolean(cv_out_lfo_2_saw_connected) != 0;
                    WriteDebug("CV Output LFO 2 Saw Connected: %s\n", bool_names[curData->cv_out_lfo_2_saw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_sqr_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_sqr_connected = JBox_GetBoolean(cv_out_lfo_2_sqr_connected) != 0;
                    WriteDebug("CV Output LFO 2 Square Connected: %s\n", bool_names[curData->cv_out_lfo_2_sqr_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_sh_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_sh_1_connected = JBox_GetBoolean(cv_out_lfo_2_sh_1_connected) != 0;
                    WriteDebug("CV Output LFO 2 Sample and Hold 1 Connected: %s\n", bool_names[curData->cv_out_lfo_2_sh_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_sh_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_sh_2_connected = JBox_GetBoolean(cv_out_lfo_2_sh_2_connected) != 0;
                    WriteDebug("CV Output LFO 2 Sample and Hold 2 Connected: %s\n", bool_names[curData->cv_out_lfo_2_sh_2_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC1 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC2 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_triangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Triangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sawtooth");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Sawtooth DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_rectangular");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 Rectangular DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_variable");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output OSC3 VK-1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mixer 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mixer 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Envelope 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Envelope 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Amp 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Amp 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mod Bus 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mod Bus 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Triangle DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Ramp DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Saw DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Square DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sample and Hold 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 1 Sample and Hold 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sine");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sine DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_tri");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Triangle DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_ramp");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Ramp DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_saw");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Saw DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sqr");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Square DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sample and Hold 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output LFO 2 Sample and Hold 2 DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (strcmp(iPropertyDiffs[i].fPropertyRef.fKey, "devicevisible") == 0) { continue; }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
        curData->pitch_bend_with_cv = curData->pitch_bend;
        curData->mod_wheel_with_cv = curData->mod_wheel;
        curData->aftertouch_with_cv = curData->aftertouch;
        curData->sustain_pedal_with_cv = curData->sustain_pedal;
        // Apply CV In
        if (curData->cv_in_pw_connected) {
            curData->pitch_bend_with_cv = clip(curData->pitch_bend_with_cv + curData->cv_in_pw_value);
        }
        if (curData->cv_in_mw_connected) {
            curData->mod_wheel_with_cv = clip(curData->mod_wheel_with_cv + curData->cv_in_mw_value);
        }
        if (curData->cv_in_at_connected) {
            curData->aftertouch_with_cv = clip(curData->aftertouch_with_cv + curData->cv_in_at_value);
        }
        if (curData->cv_in_sust_connected) {
            curData->sustain_pedal_with_cv = clip(curData->sustain_pedal_with_cv + curData->cv_in_sust_value);
        }
        // Unfiltered Values
        curData->osc1_low_octave_value = curData->osc1_low_octave + -3;
        curData->osc1_semi_value = curData->osc1_semi + -7;
        curData->osc2_low_octave_value = curData->osc2_low_octave + -3;
        curData->osc2_semi_value = curData->osc2_semi + -7;
        curData->osc3_low_octave_value = curData->osc3_low_octave + -3;
        curData->osc3_semi_value = curData->osc3_semi + -7;
        curData->unison_density_value = curData->unison_density + 1;
        if (curData->fx_phaser_width != curData->fx_phaser_width_prev) {
            curData->fx_phaser_width_value = 8*powf(10, 1 + 2*curData->fx_phaser_width);
            curData->fx_phaser_width_prev = curData->fx_phaser_width;
        }
        curData->fx_phaser_mod_amount_value = 0 + 100*curData->fx_phaser_mod_amount;
        curData->fx_phaser_offset_value = 0 + 360*curData->fx_phaser_offset;
        curData->fx_reverb_delay_value = 0 + 250*curData->fx_reverb_delay;
        curData->fx_chorus_slot_value = curData->fx_chorus_slot + 0;
        curData->fx_phaser_slot_value = curData->fx_phaser_slot + 0;
        curData->fx_distortion_slot_value = curData->fx_distortion_slot + 0;
        curData->fx_delay_slot_value = curData->fx_delay_slot + 0;
        curData->fx_reverb_slot_value = curData->fx_reverb_slot + 0;
        curData->audio_in_osc1_frequency_trim_value = 0 + 127*curData->audio_in_osc1_frequency_trim;
        curData->audio_in_osc1_linear_fm_trim_value = 0 + 127*curData->audio_in_osc1_linear_fm_trim;
        curData->audio_in_osc1_shape_trim_value = 0 + 127*curData->audio_in_osc1_shape_trim;
        curData->audio_in_osc2_frequency_trim_value = 0 + 127*curData->audio_in_osc2_frequency_trim;
        curData->audio_in_osc2_linear_fm_trim_value = 0 + 127*curData->audio_in_osc2_linear_fm_trim;
        curData->audio_in_osc2_shape_trim_value = 0 + 127*curData->audio_in_osc2_shape_trim;
        curData->audio_in_osc3_frequency_trim_value = 0 + 127*curData->audio_in_osc3_frequency_trim;
        curData->audio_in_osc3_linear_fm_trim_value = 0 + 127*curData->audio_in_osc3_linear_fm_trim;
        curData->audio_in_osc3_shape_trim_value = 0 + 127*curData->audio_in_osc3_shape_trim;
        curData->audio_in_filter_frequency_trim_value = 0 + 127*curData->audio_in_filter_frequency_trim;
        curData->audio_in_filter_resonance_trim_value = 0 + 127*curData->audio_in_filter_resonance_trim;
        curData->cv_in_amp_control_trim_value = 0 + 127*curData->cv_in_amp_control_trim;
        curData->audio_in_amp_control_trim_value = 0 + 127*curData->audio_in_amp_control_trim;
        curData->audio_in_amp_pan_trim_value = 0 + 127*curData->audio_in_amp_pan_trim;
        curData->osc1_tracking_value = 0.99f + 0.02f*curData->osc1_tracking;
        curData->osc2_tracking_value = 0.99f + 0.02f*curData->osc2_tracking;
        curData->osc3_tracking_value = 0.99f + 0.02f*curData->osc3_tracking;
        curData->osc_jitter_value = 0 + 100*curData->osc_jitter;
        curData->osc_drift_value = 0 + 100*curData->osc_drift;
        if (curData->changes[sine_native_object_index]) {
            curDSP->sine_native_object_change();
            curData->changes[sine_native_object_index] = false;
        }
        if (curData->changes[tri_native_object_index]) {
            curDSP->tri_native_object_change();
            curData->changes[tri_native_object_index] = false;
        }
        if (curData->changes[saw_native_object_index]) {
            curDSP->saw_native_object_change();
            curData->changes[saw_native_object_index] = false;
        }
        if (curData->changes[rect_native_object_index]) {
            curDSP->rect_native_object_change();
            curData->changes[rect_native_object_index] = false;
        }
        if (curData->changes[var_native_object_index]) {
            curDSP->var_native_object_change();
            curData->changes[var_native_object_index] = false;
        }
    }
    // end if (iDiffCount > 0)
    // Apply Modulation
    // Unfiltered Values
    // Play Position
    if (!play_pos_updated) {
        TJBox_Float32 beat = curData->play_pos/4/240/16;
        if (beat > 128) {
            beat -= 128;
            curData->play_pos = beat*16*240*4;
        }
        curData->play_pos += 0.375f*curData->tempo*44100/curData->system_sample_rate;
        curDSP->transport(curData->play_pos);
    }
    // Get Buffer Data
    if (curData->audio_in_osc1_frequency_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc1_frequency_buffer, 0, myBuffers->audio_in_osc1_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_frequency_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc1_frequency_buffer, 0, myBuffers->audio_in_osc1_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_frequency_samples_prev);
        }
    }
    if (curData->audio_in_osc1_linear_fm_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc1_linear_fm_buffer, 0, myBuffers->audio_in_osc1_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_linear_fm_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc1_linear_fm_buffer, 0, myBuffers->audio_in_osc1_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_linear_fm_samples_prev);
        }
    }
    if (curData->audio_in_osc1_shape_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc1_shape_buffer, 0, myBuffers->audio_in_osc1_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_shape_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc1_shape_buffer, 0, myBuffers->audio_in_osc1_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc1_shape_samples_prev);
        }
    }
    if (curData->audio_in_osc2_frequency_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc2_frequency_buffer, 0, myBuffers->audio_in_osc2_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_frequency_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc2_frequency_buffer, 0, myBuffers->audio_in_osc2_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_frequency_samples_prev);
        }
    }
    if (curData->audio_in_osc2_linear_fm_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc2_linear_fm_buffer, 0, myBuffers->audio_in_osc2_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_linear_fm_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc2_linear_fm_buffer, 0, myBuffers->audio_in_osc2_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_linear_fm_samples_prev);
        }
    }
    if (curData->audio_in_osc2_shape_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc2_shape_buffer, 0, myBuffers->audio_in_osc2_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_shape_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc2_shape_buffer, 0, myBuffers->audio_in_osc2_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc2_shape_samples_prev);
        }
    }
    if (curData->audio_in_osc3_frequency_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc3_frequency_buffer, 0, myBuffers->audio_in_osc3_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_frequency_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc3_frequency_buffer, 0, myBuffers->audio_in_osc3_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_frequency_samples_prev);
        }
    }
    if (curData->audio_in_osc3_linear_fm_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc3_linear_fm_buffer, 0, myBuffers->audio_in_osc3_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_linear_fm_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc3_linear_fm_buffer, 0, myBuffers->audio_in_osc3_linear_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_linear_fm_samples_prev);
        }
    }
    if (curData->audio_in_osc3_shape_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_osc3_shape_buffer, 0, myBuffers->audio_in_osc3_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_shape_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_osc3_shape_buffer, 0, myBuffers->audio_in_osc3_shape_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_osc3_shape_samples_prev);
        }
    }
    if (curData->audio_in_filter_frequency_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_filter_frequency_buffer, 0, myBuffers->audio_in_filter_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_frequency_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_filter_frequency_buffer, 0, myBuffers->audio_in_filter_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_frequency_samples_prev);
        }
    }
    if (curData->audio_in_filter_resonance_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_filter_resonance_buffer, 0, myBuffers->audio_in_filter_resonance_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_resonance_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_filter_resonance_buffer, 0, myBuffers->audio_in_filter_resonance_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_resonance_samples_prev);
        }
    }
    if (curData->audio_in_filter_signal_1_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_filter_signal_1_buffer, 0, myBuffers->audio_in_filter_signal_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_signal_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_filter_signal_1_buffer, 0, myBuffers->audio_in_filter_signal_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_signal_1_samples_prev);
        }
    }
    if (curData->audio_in_filter_signal_2_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_filter_signal_2_buffer, 0, myBuffers->audio_in_filter_signal_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_signal_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_filter_signal_2_buffer, 0, myBuffers->audio_in_filter_signal_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_filter_signal_2_samples_prev);
        }
    }
    if (curData->audio_in_amp_control_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_amp_control_buffer, 0, myBuffers->audio_in_amp_control_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_control_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_amp_control_buffer, 0, myBuffers->audio_in_amp_control_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_control_samples_prev);
        }
    }
    if (curData->audio_in_amp_pan_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_amp_pan_buffer, 0, myBuffers->audio_in_amp_pan_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_pan_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_amp_pan_buffer, 0, myBuffers->audio_in_amp_pan_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_pan_samples_prev);
        }
    }
    if (curData->audio_in_amp_signal_1_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_amp_signal_1_buffer, 0, myBuffers->audio_in_amp_signal_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_signal_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_amp_signal_1_buffer, 0, myBuffers->audio_in_amp_signal_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_signal_1_samples_prev);
        }
    }
    if (curData->audio_in_amp_signal_2_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_amp_signal_2_buffer, 0, myBuffers->audio_in_amp_signal_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_signal_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_amp_signal_2_buffer, 0, myBuffers->audio_in_amp_signal_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_amp_signal_2_samples_prev);
        }
    }
    if (curData->audio_in_general_1_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_1_buffer, 0, myBuffers->audio_in_general_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_1_buffer, 0, myBuffers->audio_in_general_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_1_samples_prev);
        }
    }
    if (curData->audio_in_general_2_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_2_buffer, 0, myBuffers->audio_in_general_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_2_buffer, 0, myBuffers->audio_in_general_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_2_samples_prev);
        }
    }
    if (curData->audio_in_general_3_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_3_buffer, 0, myBuffers->audio_in_general_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_3_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_3_buffer, 0, myBuffers->audio_in_general_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_3_samples_prev);
        }
    }
    if (curData->audio_in_general_4_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_4_buffer, 0, myBuffers->audio_in_general_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_4_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_4_buffer, 0, myBuffers->audio_in_general_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_4_samples_prev);
        }
    }
    if (curData->audio_in_general_5_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_5_buffer, 0, myBuffers->audio_in_general_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_5_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_5_buffer, 0, myBuffers->audio_in_general_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_5_samples_prev);
        }
    }
    if (curData->audio_in_general_6_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_general_6_buffer, 0, myBuffers->audio_in_general_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_6_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_general_6_buffer, 0, myBuffers->audio_in_general_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_general_6_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_osc1_frequency_samples,
        myBuffers->audio_in_osc1_linear_fm_samples,
        myBuffers->audio_in_osc1_shape_samples,
        myBuffers->audio_in_osc2_frequency_samples,
        myBuffers->audio_in_osc2_linear_fm_samples,
        myBuffers->audio_in_osc2_shape_samples,
        myBuffers->audio_in_osc3_frequency_samples,
        myBuffers->audio_in_osc3_linear_fm_samples,
        myBuffers->audio_in_osc3_shape_samples,
        myBuffers->audio_in_filter_frequency_samples,
        myBuffers->audio_in_filter_resonance_samples,
        myBuffers->audio_in_filter_signal_1_samples,
        myBuffers->audio_in_filter_signal_2_samples,
        myBuffers->audio_in_amp_control_samples,
        myBuffers->audio_in_amp_pan_samples,
        myBuffers->audio_in_amp_signal_1_samples,
        myBuffers->audio_in_amp_signal_2_samples,
        myBuffers->audio_in_general_1_samples,
        myBuffers->audio_in_general_2_samples,
        myBuffers->audio_in_general_3_samples,
        myBuffers->audio_in_general_4_samples,
        myBuffers->audio_in_general_5_samples,
        myBuffers->audio_in_general_6_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_osc1_sine_samples,
        myBuffers->audio_out_osc1_triangular_samples,
        myBuffers->audio_out_osc1_sawtooth_samples,
        myBuffers->audio_out_osc1_rectangular_samples,
        myBuffers->audio_out_osc1_variable_samples,
        myBuffers->audio_out_osc2_sine_samples,
        myBuffers->audio_out_osc2_triangular_samples,
        myBuffers->audio_out_osc2_sawtooth_samples,
        myBuffers->audio_out_osc2_rectangular_samples,
        myBuffers->audio_out_osc2_variable_samples,
        myBuffers->audio_out_osc3_sine_samples,
        myBuffers->audio_out_osc3_triangular_samples,
        myBuffers->audio_out_osc3_sawtooth_samples,
        myBuffers->audio_out_osc3_rectangular_samples,
        myBuffers->audio_out_osc3_variable_samples,
        myBuffers->audio_out_mixer_1_samples,
        myBuffers->audio_out_mixer_2_samples,
        myBuffers->audio_out_pink_noise_samples,
        myBuffers->audio_out_white_noise_samples,
        myBuffers->audio_out_filter_1_samples,
        myBuffers->audio_out_filter_2_samples,
        myBuffers->audio_out_amp_1_samples,
        myBuffers->audio_out_amp_2_samples,
        myBuffers->audio_out_mod_bus_1_samples,
        myBuffers->audio_out_mod_bus_2_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    // Silence Detection
    bool audio_out_osc1_sine_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc1_sine_sample_count; i++) {
        if (myBuffers->audio_out_osc1_sine_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc1_sine_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc1_sine_silent = false;
            break;
        }
    }
    if (!audio_out_osc1_sine_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc1_sine_buffer, 0, myBuffers->audio_out_osc1_sine_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc1_sine_samples);
    }
    bool audio_out_osc1_triangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc1_triangular_sample_count; i++) {
        if (myBuffers->audio_out_osc1_triangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc1_triangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc1_triangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc1_triangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc1_triangular_buffer, 0, myBuffers->audio_out_osc1_triangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc1_triangular_samples);
    }
    bool audio_out_osc1_sawtooth_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc1_sawtooth_sample_count; i++) {
        if (myBuffers->audio_out_osc1_sawtooth_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc1_sawtooth_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc1_sawtooth_silent = false;
            break;
        }
    }
    if (!audio_out_osc1_sawtooth_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc1_sawtooth_buffer, 0, myBuffers->audio_out_osc1_sawtooth_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc1_sawtooth_samples);
    }
    bool audio_out_osc1_rectangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc1_rectangular_sample_count; i++) {
        if (myBuffers->audio_out_osc1_rectangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc1_rectangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc1_rectangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc1_rectangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc1_rectangular_buffer, 0, myBuffers->audio_out_osc1_rectangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc1_rectangular_samples);
    }
    bool audio_out_osc1_variable_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc1_variable_sample_count; i++) {
        if (myBuffers->audio_out_osc1_variable_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc1_variable_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc1_variable_silent = false;
            break;
        }
    }
    if (!audio_out_osc1_variable_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc1_variable_buffer, 0, myBuffers->audio_out_osc1_variable_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc1_variable_samples);
    }
    bool audio_out_osc2_sine_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc2_sine_sample_count; i++) {
        if (myBuffers->audio_out_osc2_sine_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc2_sine_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc2_sine_silent = false;
            break;
        }
    }
    if (!audio_out_osc2_sine_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc2_sine_buffer, 0, myBuffers->audio_out_osc2_sine_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc2_sine_samples);
    }
    bool audio_out_osc2_triangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc2_triangular_sample_count; i++) {
        if (myBuffers->audio_out_osc2_triangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc2_triangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc2_triangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc2_triangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc2_triangular_buffer, 0, myBuffers->audio_out_osc2_triangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc2_triangular_samples);
    }
    bool audio_out_osc2_sawtooth_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc2_sawtooth_sample_count; i++) {
        if (myBuffers->audio_out_osc2_sawtooth_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc2_sawtooth_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc2_sawtooth_silent = false;
            break;
        }
    }
    if (!audio_out_osc2_sawtooth_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc2_sawtooth_buffer, 0, myBuffers->audio_out_osc2_sawtooth_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc2_sawtooth_samples);
    }
    bool audio_out_osc2_rectangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc2_rectangular_sample_count; i++) {
        if (myBuffers->audio_out_osc2_rectangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc2_rectangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc2_rectangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc2_rectangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc2_rectangular_buffer, 0, myBuffers->audio_out_osc2_rectangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc2_rectangular_samples);
    }
    bool audio_out_osc2_variable_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc2_variable_sample_count; i++) {
        if (myBuffers->audio_out_osc2_variable_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc2_variable_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc2_variable_silent = false;
            break;
        }
    }
    if (!audio_out_osc2_variable_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc2_variable_buffer, 0, myBuffers->audio_out_osc2_variable_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc2_variable_samples);
    }
    bool audio_out_osc3_sine_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc3_sine_sample_count; i++) {
        if (myBuffers->audio_out_osc3_sine_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc3_sine_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc3_sine_silent = false;
            break;
        }
    }
    if (!audio_out_osc3_sine_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc3_sine_buffer, 0, myBuffers->audio_out_osc3_sine_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc3_sine_samples);
    }
    bool audio_out_osc3_triangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc3_triangular_sample_count; i++) {
        if (myBuffers->audio_out_osc3_triangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc3_triangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc3_triangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc3_triangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc3_triangular_buffer, 0, myBuffers->audio_out_osc3_triangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc3_triangular_samples);
    }
    bool audio_out_osc3_sawtooth_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc3_sawtooth_sample_count; i++) {
        if (myBuffers->audio_out_osc3_sawtooth_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc3_sawtooth_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc3_sawtooth_silent = false;
            break;
        }
    }
    if (!audio_out_osc3_sawtooth_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc3_sawtooth_buffer, 0, myBuffers->audio_out_osc3_sawtooth_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc3_sawtooth_samples);
    }
    bool audio_out_osc3_rectangular_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc3_rectangular_sample_count; i++) {
        if (myBuffers->audio_out_osc3_rectangular_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc3_rectangular_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc3_rectangular_silent = false;
            break;
        }
    }
    if (!audio_out_osc3_rectangular_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc3_rectangular_buffer, 0, myBuffers->audio_out_osc3_rectangular_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc3_rectangular_samples);
    }
    bool audio_out_osc3_variable_silent = true;
    for (int i = 0; i < myBuffers->audio_out_osc3_variable_sample_count; i++) {
        if (myBuffers->audio_out_osc3_variable_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_osc3_variable_samples[i] > kJBox_SilentThreshold) {
            audio_out_osc3_variable_silent = false;
            break;
        }
    }
    if (!audio_out_osc3_variable_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_osc3_variable_buffer, 0, myBuffers->audio_out_osc3_variable_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_osc3_variable_samples);
    }
    bool audio_out_mixer_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mixer_1_sample_count; i++) {
        if (myBuffers->audio_out_mixer_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mixer_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_mixer_1_silent = false;
            break;
        }
    }
    if (!audio_out_mixer_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mixer_1_buffer, 0, myBuffers->audio_out_mixer_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mixer_1_samples);
    }
    bool audio_out_mixer_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mixer_2_sample_count; i++) {
        if (myBuffers->audio_out_mixer_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mixer_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_mixer_2_silent = false;
            break;
        }
    }
    if (!audio_out_mixer_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mixer_2_buffer, 0, myBuffers->audio_out_mixer_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mixer_2_samples);
    }
    bool audio_out_pink_noise_silent = true;
    for (int i = 0; i < myBuffers->audio_out_pink_noise_sample_count; i++) {
        if (myBuffers->audio_out_pink_noise_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_pink_noise_samples[i] > kJBox_SilentThreshold) {
            audio_out_pink_noise_silent = false;
            break;
        }
    }
    if (!audio_out_pink_noise_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_pink_noise_buffer, 0, myBuffers->audio_out_pink_noise_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_pink_noise_samples);
    }
    bool audio_out_white_noise_silent = true;
    for (int i = 0; i < myBuffers->audio_out_white_noise_sample_count; i++) {
        if (myBuffers->audio_out_white_noise_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_white_noise_samples[i] > kJBox_SilentThreshold) {
            audio_out_white_noise_silent = false;
            break;
        }
    }
    if (!audio_out_white_noise_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_white_noise_buffer, 0, myBuffers->audio_out_white_noise_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_white_noise_samples);
    }
    bool audio_out_filter_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_filter_1_sample_count; i++) {
        if (myBuffers->audio_out_filter_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_filter_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_filter_1_silent = false;
            break;
        }
    }
    if (!audio_out_filter_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_filter_1_buffer, 0, myBuffers->audio_out_filter_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_filter_1_samples);
    }
    bool audio_out_filter_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_filter_2_sample_count; i++) {
        if (myBuffers->audio_out_filter_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_filter_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_filter_2_silent = false;
            break;
        }
    }
    if (!audio_out_filter_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_filter_2_buffer, 0, myBuffers->audio_out_filter_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_filter_2_samples);
    }
    bool audio_out_amp_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_amp_1_sample_count; i++) {
        if (myBuffers->audio_out_amp_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_amp_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_amp_1_silent = false;
            break;
        }
    }
    if (!audio_out_amp_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_amp_1_buffer, 0, myBuffers->audio_out_amp_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_amp_1_samples);
    }
    bool audio_out_amp_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_amp_2_sample_count; i++) {
        if (myBuffers->audio_out_amp_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_amp_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_amp_2_silent = false;
            break;
        }
    }
    if (!audio_out_amp_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_amp_2_buffer, 0, myBuffers->audio_out_amp_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_amp_2_samples);
    }
    bool audio_out_mod_bus_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mod_bus_1_sample_count; i++) {
        if (myBuffers->audio_out_mod_bus_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mod_bus_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_mod_bus_1_silent = false;
            break;
        }
    }
    if (!audio_out_mod_bus_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mod_bus_1_buffer, 0, myBuffers->audio_out_mod_bus_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mod_bus_1_samples);
    }
    bool audio_out_mod_bus_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mod_bus_2_sample_count; i++) {
        if (myBuffers->audio_out_mod_bus_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mod_bus_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_mod_bus_2_silent = false;
            break;
        }
    }
    if (!audio_out_mod_bus_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mod_bus_2_buffer, 0, myBuffers->audio_out_mod_bus_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mod_bus_2_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->note_on != prevOutputs->note_on) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[note_on_index], curOutputs->note_on);
        outDiff = true;
    }
    if (curOutputs->lfo1_lamp != prevOutputs->lfo1_lamp) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo1_lamp_index], curOutputs->lfo1_lamp);
        outDiff = true;
    }
    if (curOutputs->lfo2_lamp != prevOutputs->lfo2_lamp) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo2_lamp_index], curOutputs->lfo2_lamp);
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_osc1_sine_connected && (curOutputs->cv_out_osc1_sine != prevOutputs->cv_out_osc1_sine)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sine");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc1_sine);
        outDiff = true;
    }
    if (curData->cv_out_osc1_triangular_connected && (curOutputs->cv_out_osc1_triangular != prevOutputs->cv_out_osc1_triangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_triangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc1_triangular);
        outDiff = true;
    }
    if (curData->cv_out_osc1_sawtooth_connected && (curOutputs->cv_out_osc1_sawtooth != prevOutputs->cv_out_osc1_sawtooth)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_sawtooth");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc1_sawtooth);
        outDiff = true;
    }
    if (curData->cv_out_osc1_rectangular_connected && (curOutputs->cv_out_osc1_rectangular != prevOutputs->cv_out_osc1_rectangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_rectangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc1_rectangular);
        outDiff = true;
    }
    if (curData->cv_out_osc1_variable_connected && (curOutputs->cv_out_osc1_variable != prevOutputs->cv_out_osc1_variable)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc1_variable");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc1_variable);
        outDiff = true;
    }
    if (curData->cv_out_osc2_sine_connected && (curOutputs->cv_out_osc2_sine != prevOutputs->cv_out_osc2_sine)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sine");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc2_sine);
        outDiff = true;
    }
    if (curData->cv_out_osc2_triangular_connected && (curOutputs->cv_out_osc2_triangular != prevOutputs->cv_out_osc2_triangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_triangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc2_triangular);
        outDiff = true;
    }
    if (curData->cv_out_osc2_sawtooth_connected && (curOutputs->cv_out_osc2_sawtooth != prevOutputs->cv_out_osc2_sawtooth)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_sawtooth");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc2_sawtooth);
        outDiff = true;
    }
    if (curData->cv_out_osc2_rectangular_connected && (curOutputs->cv_out_osc2_rectangular != prevOutputs->cv_out_osc2_rectangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_rectangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc2_rectangular);
        outDiff = true;
    }
    if (curData->cv_out_osc2_variable_connected && (curOutputs->cv_out_osc2_variable != prevOutputs->cv_out_osc2_variable)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc2_variable");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc2_variable);
        outDiff = true;
    }
    if (curData->cv_out_osc3_sine_connected && (curOutputs->cv_out_osc3_sine != prevOutputs->cv_out_osc3_sine)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sine");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc3_sine);
        outDiff = true;
    }
    if (curData->cv_out_osc3_triangular_connected && (curOutputs->cv_out_osc3_triangular != prevOutputs->cv_out_osc3_triangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_triangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc3_triangular);
        outDiff = true;
    }
    if (curData->cv_out_osc3_sawtooth_connected && (curOutputs->cv_out_osc3_sawtooth != prevOutputs->cv_out_osc3_sawtooth)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_sawtooth");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc3_sawtooth);
        outDiff = true;
    }
    if (curData->cv_out_osc3_rectangular_connected && (curOutputs->cv_out_osc3_rectangular != prevOutputs->cv_out_osc3_rectangular)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_rectangular");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc3_rectangular);
        outDiff = true;
    }
    if (curData->cv_out_osc3_variable_connected && (curOutputs->cv_out_osc3_variable != prevOutputs->cv_out_osc3_variable)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_osc3_variable");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_osc3_variable);
        outDiff = true;
    }
    if (curData->cv_out_mixer_1_connected && (curOutputs->cv_out_mixer_1 != prevOutputs->cv_out_mixer_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mixer_1);
        outDiff = true;
    }
    if (curData->cv_out_mixer_2_connected && (curOutputs->cv_out_mixer_2 != prevOutputs->cv_out_mixer_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mixer_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mixer_2);
        outDiff = true;
    }
    if (curData->cv_out_envelope_1_connected && (curOutputs->cv_out_envelope_1 != prevOutputs->cv_out_envelope_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_envelope_1);
        outDiff = true;
    }
    if (curData->cv_out_envelope_2_connected && (curOutputs->cv_out_envelope_2 != prevOutputs->cv_out_envelope_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_envelope_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_envelope_2);
        outDiff = true;
    }
    if (curData->cv_out_amp_1_connected && (curOutputs->cv_out_amp_1 != prevOutputs->cv_out_amp_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_amp_1);
        outDiff = true;
    }
    if (curData->cv_out_amp_2_connected && (curOutputs->cv_out_amp_2 != prevOutputs->cv_out_amp_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_amp_2);
        outDiff = true;
    }
    if (curData->cv_out_mod_bus_1_connected && (curOutputs->cv_out_mod_bus_1 != prevOutputs->cv_out_mod_bus_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mod_bus_1);
        outDiff = true;
    }
    if (curData->cv_out_mod_bus_2_connected && (curOutputs->cv_out_mod_bus_2 != prevOutputs->cv_out_mod_bus_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_bus_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mod_bus_2);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_sine_connected && (curOutputs->cv_out_lfo_1_sine != prevOutputs->cv_out_lfo_1_sine)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sine");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_sine);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_tri_connected && (curOutputs->cv_out_lfo_1_tri != prevOutputs->cv_out_lfo_1_tri)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_tri");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_tri);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_ramp_connected && (curOutputs->cv_out_lfo_1_ramp != prevOutputs->cv_out_lfo_1_ramp)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_ramp");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_ramp);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_saw_connected && (curOutputs->cv_out_lfo_1_saw != prevOutputs->cv_out_lfo_1_saw)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_saw");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_saw);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_sqr_connected && (curOutputs->cv_out_lfo_1_sqr != prevOutputs->cv_out_lfo_1_sqr)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sqr");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_sqr);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_sh_1_connected && (curOutputs->cv_out_lfo_1_sh_1 != prevOutputs->cv_out_lfo_1_sh_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_sh_1);
        outDiff = true;
    }
    if (curData->cv_out_lfo_1_sh_2_connected && (curOutputs->cv_out_lfo_1_sh_2 != prevOutputs->cv_out_lfo_1_sh_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1_sh_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1_sh_2);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_sine_connected && (curOutputs->cv_out_lfo_2_sine != prevOutputs->cv_out_lfo_2_sine)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sine");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_sine);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_tri_connected && (curOutputs->cv_out_lfo_2_tri != prevOutputs->cv_out_lfo_2_tri)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_tri");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_tri);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_ramp_connected && (curOutputs->cv_out_lfo_2_ramp != prevOutputs->cv_out_lfo_2_ramp)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_ramp");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_ramp);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_saw_connected && (curOutputs->cv_out_lfo_2_saw != prevOutputs->cv_out_lfo_2_saw)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_saw");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_saw);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_sqr_connected && (curOutputs->cv_out_lfo_2_sqr != prevOutputs->cv_out_lfo_2_sqr)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sqr");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_sqr);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_sh_1_connected && (curOutputs->cv_out_lfo_2_sh_1 != prevOutputs->cv_out_lfo_2_sh_1)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_sh_1);
        outDiff = true;
    }
    if (curData->cv_out_lfo_2_sh_2_connected && (curOutputs->cv_out_lfo_2_sh_2 != prevOutputs->cv_out_lfo_2_sh_2)) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2_sh_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2_sh_2);
        outDiff = true;
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Release Native Objects
    curData->sine_native_object = NULL;
    curData->tri_native_object = NULL;
    curData->saw_native_object = NULL;
    curData->rect_native_object = NULL;
    curData->var_native_object = NULL;
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
}


