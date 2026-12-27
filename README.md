# Smart IoT Water Level Monitoring and Pumping System

An ESP32 that watches two water tanks, pumps water between them automatically, and shows the levels on a phone.

Built by a team of four as a software group project for our BTech in Computer Engineering at Indus University (November to December 2024).

## How it works

1. An ultrasonic sensor above each tank measures the distance to the water.
2. The ESP32 works out the water level from the tank height.
3. The pump runs only when tank 1 has more than 3 cm of water and tank 2 isn't full. This protects the pump from running dry and stops tank 2 overflowing.
4. Both levels and the pump status go to the Blynk app, and the check repeats about once a second.

![Flow chart of the pump logic](docs/flowchart.png)

## Hardware

- ESP32
- 2 × HC-SR04 ultrasonic sensors
- 5 V relay module and water pump
- 1 kΩ resistors

| ESP32 pin | Connected to |
| --- | --- |
| 12 / 13 | Tank 1 sensor trigger / echo |
| 19 / 21 | Tank 2 sensor trigger / echo |
| 23 | Relay (active low) |
| 2 | Built-in LED, on while pumping |

## Running it

1. Copy `smart_water_level/secrets.example.h` to `smart_water_level/secrets.h` and add your Wi-Fi and Blynk details.
2. Install the Blynk library in the Arduino IDE.
3. Set `tankHeight1` and `tankHeight2` to match your tanks.
4. Upload `smart_water_level.ino` to the ESP32.

In Blynk, V1 is tank 1, V2 is tank 2 and V3 is the pump status.

The code comes from our project report. The original had the Wi-Fi password and Blynk token written into the sketch, so I moved them into a separate file that isn't committed.

## Limitations

- **A failed sensor reads as a full tank.** With no echo, the distance comes back as 0. If that happens on tank 1, the pump could run dry.
- **The pump can switch on and off quickly** when tank 2 is nearly full, because one level is used for both starting and stopping.
- **It needs Wi-Fi to start.** The sketch waits for Blynk before it controls the pump.
- There's no backup if the ESP32 or a sensor fails.
