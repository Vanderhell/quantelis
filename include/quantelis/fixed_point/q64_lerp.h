#ifndef QUANTELIS_FIXED_POINT_Q64_LERP_H
#define QUANTELIS_FIXED_POINT_Q64_LERP_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convex same-scale signed int64 interpolation at numerator/denominator.
 * Requires denominator>0 and numerator<=denominator. The exact final value
 * rounds nearest-even. Invalid inputs fail without modifying *result. */
bool quantelis_q64_lerp(int64_t a, int64_t b, uint64_t numerator,
                 uint64_t denominator, int64_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q64_LERP_H */
