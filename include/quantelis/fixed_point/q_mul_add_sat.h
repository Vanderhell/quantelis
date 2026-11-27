#ifndef QUANTELIS_FIXED_POINT_Q_MUL_ADD_SAT_H
#define QUANTELIS_FIXED_POINT_Q_MUL_ADD_SAT_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* sat32(round_even(a*b/2^f)+c), f=0..31. */
bool quantelis_q_mul_add_sat(int32_t a, int32_t b, int32_t c,
                      unsigned fractional_bits, int32_t *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q_MUL_ADD_SAT_H */
