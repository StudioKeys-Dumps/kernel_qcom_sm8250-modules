load(":module_mgr.bzl", "define_target_modules")
load(":synx_modules.bzl", "synx_modules")

def define_kona():
    define_target_modules(
        target = "kona",
        variants = ["consolidate", "perf"],
        registry = synx_modules,
        modules = [
            "msm_synx",
        ],
    )
