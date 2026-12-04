load(":module_mgr.bzl", "define_target_modules")
load(":cvp_modules.bzl", "cvp_modules")

def define_kona():
    define_target_modules(
        target = "kona",
        variants = ["consolidate", "perf"],
        registry = cvp_modules,
        modules = [
            "msm-cvp",
        ],
        config_options = [
            "CONFIG_MSM_CVP_V4L2",
        ],
    )
