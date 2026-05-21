const int motionPin = 2;
const int ledPin = 8;
const int buzzerPin = 9;

unsigned long alarmStartTime = 0;
bool alarmActive = false;

const unsigned long alarmDuration = 3000; // alarm stays on for 3 seconds

void setup() {
  pinMode(motionPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.begin(9600);
  Serial.println("Motion alarm ready.");
}

void loop() {
  int sensorState = digitalRead(motionPin);

  // With INPUT_PULLUP:
  // HIGH = no motion / switch open
  // LOW = motion detected / switch closed
  if (sensorState == HIGH) {
    alarmActive = true;
    alarmStartTime = millis();

    Serial.println("Motion detected!");
  }

  if (alarmActive) {
    digitalWrite(ledPin, HIGH);

    // Beeping pattern
    digitalWrite(buzzerPin, HIGH);
    delay(100);
    digitalWrite(buzzerPin, LOW);
    delay(100);

    if (millis() - alarmStartTime >= alarmDuration) {
      alarmActive = false;
      digitalWrite(ledPin, LOW);
      digitalWrite(buzzerPin, LOW);
      Serial.println("Alarm reset.");
    }
  }
}