#define TRIG 9
#define ECHO 10
#define PUMP 7
#define BUZZER 6
#define LED 5

bool pumpState = false;   // false = OFF, true = ON

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(PUMP, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(PUMP, LOW);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);
}

void beepBuzzer() {
  digitalWrite(BUZZER, HIGH);
  delay(3000);   // buzzer ON for 3 seconds
  digitalWrite(BUZZER, LOW);
}

float getDistance() {
  long duration;
  float distance;

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.0343 / 2;

  return distance;
}

void loop() {
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // If water level is low, turn motor ON
  if (distance >= 20 && pumpState == false) {
    digitalWrite(PUMP, HIGH);
    pumpState = true;
    Serial.println("Motor ON");
    beepBuzzer();
  }

  // If tank is full, turn motor OFF
  else if (distance <= 4 && pumpState == true) {
    digitalWrite(PUMP, LOW);
    pumpState = false;
    Serial.println("Motor OFF");
    beepBuzzer();
  }

  // LED blinking when motor is ON
  if (pumpState == true) {
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
  } 
  else {
    digitalWrite(LED, LOW);
    delay(500);
  }
}