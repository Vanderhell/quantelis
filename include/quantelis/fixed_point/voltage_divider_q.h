#ifndef QUANTELIS_FIXED_POINT_VOLTAGE_DIVIDER_Q_H
#define QUANTELIS_FIXED_POINT_VOLTAGE_DIVIDER_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantelis_voltage_divider_q(uint32_t input_q16, uint32_t resistance_top,
                          uint32_t resistance_bottom, uint32_t *output_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTELIS_FIXED_POINT_VOLTAGE_DIVIDER_Q_H */
