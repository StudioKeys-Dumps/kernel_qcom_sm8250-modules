// SPDX-License-Identifier: GPL-2.0-only

#include <linux/compat.h>
#include <linux/time32.h>
#include <linux/uaccess.h>
#include <linux/videodev2.h>
#include "msm_v4l2_compat.h"
#include "msm_vidc.h"

struct msm_v4l2_plane32 {
	__u32 bytesused;
	__u32 length;
	union {
		__u32 mem_offset;
		compat_long_t userptr;
		__s32 fd;
	} m;
	__u32 data_offset;
	__u32 reserved[11];
};

struct msm_v4l2_buffer32 {
	__u32 index;
	__u32 type;
	__u32 bytesused;
	__u32 flags;
	__u32 field;
	struct {
		compat_s64 tv_sec;
		compat_s64 tv_usec;
	} timestamp;
	struct v4l2_timecode timecode;
	__u32 sequence;
	__u32 memory;
	union {
		__u32 offset;
		compat_long_t userptr;
		compat_caddr_t planes;
		__s32 fd;
	} m;
	__u32 length;
	__u32 reserved2;
	__s32 request_fd;
};

struct msm_v4l2_buffer32_time32 {
	__u32 index;
	__u32 type;
	__u32 bytesused;
	__u32 flags;
	__u32 field;
	struct old_timeval32 timestamp;
	struct v4l2_timecode timecode;
	__u32 sequence;
	__u32 memory;
	union {
		__u32 offset;
		compat_long_t userptr;
		compat_caddr_t planes;
		__s32 fd;
	} m;
	__u32 length;
	__u32 reserved2;
	__s32 request_fd;
};

#define MSM_VIDIOC_QBUF32 _IOWR('V', 15, struct msm_v4l2_buffer32)
#define MSM_VIDIOC_DQBUF32 _IOWR('V', 17, struct msm_v4l2_buffer32)
#define MSM_VIDIOC_QBUF32_TIME32 \
	_IOWR('V', 15, struct msm_v4l2_buffer32_time32)
#define MSM_VIDIOC_DQBUF32_TIME32 \
	_IOWR('V', 17, struct msm_v4l2_buffer32_time32)

static bool msm_v4l2_is_time32_cmd(unsigned int cmd)
{
	return cmd == MSM_VIDIOC_QBUF32_TIME32 ||
		cmd == MSM_VIDIOC_DQBUF32_TIME32;
}

static bool msm_v4l2_is_dqbuf_cmd(unsigned int cmd)
{
	return cmd == MSM_VIDIOC_DQBUF32 || cmd == MSM_VIDIOC_DQBUF32_TIME32;
}

bool msm_v4l2_is_compat_buf_ioctl(unsigned int cmd)
{
	return cmd == MSM_VIDIOC_QBUF32 || msm_v4l2_is_dqbuf_cmd(cmd) ||
		cmd == MSM_VIDIOC_QBUF32_TIME32;
}

static int msm_v4l2_get_buffer32(struct msm_v4l2_buffer32 *vb32,
		void __user *arg, bool time32)
{
	struct msm_v4l2_buffer32_time32 t32;

	if (!time32)
		return copy_from_user(vb32, arg, sizeof(*vb32)) ? -EFAULT : 0;

	if (copy_from_user(&t32, arg, sizeof(t32)))
		return -EFAULT;

	*vb32 = (struct msm_v4l2_buffer32) {
		.index = t32.index,
		.type = t32.type,
		.bytesused = t32.bytesused,
		.flags = t32.flags,
		.field = t32.field,
		.timestamp.tv_sec = t32.timestamp.tv_sec,
		.timestamp.tv_usec = t32.timestamp.tv_usec,
		.timecode = t32.timecode,
		.sequence = t32.sequence,
		.memory = t32.memory,
		.m.planes = t32.m.planes,
		.length = t32.length,
		.request_fd = t32.request_fd,
	};
	return 0;
}

static int msm_v4l2_put_buffer32(const struct msm_v4l2_buffer32 *vb32,
		void __user *arg, bool time32)
{
	struct msm_v4l2_buffer32_time32 t32;

	if (!time32)
		return copy_to_user(arg, vb32, sizeof(*vb32)) ? -EFAULT : 0;

	t32 = (struct msm_v4l2_buffer32_time32) {
		.index = vb32->index,
		.type = vb32->type,
		.bytesused = vb32->bytesused,
		.flags = vb32->flags,
		.field = vb32->field,
		.timestamp.tv_sec = vb32->timestamp.tv_sec,
		.timestamp.tv_usec = vb32->timestamp.tv_usec,
		.timecode = vb32->timecode,
		.sequence = vb32->sequence,
		.memory = vb32->memory,
		.m.planes = vb32->m.planes,
		.length = vb32->length,
		.request_fd = vb32->request_fd,
	};
	return copy_to_user(arg, &t32, sizeof(t32)) ? -EFAULT : 0;
}

