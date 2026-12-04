load(":module_mgr.bzl", "create_module_registry")
load(":repo_paths.bzl", "modules_label")

cvp_modules = create_module_registry([":cvp_headers"])

cvp_modules.register(
    name = "msm-cvp",
    srcs = [
        "cvp_core_hfi.c",
        "cvp_hfi.c",
        "hfi_packetization.c",
        "hfi_response_handler.c",
        "msm_cvp.c",
        "msm_cvp_clocks.c",
        "msm_cvp_common.c",
        "msm_cvp_core.c",
        "msm_cvp_debug.c",
        "msm_cvp_dsp.c",
        "msm_cvp_platform.c",
        "msm_cvp_res_parse.c",
        "msm_smem.c",
        "msm_v4l2_cvp.c",
        "msm_v4l2_private.c",
    ],
    deps = [
        modules_label("qcom/opensource/synx-kernel-legacy:%b_msm_synx"),
        modules_label("qcom/opensource/synx-kernel-legacy:synx_api_headers"),
        modules_label("qcom/opensource/synx-kernel-legacy:uapi_headers"),
        modules_label("qcom/opensource/video-driver-legacy:uapi_headers"),
    ],
)
