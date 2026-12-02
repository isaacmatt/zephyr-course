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
