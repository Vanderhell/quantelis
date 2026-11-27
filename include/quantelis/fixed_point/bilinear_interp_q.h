#ifndef QUANTELIS_FIXED_POINT_BILINEAR_INTERP_Q_H
#define QUANTELIS_FIXED_POINT_BILINEAR_INTERP_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Single-round bilinear interpolation of signed-Q15 corners. fx/fy are
 * unsigned Q0.16 in [0,65536]; output rounds nearest, ties-to-even. */
bool quantelis_bilinear_interp_q(int16_t v00_q15, int16_t v10_q15,
                          int16_t v01_q15, int16_t v11_q15,
                          uint32_t fx_q0_16, uint32_t fy_q0_16,
                          int16_t *value_q15);



#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_BILINEAR_INTERP_Q_H */
