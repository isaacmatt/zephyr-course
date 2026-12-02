#include <errno.h>
#include <string.h>
#include <our_drivers/led_sensor.h>
#include <zephyr/shell/shell.h>

static const struct device *const sensor = DEVICE_DT_GET(DT_ALIAS(app_led));

static int sensor_check_ready(const struct shell *sh)
{
    if (!device_is_ready(sensor)) {
        shell_error(sh, "Sensor %s is not ready", sensor->name);
        return -ENODEV;
    }
    return 0;
}

static int cmd_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    int ret = sensor_check_ready(sh);

    if (ret < 0) {
        return ret;
    }
    ret = sensor_sample_fetch(sensor);
    if (ret < 0) {
        shell_error(sh, "Fetch failed: %d", ret);
        return ret;
    }
    shell_print(sh, "Sample fetched; LED ON");
    return 0;
}

static int cmd_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    struct sensor_value value;
    int ret = sensor_check_ready(sh);

    if (ret < 0) {
        return ret;
    }
    ret = sensor_channel_get(sensor, SENSOR_CHAN_LED_STATE, &value);
    if (ret < 0) {
        shell_error(sh, "Read failed: %d", ret);
        return ret;
    }
    shell_print(sh, "LED state: %d (fraction: %d); LED OFF", value.val1, value.val2);
    return 0;
}

static int cmd_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(sh, "Device: %s; ready: %s", sensor->name,
                device_is_ready(sensor) ? "yes" : "no");
    return 0;
}

static int cmd_sensor_set(const struct shell *sh, size_t argc, char **argv)
{
    int ret;

    if (argc != 2) {
        shell_error(sh, "Missing value. Usage: sensor set <0|1>");
        return -EINVAL;
    }
    if (strcmp(argv[1], "0") != 0 && strcmp(argv[1], "1") != 0) {
        shell_error(sh, "Value must be 0 (OFF) or 1 (ON)");
        return -EINVAL;
    }

    ret = sensor_check_ready(sh);
    if (ret < 0) {
        return ret;
    }
    ret = led_sensor_set_active(sensor, strcmp(argv[1], "1") == 0);
    if (ret < 0) {
        shell_error(sh, "Set failed: %d", ret);
        return ret;
    }
    shell_print(sh, "LED active parameter: %s (%s)", argv[1],
                strcmp(argv[1], "1") == 0 ? "ON" : "OFF");
    return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor,
    SHELL_CMD_ARG(fetch, NULL, "Fetch a sample (LED ON)", cmd_sensor_fetch, 1, 0),
    SHELL_CMD_ARG(read, NULL, "Read LED state (LED OFF)", cmd_sensor_read, 1, 0),
    SHELL_CMD_ARG(info, NULL, "Show device name and readiness", cmd_sensor_info, 1, 0),
    /* One optional value lets the handler print shell_error for a missing value.
     * The shell rejects extra values; the handler requires exactly one 0 or 1.
     */
    SHELL_CMD_ARG(set, NULL, "Set runtime active parameter: sensor set <0|1>",
                  cmd_sensor_set, 1, 1),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sub_sensor, "Lecture 7 LED sensor commands", NULL);
