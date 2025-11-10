const int ledPin = 3;
const int buttonPin = 2;

int buttonState = 0;
int lastButtonState = 0;
int mode = 0;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
unsigned long previousMillis = 0;
int ledState = LOW;

void setup() {
  pinMode(ledPin, OUTPUT); 
  pinMode(buttonPin, INPUT);
}

void loop() {
  int reading = digitalRead(buttonPin);

  // Debounce the button
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == HIGH) {
        mode++;
        if (mode > 3) mode = 0; // Loop back to steady
      }
    }
  }

  lastButtonState = reading;

  // LED behavior based on mode
  switch (mode) {
    case 0: // Steady ON
      digitalWrite(ledPin, HIGH);
      break;
    case 1: // Slow blink
      blinkLED(1000); // 1 second interval
      break;
    case 2: // Medium blink
      blinkLED(500); // 0.5 second interval
      break;
    case 3: // Fast blink 
      blinkLED(200); // 0.2 second interval
      break;
  }
}

void blinkLED(unsigned long interval) {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}