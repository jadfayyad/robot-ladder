// Robot car: follows a black line on a white table, and stops if something is in the way.
// Same car and same wiring as robot_car.ino. No library needed.
//
// The line runs BETWEEN the two floor sensors. On this car they are about 14 cm
// apart, so use a wide line: 4 to 5 cm of black tape or paper works best.
// Make the first curves wide, about 40 cm radius or more.

// ---- Settings you can change ----
const int SPEED     = 120;   // driving speed, 0 to 255. Too fast: it loses the line
const int INNER     = -80;   // inner wheel in a curve, turns backward. Softer: try 0
const int TRIM      = 0;     // car drifts right: try 10. Drifts left: try -10
const int STOP_CM   = 20;    // stop when something is this close
const int BLACK     = HIGH;  // what your sensors say above black. Wrong way round? Use LOW
const unsigned long START_MS = 3000;  // wait before driving

// ---- Pins ----
const int ENA = 5,  IN1 = 7, IN2 = 8;   // left motor
const int ENB = 6,  IN3 = 9, IN4 = 11;  // right motor
const int TRIG = 12, ECHO = 13;         // distance sensor
const int IR_LEFT = A0, IR_RIGHT = A1;  // floor sensors

unsigned long lastPing = 0;   // when we last measured distance
int nearCount = 0;            // near readings in a row
int farCount = 0;             // clear readings in a row
bool blocked = false;         // something is in the way

// speed: plus = forward, minus = backward, 0 = stop
void wheel(int en, int a, int b, int speed) {
  digitalWrite(a, speed > 0);
  digitalWrite(b, speed < 0);
  analogWrite(en, constrain(abs(speed), 0, 255));
}

void drive(int left, int right) {
  wheel(ENA, IN1, IN2, left);
  wheel(ENB, IN3, IN4, right);
}

// Distance in cm. 999 means nothing near. Takes 7 ms at most.
int distanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 7000);
  return us == 0 ? 999 : us / 58;
}

void setup() {
  int outs[] = { ENA, IN1, IN2, ENB, IN3, IN4, TRIG };
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(ECHO, INPUT);
  pinMode(IR_LEFT, INPUT_PULLUP);   // a loose wire reads "black"
  pinMode(IR_RIGHT, INPUT_PULLUP);
  Serial.begin(9600);
  drive(0, 0);
  delay(START_MS);
}

void loop() {
  // Question 1. Is something in the way? It must be true two times in a row.
  if (millis() - lastPing >= 40) {
    lastPing = millis();
    if (distanceCm() < STOP_CM) { nearCount++; farCount = 0; }
    else                        { farCount++;  nearCount = 0; }
    if (nearCount >= 2) blocked = true;
    if (farCount  >= 2) blocked = false;
  }
  if (blocked) { drive(0, 0); return; }

  // Questions 2 and 3. Which sensor sees the line?
  bool left  = digitalRead(IR_LEFT)  == BLACK;
  bool right = digitalRead(IR_RIGHT) == BLACK;

  if (left && right)  drive(0, 0);                        // end of the line, or of the table
  else if (left)      drive(INNER, SPEED);                // line is on the left: turn left
  else if (right)     drive(SPEED, INNER);                // line is on the right: turn right
  else                drive(SPEED - TRIM, SPEED + TRIM);  // line is in the middle
}
