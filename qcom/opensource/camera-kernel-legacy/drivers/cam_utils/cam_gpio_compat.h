/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _CAM_GPIO_COMPAT_H_
#define _CAM_GPIO_COMPAT_H_

#include <linux/gpio.h>
#include <linux/version.h>

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
struct gpio {
	unsigned int gpio;
	unsigned long flags;
	const char *label;
};
#endif

#endif /* _CAM_GPIO_COMPAT_H_ */
