# Arduino temperature display

I built a two-line temperature display with a DHT11 sensor and a 16×2 character LCD. Every two seconds, the Arduino reads the temperature in Celsius, converts it to Fahrenheit and sends the result to the LCD and the serial monitor.

For example, a reading of 23 °C gives 73.40 °F. The display should read

```text
It's nice
Temp: 73.40 F
```

The top line switches to `It's Cold` below 72 °F and `It's Hot` above 76 °F.

## Wiring

The [sketch](lcdTempSensor/lcdTempSensor.ino) uses the LCD in 4-bit mode.

| Connection | Arduino Uno |
| --- | --- |
| DHT11 module data | D2 |
| LCD RS and Enable | D7 and D8 |
| LCD D4, D5, D6 and D7 | D9, D10, D11 and D12, respectively |
| LCD R/W and VSS | GND |
| LCD VCC | 5V |

Connect the DHT11 module to power and ground according to its pin labels. Use a common ground. For LCD contrast, connect the ends of a 10 kΩ potentiometer to 5V and ground and its wiper to VO.

## Run the sketch

1. Install LiquidCrystal, DHT sensor library by Adafruit and Adafruit Unified Sensor from the Arduino IDE Library Manager.
2. Open [lcdTempSensor.ino](lcdTempSensor/lcdTempSensor.ino), select your board and port, and upload.
3. Open Serial Monitor at 9600 baud. Compare each Fahrenheit reading with the second row of the LCD.

The sketch compiled for the Arduino Uno with Arduino AVR Boards 1.8.6, LiquidCrystal 1.0.7, DHT sensor library 1.4.6 and Adafruit Unified Sensor 1.1.15. The publication check covered compilation only.

## Known limitations

- The sketch reads humidity, but the temperature and padding use up the visible second row before the humidity value appears.
- A failed temperature read can return NaN. Both comparisons then fail and the display says `It's Hot`. The sketch needs a separate read-error state.

## Credits

I adapted the LCD setup from the Arduino LiquidCrystal [Hello World example](https://github.com/arduino-libraries/LiquidCrystal/blob/master/examples/HelloWorld/HelloWorld.ino) distributed in an Elegoo tutorial. I added the DHT11 readings, Fahrenheit conversion, comfort messages and two-line layout. The original example credits are in the sketch.
