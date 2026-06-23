#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>

/**
 * @brief Battery health status.
 *
 * Represents the current health condition of the battery
 * based on measured battery voltage.
 */
typedef enum
{
    BATTERY_HEALTH_GOOD = 0,    /**< Battery voltage is healthy */
    BATTERY_HEALTH_LOW,         /**< Battery voltage is low */
    BATTERY_HEALTH_CRITICAL     /**< Battery voltage is critical */
} battery_health_t;

/**
 * @brief Get battery percentage.
 *
 * Reads the battery voltage and converts it to a
 * percentage value between 0 and 100.
 *
 * @return Battery percentage.
 */
uint8_t battery_get_percentage(void);

/**
 * @brief Determine battery health state.
 *
 * Evaluates the battery voltage and returns the
 * corresponding health status.
 *
 * @return Battery health status.
 */
battery_health_t battery_get_health(void);

/**
 * @brief Update battery warning LED state.
 *
 * Turns the warning LED ON when battery level is low
 * and OFF when battery level is healthy.
 */
void battery_update_led(void);

/**
 * @brief Send battery telemetry packet.
 *
 * Creates and transmits a telemetry packet containing
 * battery information over UART.
 */
void battery_send_telemetry(void);

/**
 * @brief Get battery temperature.
 *
 * Reads the battery temperature from the temperature
 * sensor driver.
 *
 * @return Battery temperature in degrees Celsius.
 */
int16_t battery_get_temperature(void);

/**
 * @brief Execute battery monitoring task.
 *
 * Periodically checks battery status and performs
 * required actions such as updating LEDs and sending
 * telemetry.
 */
void battery_monitor_task(void);

#endif /* BATTERY_H */