/*
 * Rocket3DP - Arduino Uno launch controller
 *
 * ARM -> LAUNCH -> 10 second countdown -> ignition output for 5 seconds.
 * STOP cancels at any point, including while the ignition output is on.
 * After a launch or an abort, press the Arduino's reset button to start over.
 */

// ---------- Pins ----------
const int redLED     = 13;
const int yellowLED  = 12;
const int yellowLED2 = 11;
const int greenLED   = 10;

const int armButton    = 9;   // buttons wired to GND (INPUT_PULLUP)
const int launchButton = 6;
const int abortButton  = 7;   // the red STOP button
const int buzzer       = 5;

const int firePin = 4;        // ignition output: HIGH = fire

// ---------- Timing ----------
const unsigned long FIRE_DURATION_MS = 5000;
const int COUNTDOWN_SECONDS = 10;

// ---------- State ----------
enum State { IDLE, ARMED, COUNTDOWN, FIRING, LAUNCHED, ABORTED };
State currentState = IDLE;

unsigned long countdownStart = 0;
unsigned long fireStart = 0;
unsigned long secondStart = 0;  // when the current countdown second began
int lastSecond = -1;
int beepsPlayed = 0;

bool lastArm = HIGH, lastLaunch = HIGH;

void setLEDs(bool red, bool yellow, bool yellow2, bool green) {
  digitalWrite(redLED,     red);
  digitalWrite(yellowLED,  yellow);
  digitalWrite(yellowLED2, yellow2);
  digitalWrite(greenLED,   green);
}

bool blink(unsigned long periodMs) {
  return (millis() % periodMs) < periodMs / 2;
}

void abortLaunch() {
  digitalWrite(firePin, LOW);   // cut ignition first
  noTone(buzzer);
  setLEDs(HIGH, LOW, LOW, LOW);
  tone(buzzer, 300, 1000);
  currentState = ABORTED;
  Serial.println("ABORTED");
}

// Countdown beeps without delay(), so STOP is checked on every pass.
void countdownBeeps(int t) {
  unsigned long elapsed = millis() - secondStart;

  if (t > 3) {                              // two-tone beep
    if (beepsPlayed == 0) {
      tone(buzzer, 1200, 120);
      beepsPlayed = 1;
    } else if (beepsPlayed == 1 && elapsed >= 200) {
      tone(buzzer, 850, 120);
      beepsPlayed = 2;
    }
  } else {                                  // fast final countdown
    if (beepsPlayed < 4 && elapsed >= beepsPlayed * 70UL) {
      tone(buzzer, 2200, 40);
      beepsPlayed++;
    }
  }
}

// Plays after the ignition output is already off.
void launchSound() {
  for (int f = 400; f < 2500; f += 15) {    // rising sweep
    tone(buzzer, f);
    delay(6);
  }
  tone(buzzer, 600);                        // long final blast
  delay(1500);
  noTone(buzzer);
}

void setup() {
  digitalWrite(firePin, LOW);   // make sure nothing fires at power-up
  pinMode(firePin, OUTPUT);

  Serial.begin(9600);

  pinMode(redLED,     OUTPUT);
  pinMode(yellowLED,  OUTPUT);
  pinMode(yellowLED2, OUTPUT);
  pinMode(greenLED,   OUTPUT);
  pinMode(buzzer,     OUTPUT);

  pinMode(armButton,    INPUT_PULLUP);
  pinMode(launchButton, INPUT_PULLUP);
  pinMode(abortButton,  INPUT_PULLUP);

  // A button already held at power-up does not count as a press.
  delay(10);
  lastArm    = digitalRead(armButton);
  lastLaunch = digitalRead(launchButton);

  Serial.println("IDLE - Press ARM");
}

void loop() {
  if (currentState != FIRING) {
    digitalWrite(firePin, LOW);
  }

  bool a = digitalRead(armButton);
  bool l = digitalRead(launchButton);
  bool stopPressed = (digitalRead(abortButton) == LOW);  // held counts too

  bool armEdge    = (a == LOW && lastArm    == HIGH);
  bool launchEdge = (l == LOW && lastLaunch == HIGH);

  lastArm = a;
  lastLaunch = l;

  switch (currentState) {

    case IDLE:
      setLEDs(HIGH, HIGH, HIGH, HIGH);
      if (armEdge) {
        tone(buzzer, 1500, 250);
        currentState = ARMED;
        Serial.println("ARMED - Press LAUNCH");
      }
      break;

    case ARMED: {
      bool on = blink(600);
      setLEDs(LOW, on, on, on);
      if (stopPressed) {                    // STOP wins over LAUNCH
        currentState = IDLE;
        Serial.println("IDLE - Press ARM");
      } else if (launchEdge) {
        countdownStart = millis();
        lastSecond = -1;
        currentState = COUNTDOWN;
      }
      break;
    }

    case COUNTDOWN: {
      if (stopPressed) {
        abortLaunch();
        break;
      }

      int t = COUNTDOWN_SECONDS - (int)((millis() - countdownStart) / 1000);

      if (t <= 0) {
        setLEDs(LOW, HIGH, HIGH, LOW);
        fireStart = millis();
        currentState = FIRING;
        digitalWrite(firePin, HIGH);
        Serial.println("IGNITION!");
        break;
      }

      if (t != lastSecond) {
        lastSecond = t;
        secondStart = millis();
        beepsPlayed = 0;
        Serial.print("T-");
        Serial.println(t);
      }
      countdownBeeps(t);
      setLEDs(LOW, HIGH, blink(150), LOW);
      break;
    }

    case FIRING:
      if (stopPressed) {
        abortLaunch();
      } else if (millis() - fireStart >= FIRE_DURATION_MS) {
        digitalWrite(firePin, LOW);
        launchSound();
        setLEDs(LOW, LOW, LOW, LOW);
        currentState = LAUNCHED;
      }
      break;

    case LAUNCHED:
      setLEDs(LOW, LOW, LOW, blink(200));
      break;

    case ABORTED:
      setLEDs(blink(300), LOW, LOW, LOW);
      break;
  }
}
