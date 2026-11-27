#ifndef QUANTELIS_FIXED_POINT_Q_DIV_ROUND_EVEN_H
#define QUANTELIS_FIXED_POINT_Q_DIV_ROUND_EVEN_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute (a*2^f)/b to int32, nearest-even; f=0..31 and b!=0. */
bool quantelis_q_div_round_even(int32_t a, int32_t b, unsigned fractional_bits,
                         int32_t *quotient);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q_DIV_ROUND_EVEN_H */