static int msm_v4l2_get_planes32(struct v4l2_plane *planes,
		const struct msm_v4l2_buffer32 *vb32)
{
	struct msm_v4l2_plane32 __user *uplanes = compat_ptr(vb32->m.planes);
	struct msm_v4l2_plane32 p32;
	u32 i;

	for (i = 0; i < vb32->length; i++) {
		if (copy_from_user(&p32, &uplanes[i], sizeof(p32)))
			return -EFAULT;

		planes[i] = (struct v4l2_plane) {
			.bytesused = p32.bytesused,
			.length = p32.length,
			.data_offset = p32.data_offset,
		};
		switch (vb32->memory) {
		case V4L2_MEMORY_USERPTR:
			planes[i].m.userptr =
				(unsigned long)compat_ptr(p32.m.userptr);
			break;
		case V4L2_MEMORY_DMABUF:
			planes[i].m.fd = p32.m.fd;
			break;
		default:
			planes[i].m.mem_offset = p32.m.mem_offset;
			break;
		}
		memcpy(planes[i].reserved, p32.reserved,
			sizeof(planes[i].reserved));
	}
	return 0;
}

static int msm_v4l2_put_planes32(const struct v4l2_plane *planes,
		const struct msm_v4l2_buffer32 *vb32)
{
	struct msm_v4l2_plane32 __user *uplanes = compat_ptr(vb32->m.planes);
	struct msm_v4l2_plane32 p32;
	u32 i;

	for (i = 0; i < vb32->length; i++) {
		p32 = (struct msm_v4l2_plane32) {
			.bytesused = planes[i].bytesused,
			.length = planes[i].length,
			.data_offset = planes[i].data_offset,
		};
		switch (vb32->memory) {
		case V4L2_MEMORY_USERPTR:
			p32.m.userptr = (uintptr_t)planes[i].m.userptr;
			break;
		case V4L2_MEMORY_DMABUF:
			p32.m.fd = planes[i].m.fd;
			break;
		default:
			p32.m.mem_offset = planes[i].m.mem_offset;
			break;
		}
		memcpy(p32.reserved, planes[i].reserved, sizeof(p32.reserved));

		if (copy_to_user(&uplanes[i], &p32, sizeof(p32)))
			return -EFAULT;
	}
	return 0;
}

static void msm_v4l2_buffer_from32(struct v4l2_buffer *vb,
		const struct msm_v4l2_buffer32 *vb32, struct v4l2_plane *planes)
{
	*vb = (struct v4l2_buffer) {
		.index = vb32->index,
		.type = vb32->type,
		.bytesused = vb32->bytesused,
		.flags = vb32->flags,
		.field = vb32->field,
		.timestamp.tv_sec = vb32->timestamp.tv_sec,
		.timestamp.tv_usec = vb32->timestamp.tv_usec,
		.timecode = vb32->timecode,
		.sequence = vb32->sequence,
		.memory = vb32->memory,
		.m.planes = planes,
		.length = vb32->length,
		.request_fd = vb32->request_fd,
	};
}

static void msm_v4l2_buffer_to32(struct msm_v4l2_buffer32 *vb32,
		const struct v4l2_buffer *vb)
{
	vb32->index = vb->index;
	vb32->bytesused = vb->bytesused;
	vb32->flags = vb->flags;
	vb32->field = vb->field;
	vb32->timestamp.tv_sec = vb->timestamp.tv_sec;
	vb32->timestamp.tv_usec = vb->timestamp.tv_usec;
	vb32->timecode = vb->timecode;
	vb32->sequence = vb->sequence;
	vb32->length = vb->length;
	vb32->request_fd = vb->request_fd;
}

long msm_v4l2_compat_buf_ioctl(struct msm_vidc_inst *inst, unsigned int cmd,
		void __user *arg)
{
	struct v4l2_plane planes[VIDEO_MAX_PLANES];
	struct msm_v4l2_buffer32 vb32;
	struct v4l2_buffer vb;
	bool time32 = msm_v4l2_is_time32_cmd(cmd);
	int rc;

	rc = msm_v4l2_get_buffer32(&vb32, arg, time32);
	if (rc)
		return rc;

	if (!V4L2_TYPE_IS_MULTIPLANAR(vb32.type) ||
			vb32.length > VIDEO_MAX_PLANES)
		return -EINVAL;

	rc = msm_v4l2_get_planes32(planes, &vb32);
	if (rc)
		return rc;

	msm_v4l2_buffer_from32(&vb, &vb32, planes);
	rc = msm_v4l2_is_dqbuf_cmd(cmd) ? msm_vidc_dqbuf(inst, &vb) :
		msm_vidc_qbuf(inst, &vb);
	if (rc)
		return rc;

	msm_v4l2_buffer_to32(&vb32, &vb);
	rc = msm_v4l2_put_planes32(planes, &vb32);
	if (rc)
		return rc;

	return msm_v4l2_put_buffer32(&vb32, arg, time32);
}
