#ifndef QUANTELIS_FIXED_POINT_DEG_TO_RAD_Q_H
#define QUANTELIS_FIXED_POINT_DEG_TO_RAD_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert signed Q16.16 degrees to signed Q16.16 radians.
 * Uses round-to-nearest, ties-to-even with a Q30 pi constant.
 * Returns false for a null output pointer and leaves output unchanged. */
bool quantelis_deg_to_rad_q(int32_t degrees_q16, int32_t *radians_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_DEG_TO_RAD_Q_H */
