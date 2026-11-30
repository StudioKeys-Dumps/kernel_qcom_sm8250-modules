load(":securemsm_kernel.bzl", "define_target_variant_modules")

def define_kona():
    modules = [
        "smcinvoke_dlkm",
        "tz_log_dlkm",
        "qseecom_dlkm",
        "hdcp_qseecom_dlkm",
        "qce50_dlkm",
        "qcedev-mod_dlkm",
        "qrng_dlkm",
        "qcrypto-msm_dlkm",
        "tmecom-intf_dlkm",
    ]
    extra_options = [
        "CONFIG_QCOM_SMCINVOKE",
        "CONFIG_QSEECOM_COMPAT",
        "CONFIG_QCOM_SI_CORE",
    ]
    for variant in ["consolidate", "perf"]:
        define_target_variant_modules("kona", variant, modules, extra_options)
