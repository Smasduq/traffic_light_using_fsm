#include <Arduino.h>

int red = 17;
int green = 8;
int yellow = 7;
int switchPin = 5;

unsigned long previousMillis = 0;
unsigned long currentMillis;
unsigned long greenInterval = 5000;
unsigned long yellowInterval = 2000;
unsigned long redInterval = 5000;

enum State { RED, GREEN, YELLOW, PIN};

State currentState = RED;
State previousState = RED;

void setup() {
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(switchPin, INPUT_PULLUP);
}

void loop() {
  currentMillis = millis();

  switch (currentState) {
    case RED:
      digitalWrite(green, LOW);
      digitalWrite(yellow, LOW);
      digitalWrite(red, HIGH);
      if (currentMillis - previousMillis >= redInterval) {
        previousMillis = currentMillis;
        currentState = GREEN;
      } 
      break;
    case GREEN:
      digitalWrite(red, LOW);
      digitalWrite(yellow, LOW);
      digitalWrite(green, HIGH);

      if (digitalRead(switchPin) == LOW) {
        currentState = PIN;
        previousState = GREEN;
      } else {
        if (currentMillis - previousMillis >= greenInterval) {
          previousMillis = currentMillis;
          currentState = YELLOW;
        } 
      }
      break;
    case YELLOW:
      digitalWrite(red, LOW);
      digitalWrite(green, LOW);
      digitalWrite(yellow, HIGH);

      if (digitalRead(switchPin) == LOW) {
        currentState = PIN;
        previousState = YELLOW;
      } else {
        if (currentMillis - previousMillis >= yellowInterval) {
          previousMillis = currentMillis;
          currentState = RED;
        } 
      }

      break;
    case PIN:
      if (digitalRead(switchPin) == LOW) {
        digitalWrite(red, HIGH);
        digitalWrite(green, LOW);
        digitalWrite(yellow, LOW);
      } else {
        currentState = previousState;
      }
  }

}