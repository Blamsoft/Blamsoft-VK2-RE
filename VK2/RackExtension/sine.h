#define PI 3.14159265358979323846f
#include "simd.h"
#include "sin.h"

const float4x32 sine_table_size = {SIN_TABLE_SIZE_FLOAT, SIN_TABLE_SIZE_FLOAT, SIN_TABLE_SIZE_FLOAT, SIN_TABLE_SIZE_FLOAT};

class sine_t {
private:
public:
	sine_t(void) {}
	inline TJBox_Float32 sample(TJBox_Float32 phase, TJBox_Float32 x);
	#if (BLAM_SIMD)
	inline float4x32 sample_simd(complex_t *coeffs, int harmonic, float4x32 phase, float4x32 phase_incoherence, float4x32 *x);
	#endif
	inline TJBox_Float32 sin_lookup(TJBox_Float32 x);
	inline TJBox_Float32 cos_lookup(TJBox_Float32 x);
};

inline TJBox_Float32 sine_t::sample(TJBox_Float32 phase, TJBox_Float32 x) {
	x += phase;
	int x_int = (int)x;
	x -= x_int;
	//x += 1.0f;
	//x_int = (int)x;
	//x -= x_int;
	TJBox_Float32 i_float = SIN_TABLE_SIZE*x;
	int i = (int)i_float;
	//TJBox_Float32 frac = i_float - i;
	//int j = i + 1;
	TJBox_Float32 val1 = *(TJBox_Float32*)&sin_table[i];
	//TJBox_Float32 val2 = *(TJBox_Float32*)&sin_table[j];
	//return (1.0f - frac)*val1 + frac*val2;
	return val1;
}

inline TJBox_Float32 sine_t::sin_lookup(TJBox_Float32 x) {
	x /= 2*PI;
	while (x < 0) {
		x += 1.0;
	}
	int factor = (int)x;
	TJBox_Float32 x_wrapped = x- factor;
	TJBox_Float32 i_float = SIN_TABLE_SIZE*x_wrapped;
	int i = (int)i_float;
	TJBox_Float32 interp = i_float - i;
	int j = i + 1;
	TJBox_Float32 val1 = *(TJBox_Float32*)&sin_table[i];
	TJBox_Float32 val2 = *(TJBox_Float32*)&sin_table[j];
	return (1.0f - interp)*val1 + interp*val2;
}

inline TJBox_Float32 sine_t::cos_lookup(TJBox_Float32 x) {
	x /= 2*PI;
	while (x < 0) {
		x += 1.0;
	}
	x += 0.25;
	int factor = (int)x;
	TJBox_Float32 x_wrapped = x- factor;
	TJBox_Float32 i_float = SIN_TABLE_SIZE*x_wrapped;
	int i = (int)i_float;
	TJBox_Float32 interp = i_float - i;
	int j = i + 1;
	TJBox_Float32 val1 = *(TJBox_Float32*)&sin_table[i];
	TJBox_Float32 val2 = *(TJBox_Float32*)&sin_table[j];
	return (1.0f - interp)*val1 + interp*val2;
}
