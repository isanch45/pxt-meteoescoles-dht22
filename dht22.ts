//% color=#008B83 icon="\uf2c9" weight=85 block="DHT22 Meteoescoles" groups=["micro:bit V2"]
namespace meteoescolesDHT22 {
    export enum DataPin {
        P0 = 0, P1 = 1, P2 = 2, P8 = 8, P9 = 9, P12 = 12,
        P13 = 13, P14 = 14, P15 = 15, P16 = 16
    }
    let result = -9
    let last = -3000
    let running = false

    //% shim=meteoescolesNative::readRaw blockHidden=1
    export function capture(edge: number, pullUp: boolean): number {
        // Simulator cannot acquire real DHT22 data.
        return -10
    }

    /** Read a DHT22. Use at least 2 seconds between reads. */
    //% blockId=meteoescoles_dht22_query group="micro:bit V2" help=github:isanch45/pxt-meteoescoles-dht22/docs/query block="read DHT22 on pin %pin || internal pull-up %pullUp"
    //% pin.defl=meteoescolesDHT22.DataPin.P1 pullUp.defl=true weight=100
    export function query(pin: DataPin = DataPin.P1, pullUp: boolean = true): void {
        if (running) return
        const now = input.runningTime()
        const elapsed = now - last
        if (elapsed >= 0 && elapsed < 2000) {
            result = -8
            return
        }
        running = true
        last = now
        result = capture(pin, pullUp)
        running = false
    }
    /** True when the most recent read passed checksum and range checks. */
    //% blockId=meteoescoles_dht22_ok group="micro:bit V2" help=github:isanch45/pxt-meteoescoles-dht22/docs/successful block="DHT22 reading successful?" weight=90
    export function successful(): boolean { return result >= 0 }
    /** Temperature in Celsius, or -999 on error. */
    //% blockId=meteoescoles_dht22_temp group="micro:bit V2" help=github:isanch45/pxt-meteoescoles-dht22/docs/temperature block="DHT22 temperature (°C)" weight=80
    export function temperature(): number {
        if (result < 0) return -999
        return (Math.idiv(result,1024)-400)/10
    }
    /** Relative humidity in percent, or -999 on error. */
    //% blockId=meteoescoles_dht22_hum group="micro:bit V2" help=github:isanch45/pxt-meteoescoles-dht22/docs/humidity block="DHT22 humidity (%)" weight=70
    export function humidity(): number {
        if (result < 0) return -999
        return (result % 1024)/10
    }
    /** Zero indicates success; negative values identify the failure stage. */
    //% blockId=meteoescoles_dht22_error group="micro:bit V2" help=github:isanch45/pxt-meteoescoles-dht22/docs/error block="DHT22 error code" weight=60
    export function error(): number { return result < 0 ? result : 0 }
}
