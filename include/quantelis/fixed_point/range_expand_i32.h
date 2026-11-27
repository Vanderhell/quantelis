#ifndef QUANTELIS_FIXED_POINT_RANGE_EXPAND_I32_H
#define QUANTELIS_FIXED_POINT_RANGE_EXPAND_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Symmetrically expand a closed range by amount. Invalid bounds, overflow,
 * null outputs, or aliased output pointers fail without writes. */
bool quantelis_range_expand_i32(int32_t lower, int32_t upper, uint32_t amount,
                         int32_t *expanded_lower, int32_t *expanded_upper);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_RANGE_EXPAND_I32_H */
