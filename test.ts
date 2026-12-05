// MakeCode regression test: runs safely in the simulator and on hardware.
// On hardware, connect a DHT22 to P1. The serial report distinguishes a
// sensor pass from a skipped hardware check (sensor missing or simulator).
function check(condition: boolean, message: string): void {
    serial.writeLine((condition ? "PASS " : "FAIL ") + message)
}
check(!meteoescolesDHT22.successful(), "initial status")
check(meteoescolesDHT22.error() == -9, "initial error")
check(meteoescolesDHT22.temperature() == -999, "initial temperature")
check(meteoescolesDHT22.humidity() == -999, "initial humidity")
led.enable(false)
basic.pause(2100)
meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1, true)
if (meteoescolesDHT22.successful()) {
    check(meteoescolesDHT22.error() == 0, "valid status")
    const t = meteoescolesDHT22.temperature()
    const h = meteoescolesDHT22.humidity()
    check(t >= -40 && t <= 80, "temperature range")
    check(h >= 0 && h <= 100, "humidity range")
    serial.writeLine("HARDWARE SAMPLE " + t + "," + h)
} else {
    check(meteoescolesDHT22.error() < 0, "failed-read status")
    check(meteoescolesDHT22.temperature() == -999, "failed-read temperature")
    check(meteoescolesDHT22.humidity() == -999, "failed-read humidity")
    serial.writeLine("HARDWARE NOT VALIDATED: " + meteoescolesDHT22.error())
}
meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1, false)
check(!meteoescolesDHT22.successful() && meteoescolesDHT22.error() == -8, "minimum query interval")
basic.pause(2100)
// Exercise every public pin enum without repeatedly driving unconnected pins.
const availablePins = [meteoescolesDHT22.DataPin.P0, meteoescolesDHT22.DataPin.P1,
    meteoescolesDHT22.DataPin.P2, meteoescolesDHT22.DataPin.P8, meteoescolesDHT22.DataPin.P9,
    meteoescolesDHT22.DataPin.P12, meteoescolesDHT22.DataPin.P13, meteoescolesDHT22.DataPin.P14,
    meteoescolesDHT22.DataPin.P15, meteoescolesDHT22.DataPin.P16]
check(availablePins.length == 10, "pin menu")
serial.writeLine("TEST END; see validation.md for physical checks")
