#include "debug.h"
#include "tan.h"
#include "tanh.h"

#define PI 3.14159265358979323846f
#define fabs(x) ((x) > 0 ? (x) : -(x))

#define FILTER_TYPE_LADDER_BYPASS     -1
#define FILTER_TYPE_LADDER_LOWPASS_6   0
#define FILTER_TYPE_LADDER_LOWPASS_12  1
#define FILTER_TYPE_LADDER_LOWPASS_18  2
#define FILTER_TYPE_LADDER_LOWPASS_24  3
#define FILTER_TYPE_LADDER_HIGHPASS_6  4
#define FILTER_TYPE_LADDER_HIGHPASS_12 5
#define FILTER_TYPE_LADDER_HIGHPASS_18 6
#define FILTER_TYPE_LADDER_HIGHPASS_24 7
#define FILTER_TYPE_SVF_LOWPASS_12     8
#define FILTER_TYPE_SK_LOWPASS_12      9
#define FILTER_TYPE_SVF_HIGHPASS_12    10
#define FILTER_TYPE_SK_HIGHPASS_6      11

inline float4x32 pow(float4x32 x, TJBox_Float32 y) {
    //float4x32 result;
    //result[0] = powf(x[0], y);
    //result[1] = powf(x[1], y);
    //return result;
    if (y) {
        return x*x;
    }
    else {
        return x*x;
    }
}

inline float4x32 fabs_vec(float4x32 x) {
    float4x32 result;
    result[0] = fabs(x[0]);
    result[1] = fabs(x[1]);
    return result;
}

inline TJBox_Float32 tan_lookup(TJBox_Float32 x) {
	if (x < 0) {
		x = -x;
		TJBox_Float32 findex = x*TAN_TABLE_MULT;
		int floored = (int)findex;
		TJBox_Float32 frac = findex - floored; 
		TJBox_Float32 val_1 = *(TJBox_Float32*)(tan_table+floored);
		TJBox_Float32 val_2 = *(TJBox_Float32*)(tan_table+floored+1);
		return -((1 - frac)*val_1 + frac*val_2);
	}
	else { 
		TJBox_Float32 findex = x*TAN_TABLE_MULT;
		int floored = (int)findex;
		TJBox_Float32 frac = findex - floored; 
		TJBox_Float32 val_1 = *(TJBox_Float32*)(tan_table+floored);
		TJBox_Float32 val_2 = *(TJBox_Float32*)(tan_table+floored+1);
		return (1 - frac)*val_1 + frac*val_2;
	}
}

/*
inline TJBox_Float32 tan_lookup_fast(TJBox_Float32 x) {
	if (x < 0) {
		x = -x;
		TJBox_Float32 findex = x*TAN_TABLE_MULT;
		int floored = (int)findex;
		TJBox_Float32 val_1 = *(TJBox_Float32*)(tan_table+floored);
		return -val_1;
	}
	else {
		TJBox_Float32 findex = x*TAN_TABLE_MULT;
		int floored = (int)findex;
		TJBox_Float32 val_1 = *(TJBox_Float32*)(tan_table+floored);
		return val_1;
	}
}
*/

inline TJBox_Float32 tanh_lookup(TJBox_Float32 x) {
	if (x < 0) {
		x = -x;
		TJBox_Float32 findex = x*TANH_TABLE_MULT;
		unsigned int floored = (unsigned int)findex;
		if (floored > TANH_TABLE_SIZE-2) { 
			return -1.0f;
		}
		else {
			TJBox_Float32 frac = findex - floored; 
			TJBox_Float32 val_1 = *(TJBox_Float32*)(tanh_table+floored);
			TJBox_Float32 val_2 = *(TJBox_Float32*)(tanh_table+floored+1);
			return -((1 - frac)*val_1 + frac*val_2);
		}
	}
	else {
		TJBox_Float32 findex = x*TANH_TABLE_MULT;
		unsigned int floored = (unsigned int)findex;
		if (floored > TANH_TABLE_SIZE-2) { 
			return 1.0f;
		}
		else {
			TJBox_Float32 frac = findex - floored;
			TJBox_Float32 val_1 = *(TJBox_Float32*)(tanh_table+floored);
			TJBox_Float32 val_2 = *(TJBox_Float32*)(tanh_table+floored+1);
			return (1 - frac)*val_1 + frac*val_2;
		}
	}
}

const float4x32 TANH_TABLE_MULT_VEC = {TANH_TABLE_MULT, TANH_TABLE_MULT, TANH_TABLE_MULT, TANH_TABLE_MULT};

