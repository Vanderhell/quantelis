#ifndef QUANTELIS_FIXED_POINT_DECAY_FACTOR_FROM_TAU_Q_H
#define QUANTELIS_FIXED_POINT_DECAY_FACTOR_FROM_TAU_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return exp(-1/tau_steps) as nearest-even unsigned Q0.16 retention.
 * tau_steps must be positive; 65536 represents unity. */
bool quantelis_decay_factor_from_tau_q(uint32_t tau_steps, uint32_t *retention_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_DECAY_FACTOR_FROM_TAU_Q_H */
