load(":module_mgr.bzl", "define_target_modules")
load(":video_modules.bzl", "video_modules")

def define_kona():
    define_target_modules(
        target = "kona",
        variants = ["consolidate", "perf"],
        registry = video_modules,
        modules = [
            "msm-vidc",
        ],
    )
