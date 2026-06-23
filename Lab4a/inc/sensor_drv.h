#ifndef SENSOR_DRV_H
#define SENSOR_DRV_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Read temperature sensor.
 *
 * Reads the current temperature and stores the result
 * in the supplied output parameter.
 *
 * @param temperature Pointer to temperature value.
 *
 * @return true if reading succeeded.
 * @return false if reading failed.
 */
bool sensor_read_temperature(
    int16_t *temperature);

#endif /* SENSOR_DRV_H */