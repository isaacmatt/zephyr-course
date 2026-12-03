/*
 * Ring Buffer Module - Homework Unit Tests
 *
 * Eight tests across three suites implement TEST_SPEC.md.
 *
 * Run:
 *   west twister -T tests/ring_buf -p native_sim
 * Windows:
 *   west twister -T tests/ring_buf -p qemu_x86
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

/*
 * Shared before hook: every suite reinitialises the ring buffer with a
 * capacity of 4 so tests start from a clean, known state. Capacity 4 is
 * enough to exercise FIFO order (push 1, 2, 3) and overflow (full at 4).
 */
static void before(void *f)
{
	ARG_UNUSED(f);
	zassert_ok(rb_init(4), "Test buffer initialization must succeed");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 *
 * Initial state and re-initialization behaviour.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

/* PROVIDED — study this test before writing the rest. */
ZTEST(ring_buf_init, test_fresh_state)
{
	zassert_true(rb_is_empty(), "Fresh buffer must be empty");
	zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
	zassert_ok(rb_push(99), "Push before reinit must succeed");
	zassert_ok(rb_init(4), "Reinitialization must succeed");
	zassert_true(rb_is_empty(), "Reinitialized buffer must be empty");
	zassert_equal(rb_count(), 0, "Reinitialization must discard the previous value");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 *
 * Single push/pop round-trip, FIFO order, full error path.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
	int value;

	zassert_ok(rb_push(42), "Push must succeed");
	zassert_ok(rb_pop(&value), "Pop must succeed");
	zassert_equal(value, 42, "Pop must return the pushed value");
	zassert_true(rb_is_empty(), "Buffer must be empty after the only value is popped");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
	int value;

	for (int expected = 1; expected <= 3; expected++) {
		zassert_ok(rb_push(expected), "Push %d must succeed", expected);
	}
	for (int expected = 1; expected <= 3; expected++) {
		zassert_ok(rb_pop(&value), "Pop %d must succeed", expected);
		zassert_equal(value, expected, "FIFO order must be preserved");
	}
	zassert_true(rb_is_empty(), "Buffer must be empty after all three pops");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
	for (int value = 1; value <= 4; value++) {
		zassert_ok(rb_push(value), "Push %d must succeed", value);
	}
	zassert_true(rb_is_full(), "Four values must fill the buffer");
	zassert_equal(rb_push(99), -ENOSPC, "Push past capacity must return -ENOSPC");
	zassert_equal(rb_count(), 4, "Rejected push must leave the count unchanged");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 *
 * Peek semantics and NULL-pointer boundary conditions.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
	int value = 0;

	zassert_ok(rb_push(7), "Push must succeed");
	zassert_ok(rb_peek(&value), "First peek must succeed");
	zassert_equal(value, 7, "First peek must return the oldest value");
	value = 0;
	zassert_ok(rb_peek(&value), "Second peek must succeed");
	zassert_equal(value, 7, "Second peek must return the same value");
	zassert_equal(rb_count(), 1, "Peeking must not consume the value");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
	zassert_equal(rb_pop(NULL), -EINVAL, "NULL output pointer must return -EINVAL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
	for (int value = 1; value <= 4; value++) {
		zassert_ok(rb_push(value), "Push %d must succeed", value);
	}
	zassert_true(rb_is_full(), "Buffer must be full after four pushes");
	zassert_equal(rb_count(), 4, "Full buffer must contain four values");
}
