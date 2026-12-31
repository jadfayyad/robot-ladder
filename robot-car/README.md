# Robot car

| Program | What it does |
|---|---|
| `robot_car` | Drives alone, turns away from walls, stops at table edges |
| `robot_car_line_follower` | Follows a black line on a white table, stops if something is in the way |

Both use the same car and the same wiring. No library is needed.

## Wiring

| From | To |
|---|---|
| Left motor | Driver OUT1, OUT2 |
| Right motor | Driver OUT3, OUT4 |
| Driver ENA, IN1, IN2 | Arduino 5, 7, 8 |
| Driver IN3, IN4, ENB | Arduino 9, 11, 6 |
| Ultrasonic Trig, Echo | Arduino 12, 13 |
| Floor sensor left, right (D0 pin) | Arduino A0, A1 |
| All sensor VCC | Arduino 5V |
| All sensor GND | Arduino GND |
| Battery red | Driver 12V and Arduino VIN |
| Battery black | Driver GND and Arduino GND |

Take the small caps off ENA and ENB on the driver.

**Never connect the battery to the 5V pin.** Upload with the USB cable before you put the batteries in.

## Line follower

- Use a wide black line, 4 to 5 cm, on a white table. The floor sensors are about 14 cm apart.
- Make the first curves wide, about 40 cm radius or more.
- If it reacts the wrong way round, change `BLACK` from `HIGH` to `LOW`.
- This program is new and not yet tested on a real car. Keep a hand ready.
