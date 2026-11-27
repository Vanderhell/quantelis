#ifndef QUANTELIS_FIXED_POINT_RADPS_TO_RPM_Q_H
#define QUANTELIS_FIXED_POINT_RADPS_TO_RPM_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert signed Q16.16 radians per second to signed Q16.16 RPM.
 * Uses nearest-even rounding with a Q30 pi constant.
 * False on null output or unrepresentable result; output is preserved. */
bool quantelis_radps_to_rpm_q(int32_t radps_q16, int32_t *rpm_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_RADPS_TO_RPM_Q_H */
