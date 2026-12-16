load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "headers",
    hdrs = glob(["**/*.h"]),
    includes = ["."],
    visibility = ["//visibility:public"],
    deps = [
        "//roo_testing/frameworks/arduino-esp32/variants:target",
        "//roo_testing/frameworks/environment:arduino_esp32",
        "//roo_testing/frameworks/esp-idf:headers",
        "//roo_testing/microcontrollers/esp32:core",
    ],
)

# Portable sources come from current upstream. Translation units that directly
# access ESP32 registers are replaced by the host shim package.
cc_library(
    name = "esp32",
    srcs = [
        "BTAddress.cpp",
        "BTStatus.cpp",
        "ColorFormat.c",
        "FunctionalInterrupt.cpp",
        "HEXBuilder.cpp",
        "HardwareSerial.cpp",
        "IPAddress.cpp",
        "MacAddress.cpp",
        "Print.cpp",
        "Stream.cpp",
        "StreamString.cpp",
        "StringUtils.cpp",
        "WMath.cpp",
        "base64.cpp",
        "cbuf.cpp",
        "libb64/cdecode.c",
        "libb64/cencode.c",
        "wiring_pulse.c",
        "wiring_shift.c",
    ],
    linkstatic = 1,
    visibility = ["//visibility:public"],
    deps = [
        ":headers",
        ":string",
        "//roo_testing/frameworks/esp-idf",
        "//roo_testing/frameworks/esp32_shims:arduino",
        "//roo_testing/frameworks/esp32_shims:idf",
        "//roo_testing/microcontrollers/esp32",
    ],
)

cc_library(
    name = "arduino",
    visibility = ["//visibility:public"],
    deps = [
        ":esp32",
        "//roo_testing/frameworks/arduino-esp32/libraries/FS",
        "//roo_testing/frameworks/arduino-esp32/libraries/LittleFS",
        "//roo_testing/frameworks/arduino-esp32/libraries/Preferences",
        "//roo_testing/frameworks/arduino-esp32/libraries/SD",
        "//roo_testing/frameworks/arduino-esp32/libraries/SD_MMC",
        "//roo_testing/frameworks/arduino-esp32/libraries/SPI",
        "//roo_testing/frameworks/arduino-esp32/libraries/SPIFFS",
        "//roo_testing/frameworks/arduino-esp32/libraries/WiFi",
        "//roo_testing/frameworks/arduino-esp32/libraries/Wire",
    ],
)

alias(
    name = "main",
    actual = "//roo_testing/frameworks/arduino_support:main",
    visibility = ["//visibility:public"],
)

alias(
    name = "gtest_main",
    actual = "//roo_testing/frameworks/arduino_support:gtest_main",
    visibility = ["//visibility:public"],
)

# String is also used by Arduino HAL facades such as EspClass. Keeping its
# implementation below those facades in the dependency graph avoids archive
# ordering depending on which String methods a sketch happens to call.
cc_library(
    name = "string",
    srcs = [
        "WString.cpp",
        "stdlib_noniso.c",
    ],
    visibility = ["//visibility:public"],
    deps = [
        ":headers",
        "//roo_testing/frameworks/esp32_shims:arduino_logging",
        "//roo_testing/frameworks/esp32_shims:idf",
    ],
)