inline float4x32 tanh_lookup_dual(float4x32 x) {
    //x[0] = tanh_lookup(x[0]);
    //x[1] = tanh_lookup(x[1]);
    //return x;
    bool neg_x0 = false;
    if (x[0] < 0) {
        x[0] = -x[0];
        neg_x0 = true;
    }
    bool neg_x1 = false;
    if (x[1] < 0) {
        x[1] = -x[1];
        neg_x1 = true;
    }
    float4x32 findex = x*TANH_TABLE_MULT_VEC;
    uint4x32 floored = __builtin_convertvector(findex, uint4x32);
    if (floored[0] > TANH_TABLE_SIZE-2) {
        floored[0] = TANH_TABLE_SIZE-2;
    }
    if (floored[1] > TANH_TABLE_SIZE-2) {
        floored[1] = TANH_TABLE_SIZE-2;
    }
    float4x32 frac = findex - __builtin_convertvector(floored, float4x32);
    float4x32 val_1 = {*(TJBox_Float32*)(tanh_table+floored[0]+0), *(TJBox_Float32*)(tanh_table+floored[1]+0), 0.0, 0.0};
    float4x32 val_2 = {*(TJBox_Float32*)(tanh_table+floored[0]+1), *(TJBox_Float32*)(tanh_table+floored[1]+1), 0.0, 0.0};
    
    float4x32 output = ((ones - frac)*val_1 + frac*val_2);
    
    if (neg_x0) {
        output[0] = -output[0];
    }
    if (neg_x1) {
        output[1] = -output[1];
    }
    return output;
}

inline float4x32 tanh_lookup_quad(float4x32 x) {
    bool neg_x0 = false;
    if (x[0] < 0) {
        x[0] = -x[0];
        neg_x0 = true;
    }
    bool neg_x1 = false;
    if (x[1] < 0) {
        x[1] = -x[1];
        neg_x1 = true;
    }
    bool neg_x2 = false;
    if (x[2] < 0) {
        x[2] = -x[2];
        neg_x2 = true;
    }
    bool neg_x3 = false;
    if (x[3] < 0) {
        x[3] = -x[3];
        neg_x3 = true;
    }
    float4x32 findex = x*TANH_TABLE_MULT_VEC;
    uint4x32 floored = __builtin_convertvector(findex, uint4x32);
    if (floored[0] > TANH_TABLE_SIZE-2) {
        floored[0] = TANH_TABLE_SIZE-2;
    }
    if (floored[1] > TANH_TABLE_SIZE-2) {
        floored[1] = TANH_TABLE_SIZE-2;
    }
    if (floored[2] > TANH_TABLE_SIZE-2) {
        floored[2] = TANH_TABLE_SIZE-2;
    }
    if (floored[3] > TANH_TABLE_SIZE-2) {
        floored[3] = TANH_TABLE_SIZE-2;
    }
    float4x32 frac = findex - __builtin_convertvector(floored, float4x32);
    float4x32 val_1 = {*(TJBox_Float32*)(tanh_table+floored[0]+0), *(TJBox_Float32*)(tanh_table+floored[1]+0), *(TJBox_Float32*)(tanh_table+floored[2]+0), *(TJBox_Float32*)(tanh_table+floored[3]+0)};
    float4x32 val_2 = {*(TJBox_Float32*)(tanh_table+floored[0]+1), *(TJBox_Float32*)(tanh_table+floored[1]+1), *(TJBox_Float32*)(tanh_table+floored[2]+1), *(TJBox_Float32*)(tanh_table+floored[3]+1)};
    
    float4x32 output = ((ones - frac)*val_1 + frac*val_2);
    
    if (neg_x0) {
        output[0] = -output[0];
    }
    if (neg_x1) {
        output[1] = -output[1];
    }
    if (neg_x2) {
        output[2] = -output[2];
    }
    if (neg_x3) {
        output[3] = -output[3];
    }
    return output;
}

inline float4x32 tanh(float4x32 x) {
    float4x32 result = x;
    //result[0] = 2.5f*tanh_lookup(0.38f*x[0]);
    //result[1] = 2.5f*tanh_lookup(0.38f*x[1]);
    //result[2] = 2.5f*tanh_lookup(0.38f*x[2]);
    //result[3] = 2.5f*tanh_lookup(0.38f*x[3]);
    return result;
}

inline float4x32 tanh_opt(float4x32 x) {
    float4x32 result = x;
    //result[0] = 2.5f*tanh_lookup(0.38f*x[0]);
    //result[1] = 2.5f*tanh_lookup(0.38f*x[1]);
    return result;
}

