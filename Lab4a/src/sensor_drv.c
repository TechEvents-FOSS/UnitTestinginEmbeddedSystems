/**
 * @file sensor_drv.c
 * @brief Sensor driver implementation.
 */

#include "sensor_drv.h"

bool sensor_read_temperature(
    int16_t *temperature)
{
    *temperature = 25;

    return true;
}