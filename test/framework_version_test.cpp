#include "diskio_sdmmc.h"
#include "esp_arduino_version.h"
#include "esp_idf_version.h"
#include "gtest/gtest.h"

static_assert(ESP_ARDUINO_VERSION_MAJOR == 4);
static_assert(ESP_ARDUINO_VERSION_MINOR == 0);
static_assert(ESP_ARDUINO_VERSION_PATCH == 0);
static_assert(ESP_IDF_VERSION_MAJOR == 6);
static_assert(ESP_IDF_VERSION_MINOR == 1);
static_assert(ESP_IDF_VERSION_PATCH == 1);

// Verifies the selected platform and runtime agree with the pinned SDK.
TEST(FrameworkVersionTest, UsesPinnedCompatiblePair) {
  EXPECT_STREQ(IDF_VER, "v6.1.1");
  EXPECT_STREQ(esp_get_idf_version(), IDF_VER);
  EXPECT_STREQ(ESP_ARDUINO_VERSION_STR, "4.0.0");
  EXPECT_EQ(ESP_IDF_VERSION, ESP_IDF_VERSION_VAL(6, 1, 1));
}
