/* SPDX-License-Identifier: Apache-2.0 */

#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int course_board_init(void)
{
	printk("Board Initialized\n");
	return 0;
}

SYS_INIT(course_board_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);