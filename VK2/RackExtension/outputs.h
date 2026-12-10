// VK-2 Viking Synthesizer Outputs
// Copyright 2015 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    int note_on;
    int lfo1_lamp;
    int lfo2_lamp;
    // cv out values
    TJBox_Float32 cv_out_osc1_sine;
    TJBox_Float32 cv_out_osc1_triangular;
    TJBox_Float32 cv_out_osc1_sawtooth;
    TJBox_Float32 cv_out_osc1_rectangular;
    TJBox_Float32 cv_out_osc1_variable;
    TJBox_Float32 cv_out_osc2_sine;
    TJBox_Float32 cv_out_osc2_triangular;
    TJBox_Float32 cv_out_osc2_sawtooth;
    TJBox_Float32 cv_out_osc2_rectangular;
    TJBox_Float32 cv_out_osc2_variable;
    TJBox_Float32 cv_out_osc3_sine;
    TJBox_Float32 cv_out_osc3_triangular;
    TJBox_Float32 cv_out_osc3_sawtooth;
    TJBox_Float32 cv_out_osc3_rectangular;
    TJBox_Float32 cv_out_osc3_variable;
    TJBox_Float32 cv_out_mixer_1;
    TJBox_Float32 cv_out_mixer_2;
    TJBox_Float32 cv_out_envelope_1;
    TJBox_Float32 cv_out_envelope_2;
    TJBox_Float32 cv_out_amp_1;
    TJBox_Float32 cv_out_amp_2;
    TJBox_Float32 cv_out_mod_bus_1;
    TJBox_Float32 cv_out_mod_bus_2;
    TJBox_Float32 cv_out_lfo_1_sine;
    TJBox_Float32 cv_out_lfo_1_tri;
    TJBox_Float32 cv_out_lfo_1_ramp;
    TJBox_Float32 cv_out_lfo_1_saw;
    TJBox_Float32 cv_out_lfo_1_sqr;
    TJBox_Float32 cv_out_lfo_1_sh_1;
    TJBox_Float32 cv_out_lfo_1_sh_2;
    TJBox_Float32 cv_out_lfo_2_sine;
    TJBox_Float32 cv_out_lfo_2_tri;
    TJBox_Float32 cv_out_lfo_2_ramp;
    TJBox_Float32 cv_out_lfo_2_saw;
    TJBox_Float32 cv_out_lfo_2_sqr;
    TJBox_Float32 cv_out_lfo_2_sh_1;
    TJBox_Float32 cv_out_lfo_2_sh_2;
    // constructor
    outputs_t(void) :
        note_on(0),
        lfo1_lamp(0),
        lfo2_lamp(0),
        cv_out_osc1_sine(0.0),
        cv_out_osc1_triangular(0.0),
        cv_out_osc1_sawtooth(0.0),
        cv_out_osc1_rectangular(0.0),
        cv_out_osc1_variable(0.0),
        cv_out_osc2_sine(0.0),
        cv_out_osc2_triangular(0.0),
        cv_out_osc2_sawtooth(0.0),
        cv_out_osc2_rectangular(0.0),
        cv_out_osc2_variable(0.0),
        cv_out_osc3_sine(0.0),
        cv_out_osc3_triangular(0.0),
        cv_out_osc3_sawtooth(0.0),
        cv_out_osc3_rectangular(0.0),
        cv_out_osc3_variable(0.0),
        cv_out_mixer_1(0.0),
        cv_out_mixer_2(0.0),
        cv_out_envelope_1(0.0),
        cv_out_envelope_2(0.0),
        cv_out_amp_1(0.0),
        cv_out_amp_2(0.0),
        cv_out_mod_bus_1(0.0),
        cv_out_mod_bus_2(0.0),
        cv_out_lfo_1_sine(0.0),
        cv_out_lfo_1_tri(0.0),
        cv_out_lfo_1_ramp(0.0),
        cv_out_lfo_1_saw(0.0),
        cv_out_lfo_1_sqr(0.0),
        cv_out_lfo_1_sh_1(0.0),
        cv_out_lfo_1_sh_2(0.0),
        cv_out_lfo_2_sine(0.0),
        cv_out_lfo_2_tri(0.0),
        cv_out_lfo_2_ramp(0.0),
        cv_out_lfo_2_saw(0.0),
        cv_out_lfo_2_sqr(0.0),
        cv_out_lfo_2_sh_1(0.0),
        cv_out_lfo_2_sh_2(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        note_on = newData->note_on;
        lfo1_lamp = newData->lfo1_lamp;
        lfo2_lamp = newData->lfo2_lamp;
        cv_out_osc1_sine = newData->cv_out_osc1_sine;
        cv_out_osc1_triangular = newData->cv_out_osc1_triangular;
        cv_out_osc1_sawtooth = newData->cv_out_osc1_sawtooth;
        cv_out_osc1_rectangular = newData->cv_out_osc1_rectangular;
        cv_out_osc1_variable = newData->cv_out_osc1_variable;
        cv_out_osc2_sine = newData->cv_out_osc2_sine;
        cv_out_osc2_triangular = newData->cv_out_osc2_triangular;
        cv_out_osc2_sawtooth = newData->cv_out_osc2_sawtooth;
        cv_out_osc2_rectangular = newData->cv_out_osc2_rectangular;
        cv_out_osc2_variable = newData->cv_out_osc2_variable;
        cv_out_osc3_sine = newData->cv_out_osc3_sine;
        cv_out_osc3_triangular = newData->cv_out_osc3_triangular;
        cv_out_osc3_sawtooth = newData->cv_out_osc3_sawtooth;
        cv_out_osc3_rectangular = newData->cv_out_osc3_rectangular;
        cv_out_osc3_variable = newData->cv_out_osc3_variable;
        cv_out_mixer_1 = newData->cv_out_mixer_1;
        cv_out_mixer_2 = newData->cv_out_mixer_2;
        cv_out_envelope_1 = newData->cv_out_envelope_1;
        cv_out_envelope_2 = newData->cv_out_envelope_2;
        cv_out_amp_1 = newData->cv_out_amp_1;
        cv_out_amp_2 = newData->cv_out_amp_2;
        cv_out_mod_bus_1 = newData->cv_out_mod_bus_1;
        cv_out_mod_bus_2 = newData->cv_out_mod_bus_2;
        cv_out_lfo_1_sine = newData->cv_out_lfo_1_sine;
        cv_out_lfo_1_tri = newData->cv_out_lfo_1_tri;
        cv_out_lfo_1_ramp = newData->cv_out_lfo_1_ramp;
        cv_out_lfo_1_saw = newData->cv_out_lfo_1_saw;
        cv_out_lfo_1_sqr = newData->cv_out_lfo_1_sqr;
        cv_out_lfo_1_sh_1 = newData->cv_out_lfo_1_sh_1;
        cv_out_lfo_1_sh_2 = newData->cv_out_lfo_1_sh_2;
        cv_out_lfo_2_sine = newData->cv_out_lfo_2_sine;
        cv_out_lfo_2_tri = newData->cv_out_lfo_2_tri;
        cv_out_lfo_2_ramp = newData->cv_out_lfo_2_ramp;
        cv_out_lfo_2_saw = newData->cv_out_lfo_2_saw;
        cv_out_lfo_2_sqr = newData->cv_out_lfo_2_sqr;
        cv_out_lfo_2_sh_1 = newData->cv_out_lfo_2_sh_1;
        cv_out_lfo_2_sh_2 = newData->cv_out_lfo_2_sh_2;
    }
};


