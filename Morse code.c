#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

const int buttonPin = 2;
const int buzzerPin = 3;

// Timing constants (ms)
const unsigned long DOT_TIME       = 300;
const unsigned long SPACE_TIME     = 1200;
const unsigned long BACKSPACE_TIME = 2000;
const unsigned long LETTER_GAP     = 1000;

unsigned long pressTime = 0;
unsigned long releaseTime = 0;

String currentMorse = "";
String sentence = "";

// Morse table A–Z
const char* letterMorse[26] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
  "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
  "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// Morse table 0–9
const char* numberMorse[10] = {
  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("Morse Ready");
}

void loop() {

  // BUTTON PRESS
  if (digitalRead(buttonPin) == LOW) {
    pressTime = millis();
    tone(buzzerPin, 1000);

    while (digitalRead(buttonPin) == LOW);
    noTone(buzzerPin);

    releaseTime = millis();
    unsigned long duration = releaseTime - pressTime;

    // BACKSPACE
    if (duration >= BACKSPACE_TIME) {
      handleBackspace();
      return;
    }

    // SPACE (manual)
    if (duration >= SPACE_TIME) {
      sentence += ' ';
      displaySentence();
      tone(buzzerPin, 600, 150);
      return;
    }

    // DOT or DASH
    if (duration < DOT_TIME) {
      currentMorse += ".";
    } else {
      currentMorse += "-";
    }

    displayMorse();
  }

  // LETTER / NUMBER END
  if (currentMorse.length() > 0 && millis() - releaseTime >= LETTER_GAP) {
    char decoded = decodeMorse(currentMorse);
    sentence += decoded;
    currentMorse = "";

    displaySentence();
    delay(200);
  }
}

// ---------------- FUNCTIONS ----------------

char decodeMorse(String code) {
  // Check letters A–Z
  for (int i = 0; i < 26; i++) {
    if (code == letterMorse[i]) {
      return char('A' + i);
    }
  }

  // Check numbers 0–9
  for (int i = 0; i < 10; i++) {
    if (code == numberMorse[i]) {
      return char('0' + i);
    }
  }

  return '?';
}

void handleBackspace() {
  if (sentence.length() > 0) {
    sentence.remove(sentence.length() - 1);
    tone(buzzerPin, 300, 200);
    displaySentence();
  }
  currentMorse = "";
}

void displayMorse() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Morse:");
  lcd.setCursor(0, 1);
  lcd.print(currentMorse);
}

void displaySentence() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Text:");

  if (sentence.length() <= 16) {
    lcd.setCursor(0, 1);
    lcd.print(sentence);
  } else {
    lcd.setCursor(0, 1);
    lcd.print(sentence.substring(sentence.length() - 16));
  }
}
