// Night light: the LED turns on when it gets dark.
//
// Wiring:
//   5V to the light sensor, other leg of the light sensor to A0
//   A0 to a 10k resistor, other end to GND
//   Pin 9 to a 220 ohm resistor, then to the long leg of the LED
//   Short leg of the LED to GND

const int SENSOR = A0;
const int LED = 9;
const int DARK = 300;   // change this if your room is brighter or darker

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int light = analogRead(SENSOR);   // 0 to 1023, a small number means dark
  Serial.println(light);            // open the Serial Monitor to see it

  if (light < DARK) {
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
  delay(100);
}
