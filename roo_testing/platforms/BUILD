load("@roo_testing_idf_version//:version.bzl", "IDF_VER")

package(default_visibility = ["//visibility:public"])

constraint_setting(name = "emulation_environment")

constraint_value(
    name = "roo_testing",
    constraint_setting = ":emulation_environment",
)

constraint_setting(name = "idf_capability")

constraint_value(
    name = "esp_idf",
    constraint_setting = ":idf_capability",
)

constraint_setting(name = "framework_frontend")

constraint_value(
    name = "idf",
    constraint_setting = ":framework_frontend",
)

constraint_value(
    name = "arduino",
    constraint_setting = ":framework_frontend",
)

# Application runtime is independent of framework frontend and SoC.
constraint_setting(name = "runtime")

constraint_value(
    name = "bare_metal",
    constraint_setting = ":runtime",
)

constraint_value(
    name = "freertos",
    constraint_setting = ":runtime",
)

config_setting(
    name = "is_bare_metal",
    constraint_values = [":bare_metal"],
)

config_setting(
    name = "is_freertos",
    constraint_values = [":freertos"],
)

constraint_setting(name = "soc")

constraint_value(
    name = "esp32",
    constraint_setting = ":soc",
)

# The emulator is host-native: @platforms//host:host supplies the detected
# Linux CPU/OS constraints while these values describe the emulated software
# environment and SoC. Preserve --copt and --per_file_copt from client profiles.
# Language options follow --copt, so clear the old vendored IDF_VER before
# defining the version of the active module, even with -Werror.
_IDF_FLAGS = [
    "--conlyopt=-UIDF_VER",
    '--conlyopt=-DIDF_VER="%s"' % IDF_VER,
    "--cxxopt=-UIDF_VER",
    '--cxxopt=-DIDF_VER="%s"' % IDF_VER,
]

platform(
    name = "arduino_esp32",
    constraint_values = [
        ":arduino",
        ":esp32",
        ":esp_idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

platform(
    name = "idf_esp32",
    constraint_values = [
        ":esp32",
        ":esp_idf",
        ":idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_roo_testing",
    constraint_values = [":roo_testing"],
)

config_setting(
    name = "is_esp_idf",
    constraint_values = [":esp_idf"],
)

config_setting(
    name = "is_idf",
    constraint_values = [":idf"],
)

config_setting(
    name = "is_arduino",
    constraint_values = [":arduino"],
)

config_setting(
    name = "is_esp32",
    constraint_values = [":esp32"],
)

config_setting(
    name = "is_arduino_esp32",
    constraint_values = [
        ":arduino",
        ":esp32",
        ":esp_idf",
        ":roo_testing",
    ],
)

config_setting(
    name = "is_idf_esp32",
    constraint_values = [
        ":esp32",
        ":esp_idf",
        ":idf",
        ":roo_testing",
    ],
)

constraint_value(
    name = "esp32s3",
    constraint_setting = ":soc",
)

platform(
    name = "arduino_esp32s3",
    constraint_values = [
        ":arduino",
        ":esp32s3",
        ":esp_idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

platform(
    name = "idf_esp32s3",
    constraint_values = [
        ":esp32s3",
        ":esp_idf",
        ":idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_esp32s3",
    constraint_values = [":esp32s3"],
)

config_setting(
    name = "is_arduino_esp32s3",
    constraint_values = [
        ":arduino",
        ":esp32s3",
        ":esp_idf",
        ":roo_testing",
    ],
)

config_setting(
    name = "is_idf_esp32s3",
    constraint_values = [
        ":esp32s3",
        ":esp_idf",
        ":idf",
        ":roo_testing",
    ],
)

constraint_value(
    name = "esp32c3",
    constraint_setting = ":soc",
)

platform(
    name = "arduino_esp32c3",
    constraint_values = [
        ":arduino",
        ":esp32c3",
        ":esp_idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

platform(
    name = "idf_esp32c3",
    constraint_values = [
        ":esp32c3",
        ":esp_idf",
        ":idf",
        ":freertos",
        ":roo_testing",
    ],
    flags = _IDF_FLAGS,
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_esp32c3",
    constraint_values = [":esp32c3"],
)

config_setting(
    name = "is_arduino_esp32c3",
    constraint_values = [
        ":arduino",
        ":esp32c3",
        ":esp_idf",
        ":roo_testing",
    ],
)

config_setting(
    name = "is_idf_esp32c3",
    constraint_values = [
        ":esp32c3",
        ":esp_idf",
        ":idf",
        ":roo_testing",
    ],
)

constraint_setting(name = "pico_sdk_capability")

constraint_value(
    name = "pico_sdk",
    constraint_setting = ":pico_sdk_capability",
)

constraint_value(
    name = "pico",
    constraint_setting = ":framework_frontend",
)

constraint_value(
    name = "rp2040",
    constraint_setting = ":soc",
)

platform(
    name = "pico_rp2040",
    constraint_values = [
        ":bare_metal",
        ":pico",
        ":pico_sdk",
        ":roo_testing",
        ":rp2040",
    ],
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_pico",
    constraint_values = [":pico"],
)

config_setting(
    name = "is_pico_sdk",
    constraint_values = [":pico_sdk"],
)

config_setting(
    name = "is_rp2040",
    constraint_values = [":rp2040"],
)

platform(
    name = "arduino_rp2040",
    constraint_values = [
        ":bare_metal",
        ":arduino",
        ":pico_sdk",
        ":roo_testing",
        ":rp2040",
    ],
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_arduino_rp2040",
    constraint_values = [
        ":arduino",
        ":pico_sdk",
        ":rp2040",
    ],
)

platform(
    name = "arduino_rp2040_freertos",
    constraint_values = [
        ":arduino",
        ":freertos",
        ":pico_sdk",
        ":roo_testing",
        ":rp2040",
    ],
    parents = ["@platforms//host:host"],
)

config_setting(
    name = "is_arduino_rp2040_freertos",
    constraint_values = [
        ":arduino",
        ":freertos",
        ":pico_sdk",
        ":rp2040",
    ],
)
