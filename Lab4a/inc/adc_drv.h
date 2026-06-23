#ifndef ADC_DRV_H
#define ADC_DRV_H

#include <stdint.h>

/**
 * @brief Read battery voltage.
 *
 * Reads the battery voltage from the ADC driver.
 *
 * @return Battery voltage in millivolts.
 */
uint16_t adc_read_battery_mv(void);

#endif /* ADC_DRV_H */