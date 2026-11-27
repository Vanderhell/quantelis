#ifndef QUANTELIS_FIXED_POINT_RPM_TO_RADPS_Q_H
#define QUANTELIS_FIXED_POINT_RPM_TO_RADPS_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert signed Q16.16 RPM to signed Q16.16 radians per second.
 * Uses nearest-even rounding with a Q30 pi constant; null output fails. */
bool quantelis_rpm_to_radps_q(int32_t rpm_q16, int32_t *radps_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_RPM_TO_RADPS_Q_H */
