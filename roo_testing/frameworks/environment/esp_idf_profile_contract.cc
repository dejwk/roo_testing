// Compile guard for the ESP-IDF layer. SoC identity is validated independently
// by //roo_testing/soc so a future IDF profile can select another supported
// SoC.

#include "roo_testing/frameworks/esp-idf/components/esp_common/include/esp_idf_version.h"

#ifndef ESP_PLATFORM
#error "The selected ESP-IDF platform requires the roo_testing compiler profile"
#endif
#if ESP_PLATFORM != 1
#error "ESP_PLATFORM has an unsupported value"
#endif
#ifndef IDF_VER
#error "The selected ESP32 platform must supply IDF_VER"
#endif

namespace {

constexpr bool StringEquals(const char* lhs, const char* rhs) {
  while (*lhs != '\0' && *lhs == *rhs) {
    ++lhs;
    ++rhs;
  }
  return *lhs == *rhs;
}

#define ROO_STRINGIFY_VALUE(x) #x
#define ROO_STRINGIFY(x) ROO_STRINGIFY_VALUE(x)

constexpr char kExpectedVersion[] =
    "v" ROO_STRINGIFY(ESP_IDF_VERSION_MAJOR) "." ROO_STRINGIFY(
        ESP_IDF_VERSION_MINOR) "." ROO_STRINGIFY(ESP_IDF_VERSION_PATCH);
static_assert(StringEquals(IDF_VER, kExpectedVersion),
              "IDF_VER does not match the imported ESP-IDF sources");

}  // namespace

int roo_testing_esp_idf_profile_contract() { return 0; }
