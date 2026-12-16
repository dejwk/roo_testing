#include "diskio_sdmmc.h"
#include "esp_arduino_version.h"
#include "esp_idf_version.h"
#include "gtest/gtest.h"

static_assert(ESP_ARDUINO_VERSION_MAJOR == 4);
static_assert(ESP_ARDUINO_VERSION_MINOR == 0);
static_assert(ESP_ARDUINO_VERSION_PATCH == 0);
static_assert(ESP_IDF_VERSION_MAJOR == 6);
static_assert(ESP_IDF_VERSION_MINOR == 0);
static_assert(ESP_IDF_VERSION_PATCH == 2);

TEST(FrameworkVersionTest, UsesPinnedCompatiblePair) {
  EXPECT_STREQ(esp_get_idf_version(), "v6.0.2");
  EXPECT_STREQ(ESP_ARDUINO_VERSION_STR, "4.0.0");
  EXPECT_EQ(ESP_IDF_VERSION, ESP_IDF_VERSION_VAL(6, 0, 2));
}
