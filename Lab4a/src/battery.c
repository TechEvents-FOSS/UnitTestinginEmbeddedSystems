#include "battery.h"

#include "adc_drv.h"
#include "led_drv.h"
#include "uart_drv.h"
#include "sensor_drv.h"

#define BATTERY_MIN_MV    (3200U)
#define BATTERY_MAX_MV    (4200U)

uint8_t battery_get_percentage(void)
{
    uint16_t mv = adc_read_battery_mv();

    if (mv <= BATTERY_MIN_MV)
    {
        return 0;
    }

    if (mv >= BATTERY_MAX_MV)
    {
        return 100;
    }

    return (uint8_t)(
        ((uint32_t)(mv - BATTERY_MIN_MV) * 100U) /
        (BATTERY_MAX_MV - BATTERY_MIN_MV));
}

battery_health_t battery_get_health(void)
{
    uint16_t mv = adc_read_battery_mv();

    if (mv <= 3300U)
    {
        return BATTERY_HEALTH_CRITICAL;
    }

    if (mv <= 3600U)
    {
        return BATTERY_HEALTH_LOW;
    }

    return BATTERY_HEALTH_GOOD;
}

void battery_update_led(void)
{
    if (battery_get_percentage() < 20U)
    {
        led_warning_on();
    }
    else
    {
        led_warning_off();
    }
}

void battery_send_telemetry(void)
{
    uint8_t packet[3];

    packet[0] = 0xAA;
    packet[1] = battery_get_percentage();
    packet[2] = 0x55;

    uart_send(
        packet,
        sizeof(packet));
}

int16_t battery_get_temperature(void)
{
    int16_t temperature = 0;

    (void)sensor_read_temperature(
        &temperature);

    return temperature;
}

void battery_monitor_task(void)
{
    if (battery_get_percentage() < 20U)
    {
        led_warning_on();
    }
}