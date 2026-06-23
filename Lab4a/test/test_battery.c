/**
 * @file test_battery.c
 * @brief Unit tests for battery monitoring module.
 *
 * This test suite demonstrates the most commonly used CMock APIs in embedded firmware projects:
 * 1. ExpectAndReturn()
 * 2. Expect()
 * 3. ExpectWithArray()
 * 4. ReturnThruPtr()
 * 5. StubWithCallback()
 *
 * The goal of these tests is not only to verify battery functionality, 
 * but also to showcase different mocking techniques used when hardware is unavailable.
 */

#include "unity.h"
#include "battery.h"
#include "Mockadc_drv.h"
#include "Mockled_drv.h"
#include "Mockuart_drv.h"
#include "Mocksensor_drv.h"

/**
 * @brief Unity setup function.
 *
 * Executed before every test case.
 */
void setUp(void)
{
}

/**
 * @brief Unity teardown function.
 *
 * Executed after every test case.
 */
void tearDown(void)
{
}

/**
 * @brief Verify battery percentage calculation.
 *
 * Demonstrates:  ExpectAndReturn()
 * Since no real ADC hardware exists during unit testing, the ADC driver is mocked.
 * The mock is configured to:
 *     Expect:
 *         adc_read_battery_mv()
 *     Return:
 *         3700mV
 * The battery module converts this voltage into a battery percentage.
 * Calculation:
 *     3200mV -> 0%
 *     4200mV -> 100%
 *     3700mV -> 50%
 *
 * This test passes when:
 *     - ADC is called exactly once
 *     - Returned voltage is converted correctly
 * This test fails when:
 *     - ADC is never called
 *     - ADC is called more than once
 *     - Percentage calculation is incorrect
 */
void test_battery_percentage_half(void)
{
    /* Configure ADC mock to return 3700mV, when adc_read_battery_mv() is called. */
    adc_read_battery_mv_ExpectAndReturn(3700);

    TEST_ASSERT_EQUAL_UINT8(
        50,
        battery_get_percentage());
}

/**
 * @brief Verify low battery warning LED.
 *
 * Demonstrates:  Expect()
 * The objective is to verify that the battery module requests the LED driver to turn ON
 * when battery level becomes low.
 *
 * This test passes when:
 *     - ADC returns low battery voltage
 *     - led_warning_on() is called
 *
 * This test fails when:
 *     - LED function is not called
 *     - Wrong LED function is called
 */
void test_battery_update_led_low(void)
{
    /* Simulate low battery voltage */
    adc_read_battery_mv_ExpectAndReturn(3300);

    /* Expect the warning LED driver to be called.
     * CMock records this expectation and verifies it at the end of the test.
     */
    led_warning_on_Expect();

    /* Execute function under test. */
    battery_update_led();
}

/**
 * @brief Verify telemetry packet generation.
 *
 * Demonstrates:  ExpectWithArray()
 * Expected Packet:
 *     Byte 0 = 0xAA
 *     Byte 1 = Battery Percentage
 *     Byte 2 = 0x55
 * For 3700mV:
 *     [0xAA][50][0x55]
 *
 * This test passes when:
 *     - ADC returns 3700mV
 *     - Packet contents are correct
 *     - Packet length is correct
 *     - uart_send() is called exactly once
 *
 * This test fails when:
 *     - Packet contents differ
 *     - Packet length differs
 *     - UART function is never called
 */
void test_battery_send_telemetry(void)
{
    /* Expected telemetry packet.
     * Byte0 : Start Of Frame
     * Byte1 : Battery Percentage
     * Byte2 : End Of Frame
     */
    uint8_t expected[] = { 0xAA, 50, 0x55 };

  /* Configure ADC mock to return 3700mV, when adc_read_battery_mv() is called. */
    adc_read_battery_mv_ExpectAndReturn(3700);

    /**
     * Configure UART mock.
     * Expect: uart_send(expected, 3);
     *
     * CMock verifies:
     *     - Function call occurs
     *     - Array contents match
     *     - Array length matches
     * If any byte differs, the test automatically fails.
     */
    uart_send_ExpectWithArray(
        expected,
        3,
        3);

    /*Execute function under test.
     * Expected execution path:
     * battery_send_telemetry()
     *     |
     *     +--> battery_get_percentage()
     *              |
     *              +--> adc_read_battery_mv()
     *                      returns 3700mV
     *     +--> Create packet
     *              [0xAA][50][0x55]
     *     +--> uart_send()
     */
    battery_send_telemetry();
}


