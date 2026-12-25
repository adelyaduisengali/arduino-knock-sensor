# Arduino Knock Sensor with Piezo

A sensor–actuator system that uses **one piezo element for both jobs**:
it detects knocks as a vibration sensor and then beeps in response as a buzzer.
The signal is visualized in real time in the Arduino IDE Serial Plotter.
Built on real hardware in the Electronics lab at Astana IT University.

🔗 **Tinkercad (wiring):** https://www.tinkercad.com/things/20AogEfN2Ub-knock-sensor-with-piezo

## How it works
1. **Listening (sensor):** the piezo is read on analog pin A0. A knock makes it
   generate a small voltage spike.
2. **Detection:** when the signal exceeds the threshold, the built-in LED (pin 13)
   turns on.
3. **Response (actuator):** the same pin A0 switches to OUTPUT and the piezo
   beeps twice ("beep-beep") at 2048 Hz, its loudest frequency.
4. **Back to listening:** the pin switches back to INPUT.

## Engineering details
- **One component, two roles** – the pin direction is switched in code
  (`INPUT` ↔ `OUTPUT`), so no separate buzzer is needed
- **Higher sensitivity** – `analogReference(INTERNAL)` uses a 1.1 V reference
  instead of 5 V, so weak knocks are detected
- **Signal conditioning** – a 1 MΩ resistor discharges the piezo after each knock,
  and a 1 kΩ series resistor protects the Arduino pin from voltage spikes
- **No self-triggering** – after beeping, the program waits for 0.3 s of silence,
  so the piezo does not "hear" its own beep and loop endlessly
- **Readable graph** – the peak value over every 30 ms is plotted, and each knock
  is held on the graph for ~0.3 s, together with the threshold line

## Components
Arduino Uno · piezo element · 1 kΩ resistor · 1 MΩ resistor · breadboard ·
jumper wires · USB cable

## Wiring
| Component | Connection | Purpose |
|---|---|---|
| Piezo (+) | A0 through a 1 kΩ resistor | Signal input / output; the resistor protects the pin from voltage spikes |
| Piezo (−) | GND | Ground |
| 1 MΩ resistor | Parallel to the piezo (signal → GND) | Discharges the piezo so the signal quickly returns to zero after a knock |
| Built-in LED | Pin 13 | Lights up when a knock is detected |

## Demo
**Real hardware (turn on the sound 🔊):**


https://github.com/user-attachments/assets/7807b2f5-4a9a-4029-9e7f-377b728b1256

**Serial Plotter – each knock appears as a peak above the threshold line:**

![Serial Plotter](serial-plotter.jpg)

**Real circuit:**

![Real circuit](circuit-real_piezo.jpg)

**Tinkercad wiring and schematic:**

![Tinkercad circuit](circuit-tinkercad.piezo.jpg)

![Schematic](schematic.piezo.jpg)

> Knocks cannot be simulated in Tinkercad, so the simulation shows only the
> wiring. The working system is shown in the real-hardware video.

## How to run
1. Upload `knock_sensor.ino` to the Arduino Uno
2. Open **Tools → Serial Plotter** and set the speed to **115200 baud**
3. Knock on the table near the piezo
4. If it is too sensitive or not sensitive enough, change `THRESHOLD` in the code

## Code
See [`knock_sensor.ino`](knock_sensor.ino).

## Skills
Arduino · Sensors and actuators · Analog signal processing · ADC reference voltage ·
Threshold detection · Serial Plotter · Hardware prototyping

## Author
Duisengaliyeva Adel, Astana IT University (ST-2502)
