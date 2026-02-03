// idct.cpp

#include "idct1024.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

void idct(float in[DCT_LENGTH], float out[DCT_LENGTH]) {

#pragma HLS INTERFACE s_axilite register port=in
#pragma HLS INTERFACE s_axilite register port=out
#pragma HLS INTERFACE s_axilite port=return

    // Same normalization factors as in your forward DCT:
    const float scale0 = sqrtf(1.0f / DCT_LENGTH);
    const float scale  = sqrtf(2.0f / DCT_LENGTH);

    for (int n = 0; n < DCT_LENGTH; n++) {
        // start with the DC term
        float sum = in[0] * scale0;
        // add contributions from k = 1..N-1
        for (int k = 1; k < DCT_LENGTH; k++) {
            sum += in[k] * scale
                 * cosf(M_PI * k * (2.0f * n + 1.0f)
                             / (2.0f * DCT_LENGTH));
        }
        out[n] = sum;
    }
}
