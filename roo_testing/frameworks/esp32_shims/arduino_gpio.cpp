#include <array>
#include <memory>
#include <utility>

#include "FunctionalInterrupt.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal-matrix.h"
#include "esp32-hal-periman.h"
#include "roo_testing/microcontrollers/esp32/fake_esp32.h"

namespace {
// GPIO interrupts have no event source on the host. Retain the callable
// until it is replaced or detached, as the Arduino HAL does.
auto& PinCallbacks() {
  static std::array<std::unique_ptr<InterruptArgStructure>, SOC_GPIO_PIN_COUNT>
      callbacks;
  return callbacks;
}
}  // namespace

extern "C" {

void pinMode(uint8_t pin, uint8_t) {
  if (perimanPinIsValid(pin)) {
    perimanSetPinBus(pin, ESP32_BUS_TYPE_GPIO, nullptr, -1, -1);
  }
}

void digitalWrite(uint8_t pin, uint8_t value) {
  if (roo_testing::soc::IsOutputPin(pin)) {
    FakeEsp32().gpio.get(pin).digitalWrite(
        value ? roo_testing_transducers::kDigitalHigh
              : roo_testing_transducers::kDigitalLow);
  }
}

int digitalRead(uint8_t pin) {
  return roo_testing::soc::IsValidPin(pin) &&
         FakeEsp32().gpio.get(pin).isDigitalHigh();
}

void __attachInterruptFunctionalArg(uint8_t pin, void (*)(void*), void* arg,
                                    int, bool functional) {
  std::unique_ptr<InterruptArgStructure> callback(
      functional ? static_cast<InterruptArgStructure*>(arg) : nullptr);
  if (perimanPinIsValid(pin)) PinCallbacks()[pin] = std::move(callback);
}

void detachInterrupt(uint8_t pin) {
  if (perimanPinIsValid(pin)) PinCallbacks()[pin].reset();
}

void attachInterrupt(uint8_t pin, void (*)(void), int) { detachInterrupt(pin); }

void attachInterruptArg(uint8_t pin, void (*)(void*), void*, int) {
  detachInterrupt(pin);
}
void enableInterrupt(uint8_t) {}
void disableInterrupt(uint8_t) {}

int8_t digitalPinToTouchChannel(uint8_t pin) {
#if CONFIG_IDF_TARGET_ESP32
  static constexpr int8_t kTouchPins[] = {4, 0, 2, 15, 13, 12, 14, 27, 33, 32};
  for (int8_t channel = 0; channel < 10; ++channel) {
    if (kTouchPins[channel] == pin) return channel;
  }
#elif CONFIG_IDF_TARGET_ESP32S3
  if (pin >= 1 && pin <= 14) return pin;
#endif
  return -1;
}

int8_t digitalPinToAnalogChannel(uint8_t pin) {
  for (int unit = 0; unit < 2; ++unit) {
    for (int channel = 0; channel < 10; ++channel) {
      if (roo_testing::soc::kAdcPins[unit][channel] == pin)
        return unit * 10 + channel;
    }
  }
  return -1;
}

int8_t analogChannelToDigitalPin(uint8_t channel) {
  return channel < 20 ? roo_testing::soc::kAdcPins[channel / 10][channel % 10]
                      : -1;
}

void pinMatrixOutAttach(uint8_t pin, uint8_t function, bool invert_out,
                        bool invert_enable) {
  if (roo_testing::soc::IsValidPin(pin)) {
    FakeEsp32().out_matrix.assign(pin, function, invert_out, invert_enable);
  }
}

void pinMatrixOutDetach(uint8_t pin, bool invert_out, bool invert_enable) {
  if (roo_testing::soc::IsValidPin(pin)) {
    FakeEsp32().out_matrix.assign(pin, kMatrixDetachOutSig, invert_out,
                                  invert_enable);
  }
}

void pinMatrixInAttach(uint8_t pin, uint8_t signal, bool inverted) {
  FakeEsp32().in_matrix.assign(pin, signal, inverted);
}

void pinMatrixInDetach(uint8_t signal, bool high, bool inverted) {
  FakeEsp32().in_matrix.assign(
      high ? kMatrixDetachInHighPin : kMatrixDetachInLowPin, signal, inverted);
}

}  // extern "C"
