#ifndef QUANTELIS_FIXED_POINT_TABLE_INVERSE_INDEX_Q_H
#define QUANTELIS_FIXED_POINT_TABLE_INVERSE_INDEX_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Map a sample through a strictly increasing implicit-index table to a
 * clamped Q16.16 fractional index. Count is 2..32768. Interior fractions
 * round to nearest, ties-to-even. The table's strict ordering is a precondition. */
bool quantelis_table_inverse_index_q(const int32_t *values, size_t count,
                              int32_t sample, int32_t *index_q16_16);



#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_TABLE_INVERSE_INDEX_Q_H */
