#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    const struct device *sensor = DEVICE_DT_GET(DT_ALIAS(app_led));

    if (!device_is_ready(sensor)) {
        LOG_ERR("LED sensor is not ready; use sensor info to inspect it");
        return -ENODEV;
    }

    LOG_INF("LED sensor ready. Use sensor fetch, sensor read, or sensor info.");
    return 0;
}
