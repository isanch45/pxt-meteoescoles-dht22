# MakeCode approval preparation

Status: beta; not yet submitted or approved. Initial physical operation of v0.1.0 reported by maintainer. Long-duration testing and pin qualification pending (see validation.md).

## Official forms

- https://support.microbit.org/support/solutions/articles/19000054952-makecode-extension-approval
- https://makecode.microbit.org/extensions/approval
- https://form.jotform.com/90075019358357
- https://form.jotformeu.com/83453273451355

## Application data

- Extension URL: https://github.com/isanch45/pxt-meteoescoles-dht22
- Maintainer GitHub ID: @isanch45
- Contact email: maintainer to supply privately in the form.
- Slack member ID: maintainer to supply privately. The support article lists #makecode and #makecode-pkg-owners; the actual form lists #makecode, #makecode-extensions and #makecode-tutorials. Check membership and ask the Foundation if channel names have changed.
- Product page: https://www.adafruit.com/product/385 (example generic sensor, not manufactured or sold by Meteoescoles).
- Tutorial: https://github.com/isanch45/pxt-meteoescoles-dht22/blob/main/tutorial.md
- Board: micro:bit V2 only.
- I2C addresses: none.
- Pin allocation: one selectable bidirectional digital GPIO (start pulse output low, then data input); default P1. Menu: P0, P1, P2, P8, P9, P12, P13, P14, P15, P16. Only one data pin is allocated at a time; no fixed I2C/SPI/UART pins. Reserve the pin for the sensor. P1 initial success reported; other pins pending.
- Physical accessories supplied to Foundation: not supplied by this project. Do not claim that samples have been sent.
- Accessory catalogue: pending clarification. The project creates software for a commercially available third-party DHT22/AM2302 sensor, not a new hardware product. The catalogue form requests manufacturer/company details and a product photograph. Ask whether an existing listing or exception is applicable rather than implying ownership of a third-party product.

## Suggested message for the development community

Hello! I am working on DHT22 Meteoescoles, an MIT-licensed MakeCode extension for educational weather-monitoring projects with the micro:bit V2. After encountering timing-related read failures with existing DHT22 extensions, we developed a native continuous GPIO sampling driver. Our first physical test on a V2.1.2 has worked; we are now qualifying the driver across pins and over longer periods.

Repository: https://github.com/isanch45/pxt-meteoescoles-dht22

Could you advise whether a generic, commercially available DHT22/AM2302 sensor from a third-party manufacturer needs a new accessory catalogue submission before extension approval, or whether an existing listing/exception applies? Also, could you confirm which Slack channels are currently required?

Thank you for your guidance.

## Before submitting

Confirm catalogue requirement, Slack membership and ID; finish hardware validation and MakeCode test execution; publish a versioned release; review the final checklist and ongoing maintainer obligations. Do not certify any unmet item.
