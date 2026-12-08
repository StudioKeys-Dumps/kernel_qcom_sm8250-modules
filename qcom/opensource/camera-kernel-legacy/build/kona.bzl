load(":module_mgr.bzl", "define_target_modules")
load(":camera_modules.bzl", "camera_modules")

def define_kona():
    define_target_modules(
        target = "kona",
        variants = ["consolidate", "perf"],
        registry = camera_modules,
        modules = [
            "camera",
        ],
        config_options = [
            "CONFIG_MSM_GLOBAL_SYNX",
            "CONFIG_SPECTRA_XIAOMI_UAPI",
        ],
    )
