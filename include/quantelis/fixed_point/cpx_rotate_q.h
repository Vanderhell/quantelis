#ifndef QUANTELIS_FIXED_POINT_CPX_ROTATE_Q_H
#define QUANTELIS_FIXED_POINT_CPX_ROTATE_Q_H
#include <stdbool.h>
#include <stdint.h>
#include <quantelis/fixed_point/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rotate same-scale signed int32 components counter-clockwise by an unsigned
 * Q0.32 turn angle. Uses a fixed 30-step CORDIC and nearest-even output
 * rounding. NULL pointers or a rounded result outside int32 fail without
 * modifying output. Exact input/output aliasing is supported. */
bool quantelis_cpx_rotate_q(const quantelis_cpx_q *input,
                             uint32_t angle_turns_q0_32,
                             quantelis_cpx_q *output);

#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_CPX_ROTATE_Q_H */
