#include <memory>
#include <type_traits>

#include "Arduino.h"
#include "BTAddress.h"
#include "BTStatus.h"
#include "FunctionalInterrupt.h"
#include "SD_MMC.h"
#include "esp32-hal-bt.h"
#include "esp32-hal-periman.h"
#include "esp32-hal-uart.h"
#include "gtest/gtest.h"

namespace {

// Verifies both changed HAL signatures and runtime version reporting.
TEST(ArduinoCoreApi, ReportsCoreAndChipVersions) {
  static_assert(std::is_same_v<decltype(analogReadMilliVolts(0)), int32_t>);
  EXPECT_EQ(analogReadMilliVolts(255), 0);
  EXPECT_NE(getSupportedCpuFrequencyMhz(), nullptr);
  EXPECT_STREQ(ESP.getCoreVersion(), "4.0.0");
  EXPECT_STREQ(ESP.getSdkVersion(), "v6.0.2");
}

// Verifies boot registration leaves occupied pins alone and never clears a new
// owner.
TEST(ArduinoCoreApi, RegistersOnlyAvailableConsolePads) {
  pinMode(4, OUTPUT);
  uartRegisterConsolePins(4, 5);
  EXPECT_EQ(perimanGetPinBusType(4), ESP32_BUS_TYPE_GPIO);
  EXPECT_EQ(perimanGetPinBusType(5), ESP32_BUS_TYPE_UART_TX);
  pinMode(5, OUTPUT);
  uartEnd(0);
  EXPECT_EQ(perimanGetPinBusType(5), ESP32_BUS_TYPE_GPIO);
  perimanClearPinBus(4);
  perimanClearPinBus(5);
}

// Verifies the two functional overloads retain captures until replacement,
// detach, or timer destruction. Hardware interrupt delivery is unsupported.
TEST(ArduinoCoreApi, ReleasesFunctionalInterruptCaptures) {
  const std::shared_ptr<int> token = std::make_shared<int>(0);
  attachInterrupt(4, [token] { ++*token; }, RISING);
  EXPECT_EQ(token.use_count(), 2);
  detachInterrupt(4);
  EXPECT_EQ(token.use_count(), 1);
  hw_timer_t* timer = timerBegin(1000000);
  ASSERT_NE(timer, nullptr);
  timerAttachInterrupt(timer, [token] { ++*token; });
  EXPECT_EQ(token.use_count(), 2);
  timerAttachInterruptArg(timer, [](void*) {}, nullptr);
  EXPECT_EQ(token.use_count(), 1);
  timerAttachInterrupt(timer, [token] { ++*token; });
  timerDetachInterrupt(timer);
  EXPECT_EQ(token.use_count(), 1);
  timerAttachInterrupt(timer, [token] { ++*token; });
  timerEnd(timer);
  EXPECT_EQ(token.use_count(), 1);
}

// Verifies the portable Bluetooth types and controller bookkeeping without a
// radio.
TEST(ArduinoCoreApi, BluetoothCoreTypes) {
  const BTAddress address("01:23:45:67:89:ab");
  EXPECT_STREQ(address.toString(true).c_str(), "01:23:45:67:89:AB");
  EXPECT_STREQ(BTStatus().toString(), "OK");
  ASSERT_TRUE(btStartMode(BT_MODE_BLE));
  EXPECT_EQ(btGetMode(), BT_MODE_BLE);
  ASSERT_TRUE(btStop());
  EXPECT_EQ(btGetMode(), BT_MODE_DEFAULT);
  ASSERT_TRUE(btBluedroidHostAcquire());
  EXPECT_EQ(btBluedroidHostRelease(), BT_HOST_STOPPED);
  btBluedroidHostFinalize();
}

#ifdef SOC_SDMMC_HOST_SUPPORTED
// Verifies a host directory never advertises physical card capabilities.
TEST(ArduinoCoreApi, HostMountHasNoCardClock) {
  ASSERT_TRUE(SD_MMC.begin());
  EXPECT_EQ(SD_MMC.cardClockKHz(), 0);
  EXPECT_FALSE(SD_MMC.cardIsDDR());
  EXPECT_FALSE(SD_MMC.cardIsUHS1());
  SD_MMC.end();
}
#endif

}  // namespace
