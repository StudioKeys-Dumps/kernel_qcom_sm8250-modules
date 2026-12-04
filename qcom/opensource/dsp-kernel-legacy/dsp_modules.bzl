load(":module_mgr.bzl", "create_module_registry")

DSP_PATH = "dsp"

dsp_modules = create_module_registry([":dsp_headers"])

dsp_modules.register(
    name = "frpc-adsprpc",
    path = DSP_PATH,
    srcs = [
        "adsprpc.c",
        "adsprpc_compat.c",
        "adsprpc_rpmsg.c",
    ],
    defines = [
        "DSP_TRACE_INCLUDE_PATH=../../../%p/{}".format(DSP_PATH),
    ],
)
