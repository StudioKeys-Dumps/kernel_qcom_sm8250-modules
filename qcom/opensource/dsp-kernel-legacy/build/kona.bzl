load(":dsp_modules.bzl", "dsp_modules")
load(":module_mgr.bzl", "define_target_modules")

def define_kona():
    define_target_modules(
        target = "kona",
        variants = ["consolidate", "perf"],
        registry = dsp_modules,
        modules = [
            "frpc-adsprpc",
        ],
    )