inline float4x32 tanh_pirkle(TJBox_Float32 drive, float4x32 x) {
    TJBox_Float32 gain = 0.1f + drive;
    float4x32 gain_vec = {gain, gain, gain, gain};
    TJBox_Float32 undo = 1.0f/gain;
    float4x32 undo_vec = {undo, undo, undo, undo};
    x *= gain_vec;
    float4x32 result = zeros;
    //result[0] = tanh_lookup(x[0]);
    //result[1] = tanh_lookup(x[1]);
    //result[2] = tanh_lookup(x[2]);
    //result[3] = tanh_lookup(x[3]);
    result = tanh_lookup_quad(x);
    result *= undo_vec;
    return result;
}

inline float4x32 tanh_opt_pirkle(TJBox_Float32 drive, float4x32 x) {
    TJBox_Float32 gain = 0.1f + drive;
    float4x32 gain_vec = {gain, gain, gain, gain};
    TJBox_Float32 undo = 1.0f/gain;
    float4x32 undo_vec = {undo, undo, undo, undo};
    x *= gain_vec;
    float4x32 result = zeros;
    //result[0] = tanh_lookup(x[0]);
    //result[1] = tanh_lookup(x[1]);
    result = tanh_lookup_dual(x);
    result *= undo_vec;
    return result;
}

/*
inline TJBox_Float32 tanh_lookup_fast(TJBox_Float32 x) {
	if (x < 0) {
		x = -x;
		TJBox_Float32 findex = x*TANH_TABLE_MULT;
		int floored = (int)findex;
		if (floored > TANH_TABLE_SIZE-2) { 
			return -1.0f;
		}
		else {
			TJBox_Float32 val_1 = *(TJBox_Float32*)(tanh_table+floored);
			return -val_1;
		}
	}
	else {
		TJBox_Float32 findex = x*TANH_TABLE_MULT;
		int floored = (int)findex;
		if (floored > TANH_TABLE_SIZE-2) { 
			return 1.0f;
		}
		else {
			TJBox_Float32 val_1 = *(TJBox_Float32*)(tanh_table+floored);
			return val_1;
		}
	}
}
*/

class pirkle_pole_lp_simd_t {
public:
	float4x32 s_n;
public:
	pirkle_pole_lp_simd_t(void) {
		s_n = zeros;
	}
	void reset(void) {
		s_n = zeros;
	}
	inline float4x32 tick(float4x32 alpha, float4x32 input) {
		float4x32 sum_l = input - s_n;
		float4x32 v_n = alpha*sum_l;
		float4x32 sum_r = v_n + s_n;
		s_n = v_n + sum_r;
		return sum_r;
	}
    inline float4x32 tick_hq(TJBox_Float32 drive, float4x32 alpha, float4x32 input) {
        float4x32 sum_l = input - s_n;
        float4x32 v_n = tanh_pirkle(drive, alpha*sum_l);
        float4x32 sum_r = v_n + s_n;
        s_n = v_n + sum_r;
        return sum_r;
    }
    inline float4x32 tick_hq_opt(TJBox_Float32 drive, float4x32 alpha, float4x32 input) {
        float4x32 sum_l = input - s_n;
        float4x32 v_n = tanh_opt_pirkle(drive, alpha*sum_l);
        float4x32 sum_r = v_n + s_n;
        s_n = v_n + sum_r;
        return sum_r;
    }
};

class pirkle_pole_hp_simd_t {
public:
    float4x32 s_n;
public:
    pirkle_pole_hp_simd_t(void) {
        s_n = zeros;
    }
    void reset(void) {
        s_n = zeros;
    }
    inline float4x32 tick(float4x32 alpha, float4x32 input) {
        float4x32 sum_l = input - s_n;
        float4x32 v_n = alpha*sum_l;
        float4x32 sum_r = v_n + s_n;
        s_n = v_n + sum_r;
        return input - sum_r;
    }
};

class pirkle_pole_svf_simd_t {
public:
    float4x32 s_n;
public:
    pirkle_pole_svf_simd_t(void) {
        s_n = zeros;
    }
    void reset(void) {
        s_n = zeros;
    }
    inline float4x32 tick(float4x32 alpha, float4x32 input) {
        float4x32 v_n = alpha*input;
        float4x32 sum_r = v_n + s_n;
        s_n = v_n + sum_r;
        return sum_r;
    }
    inline float4x32 tick_sat(TJBox_Float32 drive, float4x32 alpha, float4x32 input) {
        float4x32 v_n = alpha*input;
        float4x32 sum_r = v_n + s_n;
        sum_r = tanh_pirkle(-0.09f + 0.89f*drive, sum_r);
        s_n = v_n + sum_r;
        return sum_r;
    }
};

