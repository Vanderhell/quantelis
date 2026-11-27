#ifndef QUANTELIS_FIXED_POINT_Q_MUL_ROUND_EVEN_H
#define QUANTELIS_FIXED_POINT_Q_MUL_ROUND_EVEN_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Multiply two signed int32 Q values with f fractional bits, nearest-even. */
bool quantelis_q_mul_round_even(int32_t a, int32_t b, unsigned fractional_bits,
                         int32_t *product);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q_MUL_ROUND_EVEN_H */
