const int led1 = 11;
const int led2 = 12;
const int button1 = 7;
const int button2 = 6;
const int buzzer = 10;
const int RANDOM_SEED_PIN = A0;

const int LEFT = 1;
const int RIGHT = 0;
const int NO_PRESS = -1;

const int MAX_SEQUENCE_LENGTH = 50;

const unsigned long LIGHT_ON_TIME = 250;
const unsigned long GAP_BETWEEN_LIGHTS = 250;
const unsigned long RESPONSE_TIME_LIMIT = 3000;
const unsigned long DEBOUNCE_TIME = 50;
const unsigned long PAUSE_BETWEEN_LEVELS = 1000;

const int SEQUENCE_BEEP_FREQ = 1000;
const int BUTTON_BEEP_FREQ = 3000;
const int ERROR_FREQ = 250;
const int ERROR_DURATION = 1000;

int ledPinFor(int side) {
  if (side == LEFT) {
    return led1;
  }
  return led2;
}

char letterFor(int side) {
  if (side == LEFT) {
    return 'L';
  }
  return 'R';
}

void playIntroTune() {
  tone(buzzer, 500, 500);
  delay(550);
  tone(buzzer, 500, 500);
  delay(550);
  tone(buzzer, 1000, 250);
  delay(300);
  tone(buzzer, 2000, 250);
  delay(300);
}

void playSuccessSound() {
  tone(buzzer, 2000, 100);
  delay(150);
  tone(buzzer, 3000, 150);
  delay(200);
}

void playErrorSound() {
  tone(buzzer, ERROR_FREQ, ERROR_DURATION);
  delay(ERROR_DURATION);
}

void playGameOverTune() {
  tone(buzzer, 2000, 250);
  delay(300);
  tone(buzzer, 1000, 250);
  delay(300);
  tone(buzzer, 500, 250);
  delay(300);
  tone(buzzer, 250, 600);
  delay(650);
}

void flashLed(int side) {
  int ledPin = ledPinFor(side);
  digitalWrite(ledPin, HIGH);
  tone(buzzer, SEQUENCE_BEEP_FREQ, LIGHT_ON_TIME);
  delay(LIGHT_ON_TIME);
  digitalWrite(ledPin, LOW);
  delay(GAP_BETWEEN_LIGHTS);
}

void showSequence(const int sequence[], int length) {
  Serial.print("LED sequence: ");
  for (int i = 0; i < length; i++) {
    Serial.print(letterFor(sequence[i]));
    flashLed(sequence[i]);
  }
  Serial.print("\n");
}

bool isPressed(int buttonPin) {
  return digitalRead(buttonPin) == LOW;
}

void handlePress(int side, int buttonPin) {
  int ledPin = ledPinFor(side);
  digitalWrite(ledPin, HIGH);
  tone(buzzer, BUTTON_BEEP_FREQ);

  while (isPressed(buttonPin)) {
  }

  noTone(buzzer);
  digitalWrite(ledPin, LOW);
  delay(DEBOUNCE_TIME);
}

int waitForPress(unsigned long timeLimit) {
  unsigned long startTime = millis();

  while (millis() - startTime < timeLimit) {
    if (isPressed(button1)) {
      handlePress(LEFT, button1);
      return LEFT;
    }
    if (isPressed(button2)) {
      handlePress(RIGHT, button2);
      return RIGHT;
    }
  }
  return NO_PRESS;
}

bool checkPlayer(const int sequence[], int length) {
  Serial.print("You pressed: ");

  for (int pressIndex = 0; pressIndex < length; pressIndex++) {
    int pressed = waitForPress(RESPONSE_TIME_LIMIT);

    if (pressed == NO_PRESS) {
      Serial.print("\nToo slow! Game Over!\n");
      return false;
    }

    Serial.print(letterFor(pressed));

    if (pressed != sequence[pressIndex]) {
      Serial.print("\nWrong! Game Over!\n");
      playErrorSound();
      return false;
    }
  }

  Serial.print("\n");
  return true;
}

void setup() {
  Serial.begin(9600);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
  randomSeed(analogRead(RANDOM_SEED_PIN));
}

void loop() {
  static int sequence[MAX_SEQUENCE_LENGTH];
  static int level = 0;

  if (level == 0) {
    Serial.print("Game starting...\n\n");
    playIntroTune();
    delay(PAUSE_BETWEEN_LEVELS);
  }

  sequence[level] = random(2);
  level++;

  Serial.print("Level ");
  Serial.print(level);
  Serial.print(":\n");

  showSequence(sequence, level);

  bool loss = !checkPlayer(sequence, level);

  if (!loss && level < MAX_SEQUENCE_LENGTH) {
    Serial.print("Correct! Move to Level ");
    Serial.print(level + 1);
    Serial.print("!\n\n");
    playSuccessSound();
    delay(PAUSE_BETWEEN_LEVELS);
    return;
  }

  playGameOverTune();
  Serial.print("Press any button to play again.\n\n");
  while (waitForPress(RESPONSE_TIME_LIMIT) == NO_PRESS) {
  }
  level = 0;
}