class ff_comb_t {
public:
    TJBox_Float32 g;
    TJBox_Float32 M;
    class circular_buffer_t *delay;
public:
    ff_comb_t(void) {
        g = 0.0;
        M = 0.0;
        delay = new circular_buffer_t();
    }
    void reset(void) {
        g = 0.0;
        M = 0.0;
        delay->clear();
    }
    inline float4x32 tick(float4x32 input) {
        float4x32 output = {0.0, 0.0, 0.0, 0.0};
        float4x32 g_vec = {g, g, g, g};
        output = (input + g_vec*delay->delayed(M))/(ones + g_vec);
        delay->pushSample(input);
        delay->sync();
        return output;
    }
};

class fb_comb_plus_t {
public:
    TJBox_Float32 g;
    TJBox_Float32 M;
    class circular_buffer_t *delay;
public:
    fb_comb_plus_t(void) {
        g = 0.0;
        M = 0.0;
        delay = new circular_buffer_t();
    }
    void reset(void) {
        g = 0.0;
        M = 0.0;
        delay->clear();
    }
    inline float4x32 tick(float4x32 input) {
        float4x32 output = {0.0, 0.0, 0.0, 0.0};
        float4x32 g_vec = {g, g, g, g};
        output = (input + g_vec*delay->delayed(M));
        delay->pushSample(output);
        delay->sync();
        output /= (ones + g_vec);
        return output;
    }
};

class fb_comb_minus_t {
public:
    TJBox_Float32 g;
    TJBox_Float32 M;
    class circular_buffer_t *delay;
public:
    fb_comb_minus_t(void) {
        g = 0.0;
        M = 0.0;
        delay = new circular_buffer_t();
    }
    void reset(void) {
        g = 0.0;
        M = 0.0;
        delay->clear();
    }
    inline float4x32 tick(float4x32 input) {
        float4x32 output = {0.0, 0.0, 0.0, 0.0};
        float4x32 g_vec = {g, g, g, g};
        output = (input - g_vec*delay->delayed(M));
        delay->pushSample(output);
        delay->sync();
        output /= (ones + g_vec);
        return output;
    }
};

class resonator_t {
private:
    float4x32 fConst0;
    float4x32 fConst1;
    float4x32 fConst2;
    float4x32 fVec0[3];
    float4x32 fRec0[3];
    int system_sample_rate_prev;
    TJBox_Float32 res_prev;
    TJBox_Float32 freq_prev;
public:
    resonator_t() : system_sample_rate_prev(-1), res_prev(-1.0f), freq_prev(-1.0f) {
        for (int i=0; i<3; i++) fVec0[i] = zeros;
        for (int i=0; i<3; i++) fRec0[i] = zeros;
    }
    float4x32 tick(int system_sample_rate, TJBox_Float32 res, TJBox_Float32 freq, float4x32 input) {
        if (res != res_prev || freq != freq_prev || system_sample_rate != system_sample_rate_prev) {
            if (freq > 20000) {
                freq = 20000;
            }
            else if (freq < 20) {
                freq = 20;
            }
            TJBox_Float32 bw = 1.0f*(1.0f - 0.9f*res)*freq;
            TJBox_Float32 fConst0_single = expf((0 - (bw*3.141592653589793f / system_sample_rate)));
            TJBox_Float32 fConst1_single = (2 * cosf((freq*2*3.141592653589793f / system_sample_rate)));
            TJBox_Float32 fConst2_single = (0.5f * (1 - 0.99f*fConst0_single*fConst0_single));
            float4x32 fConst0_tmp = {fConst0_single, fConst0_single, fConst0_single, fConst0_single};
            float4x32 fConst1_tmp = {fConst1_single, fConst1_single, fConst1_single, fConst1_single};
            float4x32 fConst2_tmp = {fConst2_single, fConst2_single, fConst2_single, fConst2_single};
            fConst0 = fConst0_tmp;
            fConst1 = fConst1_tmp;
            fConst2 = fConst2_tmp;
            system_sample_rate_prev = system_sample_rate;
            res_prev = res;
            freq_prev = freq;
        }
        float4x32 input0 = input;
        float4x32 output0 = {0.0, 0.0, 0.0, 0.0};
        float4x32 fTemp0 = input0;
        fVec0[0] = fTemp0;
        fRec0[0] = ((fConst2 * (fVec0[0] - fVec0[2])) + (fConst0 * ((fConst1 * fRec0[1]) - (fConst0 * fRec0[2]))));
        output0 = fRec0[0];
        // post processing
        fRec0[2] = fRec0[1]; fRec0[1] = fRec0[0];
        fVec0[2] = fVec0[1]; fVec0[1] = fVec0[0];
        return output0;
    }
};

