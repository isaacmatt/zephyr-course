#define DT_DRV_COMPAT course_led_sensor

#include <errno.h>
#include <our_drivers/led_sensor.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(led_sensor, CONFIG_SENSOR_LOG_LEVEL);

struct led_sensor_config {
    struct gpio_dt_spec led;
};

struct led_sensor_data {
    bool active;
};

static int led_sensor_set(const struct device *dev, bool active)
{
    const struct led_sensor_config *cfg = dev->config;
    struct led_sensor_data *data = dev->data;
    int ret = gpio_pin_set_dt(&cfg->led, active);

    if (ret == 0) {
        data->active = active;
    }
    return ret;
}

static int led_sensor_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
    if (chan != SENSOR_CHAN_ALL && chan != SENSOR_CHAN_LED_STATE) {
        return -ENOTSUP;
    }
    return led_sensor_set(dev, true);
}

static int led_sensor_channel_get(const struct device *dev, enum sensor_channel chan,
                                  struct sensor_value *val)
{
    struct led_sensor_data *data = dev->data;
    int ret;

    if (chan != SENSOR_CHAN_LED_STATE) {
        return -ENOTSUP;
    }
    if (val == NULL) {
        return -EINVAL;
    }

    ret = led_sensor_set(dev, false);
    if (ret < 0) {
        return ret;
    }
    val->val1 = data->active;
    val->val2 = 0;
    return 0;
}

static DEVICE_API(sensor, led_sensor_api) = {
    .sample_fetch = led_sensor_sample_fetch,
    .channel_get = led_sensor_channel_get,
};

int led_sensor_set_active(const struct device *dev, bool active)
{
    if (dev == NULL) {
        return -EINVAL;
    }
    if (dev->api != &led_sensor_api) {
        return -ENOTSUP;
    }
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }

    return led_sensor_set(dev, active);
}

static int led_sensor_init(const struct device *dev)
{
    const struct led_sensor_config *cfg = dev->config;

    if (!gpio_is_ready_dt(&cfg->led)) {
        LOG_ERR("LED GPIO controller is not ready");
        return -ENODEV;
    }
    return gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
}

#define LED_SENSOR_DEFINE(inst)                                               \
    static struct led_sensor_data led_sensor_data_##inst;                     \
    static const struct led_sensor_config led_sensor_config_##inst = {        \
        .led = GPIO_DT_SPEC_INST_GET(inst, gpios),                             \
    };                                                                       \
    DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL,                         \
                          &led_sensor_data_##inst, &led_sensor_config_##inst, \
                          POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY,          \
                          &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_DEFINE)
