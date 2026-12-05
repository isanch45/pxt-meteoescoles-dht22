led.enable(false)
serial.setBaudRate(BaudRate.BaudRate115200)
basic.pause(2000)
basic.forever(function () {
    meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1)
    if (meteoescolesDHT22.successful()) {
        serial.writeLine("" + meteoescolesDHT22.temperature() + "," + meteoescolesDHT22.humidity())
    } else {
        serial.writeLine("ERROR DHT22: " + meteoescolesDHT22.error())
    }
    basic.pause(15000)
})
