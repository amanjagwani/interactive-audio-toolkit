# Interactive Audio Toolkit (IAT)

IAT is a simple, header-only toolkit designed for the creation of interactive audio experiences with microcontrollers. IAT is a C++ toolkit that was developed to facilitate flexibility, creativity, and efficiency in designing interactive audio experiences with simple, cheap, and ubiquitous microcontrollers like the ESP32 family, STM32, and Raspberry Pi Pico. It is a set of C++ classes or objects that was developed within the Arduino and PlatformIO frameworks, enabling cross-platform development and deployment. The objects mainly encompass different sensor inputs, such as ultrasonic and LIDAR sensors, digital and mechanical audio outputs, and a control signal generator in the form of a sequencer.

## Targets

Current targets: ESP32, ESP32-S3, ESP32-P4. Arduino core 3.x via [pioarduino](https://github.com/pioarduino/platform-espressif32).

## Use as a library

```ini
[env:esp32s3]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.312-1/platform-espressif32.zip
framework = arduino
board = esp32-s3-devkitc-1
lib_deps = https://github.com/amanjagwani/interactive-audio-toolkit.git
```

```cpp
#include <iat/fmsynth.h>
using namespace iat;
```

## Examples

`examples/basic`: a potentiometer and a VL53L1X lidar trigger sequences on an FM synth and a stepper motor.

`examples/web-ui`: the same, plus a web UI, trigger rate processing, global activations and saved settings.

|                      | ESP32        | ESP32-S3  |
| -------------------- | ------------ | --------- |
| Analog sensor        | 36           | 1         |
| Lidar SDA / SCL      | 21 / 27      | 8 / 9     |
| Stepper STEP / DIR   | 14 / 15      | 14 / 15   |
| I2S BCK / LRCK / DIN | 26 / 25 / 22 | 4 / 5 / 6 |

I2S pins and bit depth can be overridden with `-DIAT_I2S_BCK=…`, `-DIAT_I2S_LRCK=…`, `-DIAT_I2S_DIN=…`,
`-DIAT_I2S_BIT_DEPTH=16|32`. Audio is 48 kHz.

```sh
pio run -e esp32s3 -t upload           # basic
pio run -e esp32s3-web -t uploadfs     # web UI files
pio run -e esp32s3-web -t upload       # web example
```

## Web UI

On first boot the device starts an access point named `iat`. Join it, open `http://192.168.4.1/wifi`
and enter your WiFi details. After a reboot the UI is at `http://iat.local`.

Pages are built from the sensors and outputs instantiated in the firmware.
Save Settings stores everything to flash.

The UI source is in `extras/web-ui`. To rebuild:

```sh
cd extras/web-ui && npm install && npm run build
```

## License

BSD 3-Clause
