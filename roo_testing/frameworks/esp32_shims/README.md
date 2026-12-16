# ESP32 host shims

This package is the stable host-emulation boundary between roo_testing and the
Copybara-managed ESP-IDF/Arduino-ESP32 source trees.  Code in this directory is
owned by roo_testing and must not be copied into either upstream tree.  A
framework refresh may change the declarations included here, but must not
silently replace these implementations.

The package deliberately models observable library behaviour, not the ESP32
CPU or peripherals.  Unsupported hardware operations return success, a safe
default, or `ESP_ERR_NOT_SUPPORTED` as documented below.  Interrupt routing is
a no-op.

## Migrated customisations

The implementation was reconstructed from the custom sources and modified
framework files in the former `esp-idf-v4.4.1` and `arduino-esp32-2.0.4`
trees, then adjusted to ESP-IDF 6.1.1 / Arduino-ESP32 4.0.0 declarations.

| Area | Preserved host behaviour | Historical source |
| --- | --- | --- |
| Time/core | `esp_timer_get_time()` and Arduino delays use the roo_testing clock; watchdog and hardware-init calls are harmless | `tools/sdk/esp32/src/hal.cpp`, Arduino `esp32-hal-misc.c`, `esp32-hal-time.c` |
| Random/heap/log/ROM | Linux randomness and allocation, stdout/stderr logging, ROM printf/delay/interrupt stubs | IDF `esp_hw_support/hw_random.cpp`, `esp_rom/*.cpp`, Arduino `ets.cpp` |
| GPIO/matrix | Digital levels and signal-matrix routes use `FakeEsp32` | IDF `hal/esp32/gpio.cpp`, `esp_rom/gpio.cpp`, modified Arduino GPIO HAL |
| I2C/SPI/UART | Transfers are forwarded to the matching `FakeEsp32` bus | IDF `hal/esp32/i2c.cpp`, modified Arduino I2C/SPI HAL, `tools/sdk/esp32/src/uart.cpp` |
| NVS | IDF NVS handles and values use the existing fake persistent storage | `fake_esp32_nvs.cpp`, old NVS BUILD wiring |
| OTA/partitions | OTA writes and partition operations are accepted/no-op; queries return no real flash partitions | `tools/sdk/esp32/src/esp_ota.cpp`, `esp_partition.cpp` |
| Events | The upstream ESP-IDF event component runs on the pthread-backed FreeRTOS Linux port, preserving queued delivery, payload ownership, timeouts, and dedicated-task loops | ESP-IDF `esp_event` component |
| Wi-Fi/netif/DNS | Scan/connect events use the fake Wi-Fi environment; sockets remain native Linux sockets; unsupported radio/AP controls are safe no-ops | IDF `esp_wifi/esp_wifi.cpp` and modified Arduino WiFi sources |
| ESP-NOW | Callbacks and payloads are forwarded to the fake ESP-NOW bus | IDF `esp_wifi/esp_now.cpp` |
| Arduino runtime | Modern `EspClass` dependencies and Arduino HAL entry points are backed by the same services above | modified Arduino core/HAL sources |
| ESP-IDF LEDC | Configured timers and channels publish immutable PWM voltage signals to `FakeEsp32` GPIO; duty changes remain pending until `ledc_update_duty()` | host shim |

## LEDC phases 1-5

The ESP-IDF LEDC shim models steady PWM output only.  A configured channel
publishes a square signal using its timer frequency, shared timer origin,
committed duty, hpoint, and inversion.  Timer or channel reconfiguration
republishes affected outputs; moving or deconfiguring a channel drives its old
pin low.  ESP-IDF fades are installed through the emulated LEDC interrupt:
the fade engine publishes a continuous duty envelope, commits its endpoint
before raising the completion interrupt, and invokes registered fade callbacks
from ISR context. `LEDC_FADE_NO_WAIT` returns after publication; a
`LEDC_FADE_WAIT_DONE` caller waits on the channel gate when running in a
FreeRTOS task. Bare `ledc_update_duty()` rejects an active fade. Arduino fade
calls use the same value-owned envelope and LEDC interrupt completion path;
they commit the supplied start duty, reject a concurrent fade on the channel,
and clear one-fade callbacks on completion or detach. Arduino gamma
configuration and gamma fades are unsupported; the two void gamma calls log a
warning and otherwise do nothing.

Arduino LEDC attaches each channel with an independent carrier origin and
immediately publishes its zero-duty output.  Writes, tones, frequency or
resolution changes, and inversion republish the channel.
Raw writes and fades clamp at the full period. At 8 bits, `ledcWrite(pin, 255)`
reads back as 255 and `ledcWrite(pin, 256)` selects full duty.
`analogWrite()` maps the maximum Arduino value to full duty and ignores
negative values before attaching a channel. Detaching a channel drives its
former pin low. A zero-frequency tone publishes the inversion-adjusted idle rail.

## Arduino 4 host limits

GPIO and hardware-timer interrupt registration retains functional callbacks
through replacement, detach, or timer destruction. These adapters do not
generate hardware interrupts. The portable Bluetooth address and status
types work without a radio stack. Directory-backed SD_MMC mounts report
zero clock frequency and no DDR or UHS-I signaling.

When an upstream declaration changes, prefer adapting this package over
patching the imported source.  Add a focused host test for any newly emulated
behaviour; do not add register-accurate hardware code here.
