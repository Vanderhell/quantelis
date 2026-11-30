#ifndef QUANTELIS_FIXED_POINT_CPX_Q_H
#define QUANTELIS_FIXED_POINT_CPX_Q_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Same-scale signed fixed-point complex value. */
typedef struct {
    int32_t real;
    int32_t imag;
} quantelis_cpx_q;

#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_CPX_Q_H */
