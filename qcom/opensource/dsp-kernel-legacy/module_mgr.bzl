load(":repo_paths.bzl", "soc_label")
load("//build/kernel/kleaf:kernel.bzl", "ddk_module", "kernel_module_group")
load("@rules_pkg//pkg:install.bzl", "pkg_install")
load("@rules_pkg//pkg:mappings.bzl", "pkg_files", "strip_prefix")

def _get_enabled_module_objs(registry, modules):
    undefined_modules = [name for name in modules if not registry.get(name)]

    if undefined_modules:
        fail("FAILED. Tried to enable the following undefined modules: \n{}".format("\n".join(undefined_modules)))

    return [registry.get(name) for name in modules]

def _get_module_srcs(module):
    module_path = "{}/".format(module.path) if module.path else ""
    return ["{}{}".format(module_path, src) for src in module.srcs]

def _get_module_defines(module):
    return [define.replace("%p", native.package_name()) for define in module.defines]

def _define_target_modules(target, variant, registry, modules, config_options = []):
    kernel_build = "{}_{}".format(target, variant)
    rule_prefix = kernel_build
    dep_formatter = lambda s: s.replace("%t", target) \
        .replace("%v", variant) \
        .replace("%b", kernel_build)
    enabled_modules = _get_enabled_module_objs(registry, modules)
    headers = [
        soc_label("all_headers"),
        soc_label("{}/drivers/dma-buf/heaps/qcom_dma_heaps".format(kernel_build)),
        soc_label("{}/drivers/firmware/qcom/qcom-scm".format(kernel_build)),
        soc_label("{}/drivers/iommu/msm_dma_iommu_mapping".format(kernel_build)),
        soc_label("{}/drivers/iommu/qcom_iommu_util".format(kernel_build)),
        soc_label("{}/drivers/remoteproc/rproc_qcom_common".format(kernel_build)),
        soc_label("{}/drivers/rpmsg/qcom_glink".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/mem_buf/mem_buf_dev".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/minidump".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/pdr_interface".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/qcom_ramdump".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/secure_buffer".format(kernel_build)),
        soc_label("{}/drivers/soc/qcom/socinfo".format(kernel_build)),
        soc_label("{}/kernel/trace/qcom_ipc_logging".format(kernel_build)),
    ] + registry.hdrs
    kernel_build_label = soc_label("{}_base_kernel".format(kernel_build))

    submodule_rules = []
    for module in enabled_modules:
        rule_name = "{}_{}".format(rule_prefix, module.name)

        ddk_module(
            name = rule_name,
            kernel_build = kernel_build_label,
            srcs = _get_module_srcs(module),
            out = "{}.ko".format(module.name),
            deps = headers + [dep_formatter(dep) for dep in module.deps],
            local_defines = config_options + _get_module_defines(module),
            copts = ["-Wno-missing-prototypes"],
        )

        submodule_rules.append(rule_name)

    kernel_module_group(
        name = "{}_modules".format(rule_prefix),
        srcs = submodule_rules,
    )

    pkg_files(
        name = rule_prefix + "_dist_files",
        srcs = submodule_rules,
        visibility = ["//visibility:private"],
        strip_prefix = strip_prefix.files_only(),
    )

    pkg_install(
        name = "{}_modules_dist".format(rule_prefix),
        srcs = [":{}_dist_files".format(rule_prefix)],
        destdir = "out/target/product/{}/dlkm/lib/modules/".format(target),
    )

def create_module_registry(hdrs = []):
    module_map = {}

    def register(name, path = None, srcs = [], deps = [], defines = []):
        module_map[name] = struct(
            name = name,
            path = path,
            srcs = srcs,
            deps = deps,
            defines = defines,
        )

    return struct(
        module_map = module_map,
        hdrs = hdrs,
        register = register,
        get = module_map.get,
    )

def define_target_modules(target, variants, registry, modules, config_options = []):
    for variant in variants:
        _define_target_modules(
            target = target,
            variant = variant,
            registry = registry,
            modules = modules,
            config_options = config_options,
        )
