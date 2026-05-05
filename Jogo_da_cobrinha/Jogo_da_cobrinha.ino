#include <LedControl.h>

/* =========================
   PINOS
========================= */
const byte JOY_X = A0;
const byte JOY_Y = A1;
const byte BUZZER = 8;

const byte DIN_PIN = 12;
const byte CS_PIN  = 11;
const byte CLK_PIN = 10;

/* =========================
   NOTAS
========================= */
#define NOTE_C5 523
#define NOTE_F5 698
#define NOTE_D6 1175

LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

/* =========================
   JOGO
========================= */
const byte WIDTH = 8;
const byte HEIGHT = 8;
const byte MAX_TAIL = 64;

int snakeX = 4, snakeY = 4;
int foodX, foodY;

int tailX[MAX_TAIL];
int tailY[MAX_TAIL];

int snakeSize = 1;

char direction = 'r';
char lastMovedDir = 'r';

bool gameOver = false;

/* =========================
   TIMERS
========================= */
unsigned long lastMoveTime = 0;
int gameSpeed = 250;

/* ===== SOM COMER ===== */
bool eatSoundActive = false;
unsigned long eatTimer = 0;

/* ===== GAME OVER ===== */
int goStep = 0;
unsigned long goTimer = 0;

int goMelody[] = {523, 494, 440, 392, 262};
int goDur[]    = {150, 150, 150, 150, 400};

/* =========================
   SETUP
========================= */
void setup() {
  pinMode(BUZZER, OUTPUT);

  lc.shutdown(0, false);
  lc.setIntensity(0, 4);
  lc.clearDisplay(0);

  randomSeed(analogRead(A5));
  resetGame();
}

/* =========================
   LOOP
========================= */
void loop() {

  if (gameOver) {
    handleGameOver();
    return;
  }

  readJoystick();
  handleMovement();
  handleEatSound();
}

/* =========================
   MOVIMENTO
========================= */
void handleMovement() {

  if (millis() - lastMoveTime < gameSpeed) return;
  lastMoveTime = millis();

  // 🔴 apaga o último pixel da cauda (ANTES de mover)
  if (snakeSize > 0) {
    lc.setLed(0, tailY[snakeSize - 1], tailX[snakeSize - 1], false);
  }

  // mover cauda
  for (int i = snakeSize - 1; i > 0; i--) {
    tailX[i] = tailX[i - 1];
    tailY[i] = tailY[i - 1];
  }

  tailX[0] = snakeX;
  tailY[0] = snakeY;

  // mover cabeça
  if (direction == 'r') snakeX++;
  if (direction == 'l') snakeX--;
  if (direction == 'u') snakeY--;
  if (direction == 'd') snakeY++;

  lastMovedDir = direction;

  // bordas
  if (snakeX >= WIDTH) snakeX = 0;
  if (snakeX < 0) snakeX = WIDTH - 1;
  if (snakeY >= HEIGHT) snakeY = 0;
  if (snakeY < 0) snakeY = HEIGHT - 1;

  // colisão
  for (int i = 1; i < snakeSize; i++) {
    if (tailX[i] == snakeX && tailY[i] == snakeY) {
      gameOver = true;
      return;
    }
  }

  // comida
  if (snakeX == foodX && snakeY == foodY) {

    if (snakeSize < MAX_TAIL - 1) snakeSize++;

    eatSoundActive = true;
    eatTimer = millis();
    tone(BUZZER, NOTE_F5);

    spawnFood();

    if (gameSpeed > 100) gameSpeed -= 5;
  }

  // 🔵 desenha cabeça nova
  lc.setLed(0, snakeY, snakeX, true);

  // 🔵 garante comida visível
  lc.setLed(0, foodY, foodX, true);
}

/* =========================
   SOM COMER
========================= */
void handleEatSound() {

  if (!eatSoundActive) return;

  if (millis() - eatTimer > 30 && millis() - eatTimer < 70) {
    tone(BUZZER, NOTE_D6);
  }

  if (millis() - eatTimer > 80) {
    noTone(BUZZER);
    eatSoundActive = false;
  }
}

/* =========================
   GAME OVER
========================= */
void handleGameOver() {

  if (millis() - goTimer >= goDur[goStep]) {

    tone(BUZZER, goMelody[goStep]);

    goTimer = millis();
    goStep++;

    if (goStep >= 5) {
      noTone(BUZZER);
      resetGame();
      goStep = 0;
    }
  }
}

/* =========================
   JOYSTICK
========================= */
void readJoystick() {

  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  if (x > 600 && lastMovedDir != 'l') direction = 'r';
  else if (x < 400 && lastMovedDir != 'r') direction = 'l';
  else if (y > 600 && lastMovedDir != 'u') direction = 'd';
  else if (y < 400 && lastMovedDir != 'd') direction = 'u';
}

/* =========================
   COMIDA
========================= */
void spawnFood() {

  bool valid = false;

  while (!valid) {

    valid = true;

    foodX = random(0, WIDTH);
    foodY = random(0, HEIGHT);

    if (foodX == snakeX && foodY == snakeY) valid = false;

    for (int i = 0; i < snakeSize; i++) {
      if (tailX[i] == foodX && tailY[i] == foodY) {
        valid = false;
      }
    }
  }
}

/* =========================
   RESET
========================= */
void resetGame() {

  lc.clearDisplay(0);

  snakeX = 4;
  snakeY = 4;
  snakeSize = 1;

  direction = 'r';
  lastMovedDir = 'r';

  gameOver = false;
  gameSpeed = 180;

  spawnFood();

  // desenha estado inicial
  lc.setLed(0, snakeY, snakeX, true);
  lc.setLed(0, foodY, foodX, true);
}