# Hardware validation / Validació física

The maintainer reported a working physical DHT22 reading on micro:bit V2.1.2, P1, on 5 December 2026 (initial 0.1.0 code). This is a preliminary result, not a long-duration qualification.

## Run the test

Disconnect ThingSpeak and other serial applications. Use a short DATA wire, a suitable supply and common ground. Never connect 5 V logic directly to the micro:bit. Leave the other pins, radio and Bluetooth unused during the test; disable the LED display (especially P9). Use the same wiring that worked on P1.

Copy the following into a new MakeCode project after importing this extension. Choose the physically connected pin on the first line. Transfer to the real board and record the device serial console (115200 baud). Do not send this diagnostic CSV to ThingSpeak.

```typescript
let dataPin = meteoescolesDHT22.DataPin.P1
let total = 0
let valid = 0
let failed = 0
led.enable(false)
serial.setBaudRate(BaudRate.BaudRate115200)
basic.pause(2100)
serial.writeLine("elapsed_ms,total,valid,failed,temperature_c,humidity_pct,error")
basic.forever(function () {
    meteoescolesDHT22.query(dataPin, true)
    total += 1
    if (meteoescolesDHT22.successful()) {
        valid += 1
    } else {
        failed += 1
    }
    serial.writeLine("" + input.runningTime() + "," + total + "," + valid + "," + failed + "," +
        meteoescolesDHT22.temperature() + "," + meteoescolesDHT22.humidity() + "," + meteoescolesDHT22.error())
    basic.pause(5000)
})
```

## Acceptance criteria proposed by the project (not Foundation rules)

- P1: run for at least 60 minutes and ideally 24 hours; target at least 99% valid reads, no hangs, no invalid values accepted. Compare readings against a separate reference sensor at room temperature. Report actual results, not estimates.
- Other pins: turn off/disconnect power, move DATA, update dataPin, reconnect, then log at least 20 queries each. Start with P0/P2/P12; repeat for all remaining advertised pins. Use an edge connector if necessary. Do not share DATA with another peripheral.
- Disconnect DATA after powering off; reconnect power and verify a bounded failure (-1/-2/-3), -999 readings and recovery after restoring wiring and power.
- Test another V2 board if available. V1 is intentionally unsupported (-5); simulator returns -10.
- Run test.ts; all logical checks must print PASS. A missing sensor/simulator does not establish hardware success.
- Keep a record of board revision, extension version, supply voltage, pull-up, pin, elapsed time, sample count and error counts. Do not label untested pins as verified.

| Board | Pin | Version | Duration | Valid/total | Result |
|---|---|---|---|---|---|
| V2.1.2 | P1 | 0.1.0 | Initial functional check | Not recorded | Working, maintainer reported |
| V2.1.2 | P1 | 0.1.1 | Pending | — | Pending |
| V2 | P0/P2/P8/P9/P12/P13/P14/P15/P16 | 0.1.1 | Pending | — | Pending |
