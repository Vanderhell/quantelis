#ifndef QUANTELIS_FIXED_POINT_ONE_POLE_SMOOTHER_Q_H
#define QUANTELIS_FIXED_POINT_ONE_POLE_SMOOTHER_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Update caller-owned state toward input by Q16 alpha:
 * state += round-nearest-even((input-state)*alpha_q16/65536).
 * alpha_q16 must be in [0,65536]. Invalid input leaves state unchanged.
 * Per-sample coefficient: effective bandwidth depends on sample cadence. */
bool quantelis_one_pole_smoother_q(int32_t input, uint32_t alpha_q16, int32_t *state);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_ONE_POLE_SMOOTHER_Q_H */
