# Build a classroom weather monitor with DHT22

## Prepare the hardware

Use a micro:bit V2, DHT22/AM2302 sensor, short jumper wires and a suitable supply. Connect DATA to P1, share GND and ensure the data signal never exceeds the micro:bit GPIO voltage. Use a 4.7–10 kΩ pull-up to 3.3 V if required by the sensor board. Check its pin labels before wiring. See [sensor wiring guidance](https://learn.adafruit.com/dht/connecting-to-a-dhtxx-sensor).

## Read the sensor

A DHT22 measures temperature and relative humidity. Wait at least two seconds between queries.

```blocks
basic.forever(function () {
    meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1, true)
    basic.pause(5000)
})
```

## Send only valid readings

Use the successful block before accessing the measurements. Read the device serial console after transferring to the physical board.

```blocks
basic.forever(function () {
    meteoescolesDHT22.query(meteoescolesDHT22.DataPin.P1, true)
    if (meteoescolesDHT22.successful()) {
        serial.writeValue("temperature", meteoescolesDHT22.temperature())
        serial.writeValue("humidity", meteoescolesDHT22.humidity())
    }
    basic.pause(5000)
})
```

## Investigate your classroom

Record observations over time. Compare a shaded position with another indoor location. Explain why direct sunlight, water and heat sources can bias measurements. Do not put an unprotected sensor outdoors. This extension requires physical hardware; the simulator cannot measure the environment.

```package
pxt-meteoescoles-dht22=github:isanch45/pxt-meteoescoles-dht22
```
