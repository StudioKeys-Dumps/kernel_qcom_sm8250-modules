// SPDX-License-Identifier: GPL-2.0-only

#include <linux/kernel.h>
#include <linux/module.h>

#include "cam_debug_util.h"
#include "camera_main.h"

struct camera_submodule {
	const char *name;
	int (*init)(void);
	void (*exit)(void);
};

static const struct camera_submodule camera_submodules[] = {
	{ "req_mgr", cam_req_mgr_init, cam_req_mgr_exit },
	{ "sync", cam_sync_init, cam_sync_exit },
	{ "smmu", cam_smmu_init_module, cam_smmu_exit_module },
	{ "cpas", cam_cpas_dev_init_module, cam_cpas_dev_exit_module },
	{ "cdm_intf", cam_cdm_intf_init_module, cam_cdm_intf_exit_module },
	{ "cdm_hw", cam_hw_cdm_init_module, cam_hw_cdm_exit_module },
	{ "csid", cam_ife_csid17x_init_module, cam_ife_csid17x_exit_module },
	{ "csid_lite", cam_ife_csid_lite_init_module,
		cam_ife_csid_lite_exit_module },
	{ "vfe", cam_vfe_init_module, cam_vfe_exit_module },
	{ "isp", cam_isp_dev_init_module, cam_isp_dev_exit_module },
	{ "res_mgr", cam_res_mgr_init, cam_res_mgr_exit },
	{ "cci", cam_cci_init_module, cam_cci_exit_module },
	{ "csiphy", cam_csiphy_init_module, cam_csiphy_exit_module },
	{ "actuator", cam_actuator_driver_init, cam_actuator_driver_exit },
	{ "sensor", cam_sensor_driver_init, cam_sensor_driver_exit },
	{ "eeprom", cam_eeprom_driver_init, cam_eeprom_driver_exit },
	{ "ois", cam_ois_driver_init, cam_ois_driver_exit },
	{ "flash", cam_flash_init_module, cam_flash_exit_module },
	{ "a5", cam_a5_init_module, cam_a5_exit_module },
	{ "ipe", cam_ipe_init_module, cam_ipe_exit_module },
	{ "bps", cam_bps_init_module, cam_bps_exit_module },
	{ "icp", cam_icp_init_module, cam_icp_exit_module },
	{ "jpeg_enc", cam_jpeg_enc_init_module, cam_jpeg_enc_exit_module },
	{ "jpeg_dma", cam_jpeg_dma_init_module, cam_jpeg_dma_exit_module },
	{ "jpeg", cam_jpeg_dev_init_module, cam_jpeg_dev_exit_module },
	{ "fd_hw", cam_fd_hw_init_module, cam_fd_hw_exit_module },
	{ "fd", cam_fd_dev_init_module, cam_fd_dev_exit_module },
	{ "lrme_hw", cam_lrme_hw_init_module, cam_lrme_hw_exit_module },
	{ "lrme", cam_lrme_dev_init_module, cam_lrme_dev_exit_module },
	{ "custom_hw", cam_custom_hw_sub_module_init,
		cam_custom_hw_sub_module_exit },
	{ "custom_csid", cam_custom_csid_driver_init,
		cam_custom_csid_driver_exit },
	{ "custom", cam_custom_dev_init_module, cam_custom_dev_exit_module },
};

static void camera_exit_submodules(int count)
{
	while (count--)
		camera_submodules[count].exit();
}

static int __init camera_init(void)
{
	int i, rc;

	for (i = 0; i < ARRAY_SIZE(camera_submodules); i++) {
		rc = camera_submodules[i].init();
		if (rc) {
			CAM_ERR(CAM_UTIL, "%s init failed: %d",
				camera_submodules[i].name, rc);
			goto err;
		}
	}

	rc = cam_req_mgr_late_init();
	if (rc) {
		CAM_ERR(CAM_UTIL, "subdev node creation failed: %d", rc);
		goto err;
	}

	rc = cam_cci_late_init();
	if (rc) {
		CAM_ERR(CAM_UTIL, "cci late init failed: %d", rc);
		goto err;
	}

	return 0;

err:
	camera_exit_submodules(i);
	return rc;
}

static void __exit camera_exit(void)
{
	camera_exit_submodules(ARRAY_SIZE(camera_submodules));
}

module_init(camera_init);
module_exit(camera_exit);
MODULE_DESCRIPTION("Spectra camera driver");
MODULE_LICENSE("GPL v2");
MODULE_IMPORT_NS("DMA_BUF");
