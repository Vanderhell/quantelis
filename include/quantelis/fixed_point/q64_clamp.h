#ifndef QUANTELIS_FIXED_POINT_Q64_CLAMP_H
#define QUANTELIS_FIXED_POINT_Q64_CLAMP_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Clamp a same-scale signed Q value to inclusive [lower, upper]. Invalid
 * bounds or null result return false and leave *result unchanged. */
bool quantelis_q64_clamp(int64_t value, int64_t lower, int64_t upper,
                  int64_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_Q64_CLAMP_H */
