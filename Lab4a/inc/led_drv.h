#ifndef LED_DRV_H
#define LED_DRV_H

/**
 * @brief Turn warning LED ON.
 *
 * Indicates low battery condition.
 */
void led_warning_on(void);

/**
 * @brief Turn warning LED OFF.
 *
 * Indicates battery condition is healthy.
 */
void led_warning_off(void);

#endif /* LED_DRV_H */