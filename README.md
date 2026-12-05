# DHT22 Meteoescoles (beta)

A free, MIT-licensed MakeCode extension for classroom temperature and relative humidity measurements using a generic DHT22 / AM2302 sensor and the BBC micro:bit V2. The continuous native sampling driver is independent of Peanut King and alankrantas. Initial P1 hardware success was reported by the maintainer on a V2.1.2 on 5 December 2026. Other pins and long-duration reliability are not yet qualified. Not officially approved.

## Install

Open [MakeCode for micro:bit](https://makecode.microbit.org/), create a project, open Extensions and paste https://github.com/isanch45/pxt-meteoescoles-dht22.

## Hardware

- Example commercially available sensor: [DHT22 / AM2302 product page](https://www.adafruit.com/product/385); reference only, no commercial affiliation. Check the pin order of your own module.
- Connect DATA to P1 (default) and GND to common ground. Use a suitable supply meeting the sensor specification and a safe 3.3 V data signal. If using a 5 V supply, use appropriate level translation; never connect 5 V DATA directly to micro:bit. A bare sensor usually requires an external 4.7–10 kΩ pull-up. See [wiring guidance](https://learn.adafruit.com/dht/connecting-to-a-dhtxx-sensor).
- Reserve the chosen pin for the DHT22. Disable the LED display during initial tests, especially for P9. Avoid radio/Bluetooth and other timing-sensitive tasks while qualifying the driver.
- This is a V2-only driver. V1 returns -5. The simulator returns -10, rather than fabricating measurements.

## Example: weather monitoring

```typescript
// Make the selected data pin available and initialise the serial console.
led.enable(false)
serial.setBaudRate(BaudRate.BaudRate115200)
basic.pause(2100) // Allow the sensor to settle after power-up.

basic.forever(function () {
    // Capture one complete frame, with internal pull-up enabled.
    meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1, true)
    // Only send validated values to the serial bridge / ThingSpeak.
    if (meteoescolesDHT22.successful()) {
        serial.writeLine("" + meteoescolesDHT22.temperature() + "," + meteoescolesDHT22.humidity())
    }
    basic.pause(15000)
})
```

For troubleshooting, print the error code in the device console instead of sending it to the weather bridge.

## API reference

| Function | Description |
|---|---|
| [query(pin, pullUp)](docs/query.md) | Read one frame; default P1 and true. Wait at least 2 seconds between reads. |
| [successful()](docs/successful.md) | True only after a frame passes validation. |
| [temperature()](docs/temperature.md) | Celsius, 0.1 degree resolution; -999 on error. |
| [humidity()](docs/humidity.md) | Relative humidity in %, 0.1% resolution; -999 on error. |
| [error()](docs/error.md) | 0 if successful, otherwise a negative diagnostic code. |

Pin menu: P0, P1, P2, P8, P9, P12, P13, P14, P15, P16. Only P1 has initial physical confirmation; other pins are pending. The hidden native shim is an implementation detail, not a public teaching block.

## Diagnostic codes

0 success; -1 no recognised response; -2 invalid/incomplete frame; -3 checksum mismatch; -4 out-of-range data; -5 unsupported board; -6 unsupported pin; -7 busy capture; -8 interval too short; -9 not yet queried; -10 simulator.

## Education and testing

- [Classroom weather tutorial](tutorial.md) · [Catalan documentation](README.ca.md).
- [Hardware validation instructions and results](validation.md).
- [MakeCode test suite](test.ts): exercises public blocks, status, range and failure paths without throwing in the simulator. The simulator does not validate real sensor capture. [Native decoder regression cases](tests/decoder-test.cpp) can be built with a C++ compiler (e.g. `g++ -std=c++11 tests/decoder-test.cpp -o decoder-test && ./decoder-test`).
- [Micro:bit weather station ideas](https://microbit.org/projects/make-it-code-it/).

## Implementation and status

The native C++ driver takes 8,000 consecutive GPIO samples on the nRF52833, briefly masks interrupts during capture, restores their prior state and decodes the captured waveform afterwards. It validates pulse widths, checksum and measurement ranges before exposing a result. The driver uses the CODAL target, not mBed. Direct GPIO access is specific to V2. The core is unchanged from the initial working prototype. No long-duration, full pin or other board claims are made.

Maintainer: [@isanch45](https://github.com/isanch45). Please open a GitHub issue with board revision, pin, supply, version and serial output. License: [MIT](LICENSE).
