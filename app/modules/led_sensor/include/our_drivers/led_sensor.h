#ifndef COURSE_LED_SENSOR_H_
#define COURSE_LED_SENSOR_H_

#include <zephyr/drivers/sensor.h>

/* Exercise-specific channel: channel_get switches the LED off and returns 0. */
#define SENSOR_CHAN_LED_STATE ((enum sensor_channel)SENSOR_CHAN_PRIV_START)

#endif /* COURSE_LED_SENSOR_H_ */
