# DHT22 Meteoescoles · beta

Port natiu C++ del mostreig continu ARM que ha funcionat amb MicroPython a la micro:bit V2.1.2. Sense dependències de Peanut King ni alankrantas. Primera lectura funcional confirmada pel responsable amb micro:bit V2.1.2 i P1 el 5 de desembre de 2026. Proves de durada i altres pins pendents. No és una extensió aprovada per Microsoft.

## Instal·lació experimental

A MakeCode micro:bit, obre un projecte nou, entra a Extensions i enganxa l'adreça:

https://github.com/isanch45/pxt-meteoescoles-dht22

## Prova

1. Utilitza una micro:bit V2 i el cablejat que ja funcionava amb Python: DATA P1, GND comú i alimentació compatible. No introdueixis 5 V al pin DATA. Si cal, utilitza resistència pull-up externa de 4,7–10 kΩ cap a 3,3 V.
2. Importa el repositori com a projecte per executar main.ts, o instal·la'l com a extensió i utilitza el codi següent a JavaScript.
3. Transfereix el programa a la placa física. El simulador retorna -10 intencionadament.
4. Tanca el pont ThingSpeak i comprova les dades del dispositiu a 115200 baud. Exemple: 24.5,53.5 (només il·lustratiu).
5. Quan funcioni, reconnecta ThingSpeak. Elimina o condiciona la línia de diagnòstic ERROR per no enviar-la al pont; envia només lectures vàlides.

```typescript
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
```

La lectura nativa captura 8.000 mostres consecutives, restaura l'estat d'interrupcions i descodifica els polsos després. No usa el pin DATA simultàniament amb altres blocs; evita ràdio/Bluetooth i activitats sensibles al temps durant la primera prova. Deixa almenys 2 s entre consultes i espera 2 s en iniciar. El programa de prova consulta cada 15 s. P1 és el pin de referència; els altres pins del menú estan mapats segons la documentació però no s'han provat. V1 retorna -5.

## Codis

- 0: correcte
- -1: resposta inicial no identificada
- -2: trama incompleta o polsos no vàlids
- -3: checksum incorrecte
- -4: rang incorrecte
- -5: placa no compatible (V1)
- -6: pin no compatible
- -7: captura ocupada
- -8: menys de 2 s entre consultes
- -9: encara no hi ha cap lectura
- -10: simulador, sense sensor físic

## Referències

- https://makecode.com/simshim
- https://github.com/carlosperate/pxt-banana
- https://github.com/microbit-foundation/dev-docs/blob/main/hardware/schematic.md

## Validació local d'aquesta versió

- Compilació del C++ i assemblador per ARM Cortex-M4 amb Clang, amb una capçalera PXT de prova (no és una compilació completa CODAL/MakeCode).
- Compilació del camí de retorn V1 amb Cortex-M0 i capçalera de prova.
- 21 casos sintètics del descodificador superats: temperatures negatives i positives, humitat límit, checksum invàlid, rang incorrecte, trama incompleta i soroll inicial.
- Primera compilació i lectura física confirmades pel responsable amb la versió 0.1.0; la validació prolongada i d'altres pins continua pendent.

[Guia de validació física](validation.md) · [Tutorial en anglès](tutorial.md) · [Llicència MIT](LICENSE).
