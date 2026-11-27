#ifndef QUANTELIS_FIXED_POINT_RAD_TO_DEG_Q_H
#define QUANTELIS_FIXED_POINT_RAD_TO_DEG_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert signed Q16.16 radians to signed Q16.16 degrees.
 * Returns false for null output or unrepresentable result and preserves output. */
bool quantelis_rad_to_deg_q(int32_t radians_q16, int32_t *degrees_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_RAD_TO_DEG_Q_H */