class vcf_t {
private:
	// Pirkle Values
    TJBox_Float32 k, alpha_4_f1, alpha_4_f2;
    float4x32 comp_vec, k_vec, alpha_vec, mult_0_vec, mult_1_vec, mult_2_vec, mult_3_vec, mult_4_vec;
    float4x32 alpha_0_vec, beta_2_vec, beta_3_vec;
    float4x32 rho_vec;
	// Previous
	TJBox_Float32 freq1_prev;
    TJBox_Float32 freq2_prev;
    TJBox_Float32 lp_1_freq_prev;
    TJBox_Float32 hp_1_freq_prev;
    TJBox_Float32 res_prev;
    TJBox_Float32 lp_1_res_prev;
    TJBox_Float32 hp_1_res_prev;
    TJBox_Float32 drive_prev;
    int mode1_prev;
    int mode2_prev;
    int algorithm_prev;
	int system_sample_rate_prev;
	int lp_1_system_sample_rate_prev;
	int hp_1_system_sample_rate_prev;
	// Poles
	pirkle_pole_lp_simd_t *lp_pole_simd_1;
	pirkle_pole_lp_simd_t *lp_pole_simd_2;
	pirkle_pole_lp_simd_t *lp_pole_simd_3;
	pirkle_pole_lp_simd_t *lp_pole_simd_4;
    pirkle_pole_hp_simd_t *hp_pole_simd_1;
    pirkle_pole_hp_simd_t *hp_pole_simd_2;
    pirkle_pole_svf_simd_t *svf_pole_simd_1;
    pirkle_pole_svf_simd_t *svf_pole_simd_2;
    // Combs
    fb_comb_plus_t *fb_comb_plus;
    fb_comb_minus_t *fb_comb_minus;
    // Resonators
    resonator_t *resonator_1;
    resonator_t *resonator_2;
    // Oversampling
    circular_buffer_t *in_samples;
    circular_buffer_t *up_samples;
    circular_buffer_t *filt_samples;
    circular_buffer_t *out_samples;
    oversample_t *oversampler;
    resample_t *resampler;
    //int oversample_factor;
    // Analog
    float4x32 y_a, y_b, y_c, y_d;
    float4x32 y_d_est;
    float4x32 y_a_prev, y_b_prev, y_c_prev, y_d_prev;
    float4x32 y_a_prev_prev, y_b_prev_prev, y_c_prev_prev, y_d_prev_prev;
    float4x32 tanh_y_a, tanh_y_b, tanh_y_c, tanh_y_d;
    float4x32 g_vec;
public:
	vcf_t(void);
    float4x32 lp_1(int system_sample_rate, TJBox_Float32 freq, float4x32 input);
    float4x32 hp_1(int system_sample_rate, TJBox_Float32 freq, float4x32 input);
    float4x32 tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, int algorithm, TJBox_Float32 drive, float4x32 input_in);
	float4x32 pirkle_f16_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, int algorithm, TJBox_Float32 drive, float4x32 input);
    float4x32 viking_moog_centered_tick_simd(int system_sample_rate, bool high_quality, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, int mode1, int mode2, int algorithm, float4x32 input);
    float4x32 viking_moog_tick_simd(int system_sample_rate, TJBox_Float32 freq, TJBox_Float32 res, int mode, float4x32 input);
    float4x32 pirkle_svf_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, int mode1, int mode2, TJBox_Float32 drive, float4x32 input);
    float4x32 pirkle_sk_lp_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, TJBox_Float32 drive, float4x32 input);
    float4x32 pirkle_sk_hp_tick_simd(int system_sample_rate, TJBox_Float32 freq1, TJBox_Float32 freq2, TJBox_Float32 res, TJBox_Float32 comp, TJBox_Float32 drive, float4x32 input);
    void reset(void) {
		lp_pole_simd_1->reset();
		lp_pole_simd_2->reset();
		lp_pole_simd_3->reset();
		lp_pole_simd_4->reset();
        hp_pole_simd_1->reset();
        hp_pole_simd_2->reset();
        svf_pole_simd_1->reset();
        svf_pole_simd_2->reset();
        freq1_prev = -1;
        freq2_prev = -1;
        res_prev = -1;
	}
};
