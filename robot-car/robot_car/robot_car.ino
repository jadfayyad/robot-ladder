// Robot car: avoids walls and stops at table edges.
// Arduino Uno + L298N motor driver + HC-SR04 + 2 IR floor sensors.
// No library needed.

// ---- Settings you can change ----
const int SPEED      = 170;  // driving speed, 0 to 255
const int TURN_SPEED = 170;  // turning speed, 0 to 255
const int TRIM       = 0;    // car drifts right: try 10. Drifts left: try -10
const int STOP_CM    = 20;   // turn away when something is this close
const int TURN_MS    = 450;  // how long it turns (longer = bigger turn)
const int BACK_MS    = 500;  // how long it backs up from an edge
const int FLOOR_SEEN = LOW;  // what your IR sensors say above a floor
const unsigned long START_MS = 3000;  // wait before driving

// ---- Pins ----
const int ENA = 5,  IN1 = 7, IN2 = 8;   // left motor
const int ENB = 6,  IN3 = 9, IN4 = 11;  // right motor
const int TRIG = 12, ECHO = 13;         // distance sensor
const int IR_LEFT = A0, IR_RIGHT = A1;  // floor sensors

enum State { WAITING, FORWARD, PAUSE, BACK, TURN };
State state = WAITING;
unsigned long since = 0;      // when this state began
unsigned long lastPing = 0;   // when we last measured distance
int nearCount = 0;            // near readings in a row
bool turnRight = true;
bool backFirst = false;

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

void go(State next) {
  state = next;
  since = millis();
}

// Distance in cm. 999 means nothing near. Takes 8 ms at most.
int distanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 7000);
  return us == 0 ? 999 : us / 58;
}

bool noFloor(int pin) { return digitalRead(pin) != FLOOR_SEEN; }

void setup() {
  int outs[] = { ENA, IN1, IN2, ENB, IN3, IN4, TRIG };
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(ECHO, INPUT);
  pinMode(IR_LEFT, INPUT_PULLUP);   // a loose wire reads "no floor"
  pinMode(IR_RIGHT, INPUT_PULLUP);
  Serial.begin(9600);
  drive(0, 0);
  go(WAITING);
}

void loop() {
  unsigned long t = millis() - since;

  // 1. Look for an edge on every loop
  bool edgeLeft = noFloor(IR_LEFT);
  bool edgeRight = noFloor(IR_RIGHT);
  if ((edgeLeft || edgeRight) && (state == FORWARD || state == TURN)) {
    drive(0, 0);
    turnRight = edgeLeft;     // turn away from the edge
    backFirst = true;
    go(PAUSE);
    return;
  }

  // 2. Do what this state says
  switch (state) {
    case WAITING:
      if (t >= START_MS && !edgeLeft && !edgeRight) {
        nearCount = 0;
        go(FORWARD);
      }
      break;

    case FORWARD:
      drive(SPEED - TRIM, SPEED + TRIM);
      if (millis() - lastPing >= 40) {
        lastPing = millis();
        int cm = distanceCm();
        nearCount = cm < STOP_CM ? nearCount + 1 : 0;
        if (nearCount >= 2) {        // two in a row, so not a false echo
          drive(0, 0);
          nearCount = 0;
          turnRight = !turnRight;    // other side each time
          backFirst = false;
          go(PAUSE);
        }
      }
      break;

    case PAUSE:                      // let the car stop first
      drive(0, 0);
      if (t >= 200) go(backFirst ? BACK : TURN);
      break;

    case BACK:
      drive(-SPEED, -SPEED);
      if (t >= (unsigned long)BACK_MS) { drive(0, 0); go(TURN); }
      break;

    case TURN:
      if (turnRight) drive(TURN_SPEED, -TURN_SPEED);
      else           drive(-TURN_SPEED, TURN_SPEED);
      if (t >= (unsigned long)TURN_MS) { drive(0, 0); nearCount = 0; go(FORWARD); }
      break;
  }
}
