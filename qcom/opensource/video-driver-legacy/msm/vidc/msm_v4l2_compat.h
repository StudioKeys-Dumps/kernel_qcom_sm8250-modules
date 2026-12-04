/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _MSM_V4L2_COMPAT_H_
#define _MSM_V4L2_COMPAT_H_

#include <linux/types.h>

struct msm_vidc_inst;

bool msm_v4l2_is_compat_buf_ioctl(unsigned int cmd);
long msm_v4l2_compat_buf_ioctl(struct msm_vidc_inst *inst, unsigned int cmd,
		void __user *arg);

#endif
