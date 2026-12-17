"""Read the ESP-IDF release before loading the target platforms."""

def _idf_version_impl(ctx):
    # The upstream header is also the source of the numeric ESP_IDF_VERSION.
    components = ["ESP_IDF_VERSION_" + part for part in ["MAJOR", "MINOR", "PATCH"]]
    values = {}
    for line in ctx.read(ctx.attr.header).splitlines():
        fields = [s for s in line.replace("\t", " ").split(" ") if s]
        if len(fields) >= 3 and fields[0] == "#define" and fields[1] in components:
            values[fields[1]] = str(int(fields[2]))
    for component in components:
        if component not in values:
            fail("Missing %s in %s" % (component, ctx.attr.header))

    version = "v" + ".".join([values[part] for part in components])
    ctx.file("BUILD.bazel", "")
    ctx.file("version.bzl", "IDF_VER = %s\n" % repr(version))

idf_version = repository_rule(
    implementation = _idf_version_impl,
    attrs = {"header": attr.label(mandatory = True)},
)