/**
 * @brief Verify temperature retrieval through pointer.
 *
 * Demonstrates:
 *     - ExpectAndReturn()
 *     - ReturnThruPtr()
 *
 * Many embedded drivers return data through output parameters.
 * Example:
 *     bool sensor_read_temperature(
 *         int16_t *temperature);
 *
 * The driver writes the measured temperature into the memory location supplied by the caller.
 *
 * During unit testing there is no real sensor attached.
 * Therefore, we mock the sensor driver and simulate:
 *     1. Successful API execution
 *     2. Temperature value written through pointer
 *
 * This test passes when:
 *     - sensor_read_temperature() is called
 *     - Mock returns success (true)
 *     - Mock writes expected_temperature through the pointer parameter
 *     - battery_get_temperature() returns 42
 * Note:
 *     This example uses ReturnThruPtr() to demonstrate how output parameters can be populated by a mock.
 */
void test_battery_get_temperature(void)
{
    /* Value that will be copied by CMock into the pointer supplied to sensor_read_temperature().*/
    int16_t expected_temperature = 42;

    /**
     * Expect the sensor driver to be called once.
     * The first parameter is not important for this demonstration because ReturnThruPtr() performs
     * the actual data injection.
     */
     sensor_read_temperature_ExpectAndReturn(
        NULL,
        true);
    
    /**
     * Ignore the output parameter comparison.
     * The function under test creates its own local variable and passes its address to the sensor driver. 
     * Since the test does not know that address in advance, IgnoreArg allows any pointer
     * value to be accepted while ReturnThruPtr() injects the desired temperature value.
     */
    sensor_read_temperature_IgnoreArg_temperature();
    
    /**
     * Simulate the driver writing:
     *     *temperature = 42;
     * into the output parameter supplied by the production code.
     */
    sensor_read_temperature_ReturnThruPtr_temperature(
        &expected_temperature);

    /**
     * Verify that the value written through the pointer is returned by the function under test.
     */
    TEST_ASSERT_EQUAL(
        42,
        battery_get_temperature());
}

/**
 * @brief ADC callback used by StubWithCallback().
 *
 * Demonstrates dynamic mock behaviour.
 * Instead of always returning the same value, each call returns a different battery voltage.
 *
 * Call #0 -> 4200mV
 * Call #1 -> 3900mV
 * Call #2 -> 3500mV
 * Call #3 -> 3200mV
 *
 * This simulates a battery gradually discharging over time.
 *
 * @param calls Number of times callback has been executed.
 *
 * @return Simulated battery voltage.
 */
static uint16_t adc_callback(
    int calls)
{
    static uint16_t values[] =
    {
        4200,
        3900,
        3500,
        3200
    };

    return values[calls];
}

/**
 * @brief Verify behaviour using callback driven mocks.
 *
 * Demonstrates:  StubWithCallback()
 * Unlike ExpectAndReturn(), a callback can generate different values each time the mocked function is called.
 * Test Flow:
 *     Call #1 -> 4200mV
 *     Call #2 -> 3900mV
 *     Call #3 -> 3500mV
 *     Call #4 -> 3200mV
 *
 * The final voltage enters the low battery region and should trigger the warning LED.
 * This test passes when:
 *     - Callback is executed
 *     - Different values are returned
 *     - LED warning is triggered at low voltage
 *
 * This test fails when:
 *     - Callback is not invoked
 *     - LED is not activated
 */
void test_battery_monitor_task_callback(void)
{
    /* Replace mock behaviour with callback.
     * Every invocation of adc_read_battery_mv() will call adc_callback().
     */
    adc_read_battery_mv_StubWithCallback(
        adc_callback);

    /*  Battery still healthy. */
    battery_monitor_task();

    /* Battery still healthy. */
    battery_monitor_task();

    /* Battery approaching low level. */
    battery_monitor_task();

    /* Expect warning LED when battery reaches critical voltage. */
    led_warning_on_Expect();

    /* Final callback invocation returns 3200mV. Warning LED should be activated. */
    battery_monitor_task();
}