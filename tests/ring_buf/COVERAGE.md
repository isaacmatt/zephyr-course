# Lecture 8 task 2: ring buffer coverage

The coverage-enabled Twister run passed all **8 tests**, with no failures or
skips, using Zephyr 4.2.0 on `native_sim/native/64` in Ubuntu WSL.

The report is focused on `app/modules/ring_buf`, not the whole Zephyr image.
Open [the HTML report](../../twister-out/coverage/index.html), then select
`ring_buf.c` to see the annotated source. A machine-readable summary is included
at `twister-out/coverage/summary.json`.

| Metric | Measured | Homework expectation |
| --- | --- | --- |
| Lines | 81.4% (35/43) | 81.4% (35/43) |
| Functions | 100.0% (7/7) | 100.0% (7/7) |
| Branches | 64.3% (9/14) | 64.3% (9/14) |

All three measurements match the homework. Every public function is exercised,
but the specification intentionally leaves several error paths untested.

## Uncovered source paths

Line numbers refer to `app/modules/ring_buf/src/ring_buf.c`.

| Lines | Uncovered behavior | Additional cases that would exercise it |
| --- | --- | --- |
| 24-25 | `rb_init()` rejects an invalid capacity | Initialize with 0 and with `RING_BUF_MAX_CAPACITY + 1`; expect `-EINVAL` in both cases. These exercise both invalid branches of the short-circuit condition. |
| 57-58 | `rb_pop()` rejects an empty buffer | Pop from a freshly initialized buffer with a valid output pointer; expect `-ENODATA`. |
| 71-72 | `rb_peek()` rejects a null output pointer | Call `rb_peek(NULL)`; expect `-EINVAL`. |
| 75-76 | `rb_peek()` rejects an empty buffer | Peek into a freshly initialized buffer with a valid output pointer; expect `-ENODATA`. |

The task 1 tests already cover a full-buffer push and a null-pointer pop, so
those error paths appear as covered. The cases above are analysis only: the
eight specified tests and the ring buffer implementation are unchanged in this
task 2 submission.

## Reproduction

From a configured Linux/WSL Zephyr workspace, the equivalent command is:

```bash
ZEPHYR_TOOLCHAIN_VARIANT=host west twister \
    -T tests/ring_buf -p native_sim/native/64 --force-platform \
    --coverage --coverage-tool gcovr \
    --coverage-basedir app/modules/ring_buf
```

This machine uses the 64-bit native simulator with its installed host compiler;
`--force-platform` overrides the test manifest's allowance of only the default
32-bit native simulator and `qemu_x86`. The same test sources execute.

WSL's Python 3.14 also needed a local launcher selecting the `fork`
multiprocessing start method expected by Zephyr 4.2's Twister jobserver. This
environment compatibility adjustment is in the ignored `build` directory and
does not modify Zephyr or the tests.

The complete HTML report and its CSS/JavaScript assets are committed under
`twister-out/coverage/`. Twister's raw build products remain ignored. This
submission is tagged locally as `l8-task2`.
