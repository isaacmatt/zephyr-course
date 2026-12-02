# Lecture 7 shell homework

## Task 1 (`l7-task1`)

The UART shell starts automatically at 115200 baud. The app leaves the LED off
at startup and lets shell commands control it; there is no background blink
loop to overwrite the commanded state. Logging uses the shell backend so it
shares the UART with the prompt.

Commands registered in `src/sensor_shell.c`:

```text
sensor info     # Print device name and ready: yes/no
sensor fetch    # sensor_sample_fetch(): LED ON
sensor read     # sensor_channel_get(): LED OFF, prints state 0 and fraction 0
sensor -h       # Show command help
```

These commands reject extra arguments using `SHELL_CMD_ARG`. Driver failures
are reported with `shell_error` and returned to the shell. `info` reports
readiness even when the driver is not ready. The built-in sensor shell is
disabled because this homework registers its own `sensor` root command.

From a configured Zephyr workspace, build and flash:

```powershell
west build -b course_nrf52840_scratch/nrf52840 -d build/l7-task1 app -- -DBOARD_ROOT="$PWD"
west flash -d build/l7-task1
```

Open the board's UART terminal at 115200 baud, press Enter, and run the commands
above. Verify that fetch leaves LED0 on and read leaves it off. Try
`sensor fetch extra`: an argument-count error should leave the LED unchanged.

## Task 2 (`l7-task2`)

`sensor set <0|1>` calls the lecture 6 extension `led_sensor_set_active()` to
change the driver's dynamic `active` parameter and GPIO output. `0` means OFF;
`1` means ON. No GPIO or driver state changes occur for invalid input.

The command uses `SHELL_CMD_ARG` with one mandatory argument (the command
itself) and one optional value. This allows missing input to reach the handler
and receive an explicit `shell_error` message. The shell rejects extra values
automatically; the handler requires one value and validates it as exactly `0`
or `1`, reporting malformed and out-of-range input with `shell_error`.

Build and flash with the same commands above, substituting `build/l7-task2`
for `build/l7-task1`. In the terminal, check:

| Command | Expected result |
| --- | --- |
| `sensor set 1` | LED stays ON; active parameter 1 printed |
| `sensor set 0` | LED stays OFF; active parameter 0 printed |
| `sensor set` | Missing-value error; LED unchanged |
| `sensor set 2` | Range error; LED unchanged |
| `sensor set -1` | Range error; LED unchanged |
| `sensor set abc` | Invalid-value error; LED unchanged |
| `sensor set 1abc` | Invalid-value error; LED unchanged |
| `sensor set 1 extra` | Argument-count error; LED unchanged |
| `sensor read` | LED OFF and state 0 printed, as in task 1 |

Task 1 and task 2 are preserved as separate commits and annotated tags.
