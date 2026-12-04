load(":module_mgr.bzl", "create_module_registry")

VIDC_PATH = "msm/vidc"

video_modules = create_module_registry([":video_headers"])

video_modules.register(
    name = "msm-vidc",
    path = VIDC_PATH,
    srcs = [
        "msm_v4l2_vidc.c",
        "msm_v4l2_private.c",
        "msm_v4l2_compat.c",
        "msm_vidc_platform.c",
        "msm_vidc_common.c",
        "msm_vidc.c",
        "msm_vdec.c",
        "msm_venc.c",
        "msm_cvp_internal.c",
        "msm_smem.c",
        "msm_vidc_debug.c",
        "msm_vidc_res_parse.c",
        "hfi_common.c",
        "hfi_ar50.c",
        "hfi_ar50_lt.c",
        "hfi_iris1.c",
        "hfi_iris2.c",
        "hfi_response_handler.c",
        "hfi_packetization.c",
        "vidc_hfi.c",
        "msm_vidc_clocks.c",
        "msm_vidc_bus_ar50lite.c",
        "msm_vidc_bus_iris1.c",
        "msm_vidc_bus_iris2.c",
        "msm_vidc_buffer_calculations.c",
    ],
)
