#ifndef QUANTELIS_FIXED_POINT_Q_HYPOT2_H
#define QUANTELIS_FIXED_POINT_Q_HYPOT2_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Nearest-even Euclidean norm of same-scale signed Q raw values. False on
 * null output or int32 result overflow; failure preserves *out. */
bool quantelis_q_hypot2(int32_t x, int32_t y, int32_t *out);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q_HYPOT2_H */
