#ifndef QUANTELIS_FIXED_POINT_DIRECTION_QUANTIZE8_Q_H
#define QUANTELIS_FIXED_POINT_DIRECTION_QUANTIZE8_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Quantize unsigned Q0.32 turns to nearest of 8 compass sectors (E through
 * SE counterclockwise), codes 0..7. Exact halfway values round CCW. */
bool quantelis_direction_quantize8_q(uint32_t phase_turns_q0_32, uint8_t *out);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_DIRECTION_QUANTIZE8_Q_H */
