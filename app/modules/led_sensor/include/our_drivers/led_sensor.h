#ifndef COURSE_LED_SENSOR_H_
#define COURSE_LED_SENSOR_H_

#include <zephyr/drivers/sensor.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exercise-specific channel: channel_get switches the LED off and returns 0. */
#define SENSOR_CHAN_LED_STATE ((enum sensor_channel)SENSOR_CHAN_PRIV_START)

/**
 * Set the LED output and the device's runtime active parameter.
 *
 * On GPIO failure, the cached parameter is left unchanged.
 * Returns 0 on success, -EINVAL for NULL, -ENOTSUP for another driver,
 * -ENODEV if not ready, or the GPIO error.
 */
int led_sensor_set_active(const struct device *dev, bool active);

#ifdef __cplusplus
}
#endif

#endif /* COURSE_LED_SENSOR_H_ */
