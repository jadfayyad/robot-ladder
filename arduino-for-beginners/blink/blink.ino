// Blink: your first program.
// The small light on the board turns on for one second, then off for one second.
//
// To use your own LED: pin 13 to a 220 ohm resistor, then to the long leg.
// Short leg to GND.

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);     // this pin is an output
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // light on
  delay(1000);                      // wait 1000 milliseconds = 1 second
  digitalWrite(LED_BUILTIN, LOW);   // light off
  delay(1000);
}
