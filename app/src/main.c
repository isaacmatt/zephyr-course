#include <errno.h>
#include <our_drivers/led_sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    const struct device *led = DEVICE_DT_GET(DT_ALIAS(app_led));
    struct sensor_value state;
    int ret;

    if (!device_is_ready(led)) {
        LOG_ERR("LED sensor is not ready");
        return -ENODEV;
    }

    /* Task 2: change the driver's dynamic active parameter via its extension. */
    ret = led_sensor_set_active(led, true);
    if (ret < 0) {
        LOG_ERR("LED extension failed: %d", ret);
        return ret;
    }
    LOG_INF("LED ON (custom extension)");
    k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

    ret = led_sensor_set_active(led, false);
    if (ret < 0) {
        LOG_ERR("LED extension failed: %d", ret);
        return ret;
    }
    LOG_INF("LED OFF (custom extension)");
    k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

    while (1) {
        ret = sensor_sample_fetch(led);
        if (ret < 0) {
            LOG_ERR("LED fetch failed: %d", ret);
            return ret;
        }
        LOG_INF("LED ON (sample_fetch)");
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

        ret = sensor_channel_get(led, SENSOR_CHAN_LED_STATE, &state);
        if (ret < 0) {
            LOG_ERR("LED channel_get failed: %d", ret);
            return ret;
        }
        LOG_INF("LED OFF (channel_get), state: %d", state.val1);
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
    }
    return 0;
}
