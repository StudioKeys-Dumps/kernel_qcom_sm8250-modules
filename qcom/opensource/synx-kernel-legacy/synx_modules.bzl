load(":module_mgr.bzl", "create_module_registry")

synx_modules = create_module_registry([":synx_headers"])

synx_modules.register(
    name = "msm_synx",
    srcs = [
        "synx.c",
        "synx_debugfs.c",
        "synx_util.c",
    ],
)
