# Lecture 6: LED sensor

This module follows the lecture's layout: `zephyr/module.yml` registers the
module, its root CMake and Kconfig files include the driver, and the binding
connects `course,led-sensor` nodes to the C implementation. The application
adds the module through `EXTRA_ZEPHYR_MODULES` before loading Zephyr.

Each enabled node gets its own immutable GPIO configuration, mutable LED state,
and device instance through `DT_INST_FOREACH_STATUS_OKAY`. Initialization runs
at `POST_KERNEL` with `CONFIG_SENSOR_INIT_PRIORITY` and leaves the LED off.

## API behavior

- `sensor_sample_fetch(dev)` turns the LED on and records state 1.
- `sensor_sample_fetch_chan(dev, SENSOR_CHAN_LED_STATE)` does the same.
- `sensor_channel_get(dev, SENSOR_CHAN_LED_STATE, &value)` turns the LED off
  and returns the resulting state (`val1 = 0`, `val2 = 0`).
- Unsupported channels return `-ENOTSUP` without changing the LED. GPIO errors
  propagate to the caller without updating the cached state or output value.

The private channel is declared in `include/our_drivers/led_sensor.h`.
The side effect in channel-get is intentional for this homework; this is an LED
exercise rather than a physical measurement sensor.

## Task 2: custom extension

`led_sensor_set_active(dev, active)` is a public, driver-specific extension
declared in the module header and implemented in the driver. It sets the GPIO
and changes the `active` parameter in that device's `struct led_sensor_data`.
The parameter updates only after a successful GPIO write. The function rejects
a null device, a device belonging to another driver, or a device that is not
ready before accessing its configuration or runtime data.

At tag `l6-task2`, `app/src/main.c` calls the extension with `true` and then `false` at startup,
logging `LED ON (custom extension)` and `LED OFF (custom extension)` with a
heartbeat delay after each call. It then continues the task 1 Sensor API loop.
The annotated tags `l6-task1` and `l6-task2` preserve the separate submissions.

## Build and run

From a configured Zephyr 4.2.0 workspace:

```powershell
west build -b course_nrf52840_scratch/nrf52840 -d build/l6-task1 app -- -DBOARD_ROOT="$PWD"
west flash -d build/l6-task1
```

For task 2, use `build/l6-task2` in both commands instead.

The copied board `course_nrf52840/nrf52840` also uses the same LED wiring.
`app/app.overlay` maps the sensor to the nRF52840 DK's active-low LED0 on P0.13.
Change that node's `gpios` property when using different hardware.

At tag `l6-task1`, the application uses only the Sensor API. It logs ON after fetch, waits
`CONFIG_APP_HEARTBEAT_PERIOD_MS` (500 ms by default), logs OFF and state 0 after
channel-get, then waits again. On hardware, confirm the LED starts off and
repeatedly lights and goes dark for the configured interval. GPIO DT helpers
handle the active-low polarity.

Lecture 7 replaces the automatic loop with interactive shell commands; see
`app/README.md` for the current application behavior and build instructions.
