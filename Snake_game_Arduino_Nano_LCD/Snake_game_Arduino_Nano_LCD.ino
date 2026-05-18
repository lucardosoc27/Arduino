#include <LedControl.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define NUM_CONFETTI 20

byte confX[NUM_CONFETTI];
int8_t confY[NUM_CONFETTI];
byte confSpeed[NUM_CONFETTI];
unsigned long confettiTimer = 0;

const byte JOY_X = A2;
const byte JOY_Y = A3;
const byte JOY_SW = 2;

const byte BUZZER = 8;

const byte DIN_PIN = 12;
const byte CS_PIN  = 11;
const byte CLK_PIN = 10;

LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

const byte WIDTH = 8;
const byte HEIGHT = 8;
const byte MAX_TAIL = 64;

int8_t snakeX = 4, snakeY = 4;
int8_t foodX, foodY;

int8_t tailX[MAX_TAIL];
int8_t tailY[MAX_TAIL];

byte snakeSize = 1;

char direction = 'r';
char lastMovedDir = 'r';

bool gameOver = false;

byte currentPlayer = 1;
int playerScore[2] = {0,0}; 

bool showWinner = false;
byte winner = 0;

bool gameStarted = false; 

unsigned long lastMoveTime = 0;
int gameSpeed = 180;

bool eatSoundActive = false;
unsigned long eatTimer = 0;

bool gameOverAnimating = false;
unsigned long animTimer = 0;
int animDelay = 20;

int8_t leftB, rightB, topB, bottomB;
int8_t spiralX, spiralY;
byte spiralDir;
byte pixelsLit = 0;

byte goStep = 0;
byte goLoops = 0; 
unsigned long goTimer = 0;

int goMelody[] = {440, 392, 349, 330, 294};
int goDur[]    = {200, 200, 200, 200, 500}; 


bool playWinMusic = false;
byte winStep = 0;
unsigned long winTimer = 0;

int winMelody[] = {523, 659, 784, 1047};
int winDur[]    = {150, 150, 150, 400};
const byte WIN_NOTES = 4;

bool playTieMusic = false;
byte tieStep = 0;
unsigned long tieTimer = 0;

int tieMelody[] = {392, 330, 392, 330}; 
int tieDur[]    = {250, 250, 250, 500};
const byte TIE_NOTES = 4;

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(JOY_SW, INPUT_PULLUP);

  lc.shutdown(0, false);
  lc.setIntensity(0, 4);
  lc.clearDisplay(0);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while(true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  randomSeed(analogRead(A6)); 
  resetGame();
}

void loop() {
  if (digitalRead(JOY_SW) == LOW) {
    delay(150);
    currentPlayer = 1;
    playerScore[0] = 0;
    playerScore[1] = 0;
    resetGame();
  }

  if (showWinner) {
    handleWinMusic(); 
    handleTieMusic(); 
    updateDisplay();
    return;
  }

  if (gameOver) {
    handleGameOverAnimation();
    updateDisplay();
    return;
  }

  readJoystick();
  handleMovement();
  handleEatSound();
  updateDisplay();
}

void handleMovement() {
  if (millis() - lastMoveTime < gameSpeed) return;
  lastMoveTime = millis();

  int8_t nextX = snakeX;
  int8_t nextY = snakeY;

  if (direction == 'r') nextX++;
  if (direction == 'l') nextX--;
  if (direction == 'u') nextY--;
  if (direction == 'd') nextY++;

  if (nextX >= WIDTH) nextX = 0;
  if (nextX < 0) nextX = WIDTH - 1;
  if (nextY >= HEIGHT) nextY = 0;
  if (nextY < 0) nextY = HEIGHT - 1;

  for (byte i = 0; i < snakeSize; i++) {
    if (tailX[i] == nextX && tailY[i] == nextY) {
      gameOver = true;
      playerScore[currentPlayer - 1] = snakeSize - 1; 
      return;
    }
  }

  if (snakeSize > 0) {
    lc.setLed(0, tailY[snakeSize - 1], tailX[snakeSize - 1], false);
  }

  for (byte i = snakeSize - 1; i > 0; i--) {
    tailX[i] = tailX[i - 1];
    tailY[i] = tailY[i - 1];
  }

  tailX[0] = snakeX;
  tailY[0] = snakeY;

  snakeX = nextX;
  snakeY = nextY;

  lastMovedDir = direction;

  if (snakeX == foodX && snakeY == foodY) {
    if (snakeSize < MAX_TAIL - 1) snakeSize++;
    eatSoundActive = true;
    eatTimer = millis();
    tone(BUZZER, 698);
    spawnFood();
    if (gameSpeed > 90) gameSpeed -= 5;
  }

  lc.setLed(0, snakeY, snakeX, true);
  lc.setLed(0, foodY, foodX, true);
}

void readJoystick() {
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);
  if (!gameStarted && (x > 600 || x < 400 || y > 600 || y < 400)) {
    gameStarted = true;
  }
  if (x > 600 && lastMovedDir != 'l') direction = 'r';
  else if (x < 400 && lastMovedDir != 'r') direction = 'l';
  else if (y > 600 && lastMovedDir != 'u') direction = 'd';
  else if (y < 400 && lastMovedDir != 'd') direction = 'u';
}

void handleEatSound() {
  if (!eatSoundActive) return;
  if (millis() - eatTimer > 30 && millis() < eatTimer + 70) {
    tone(BUZZER, 1175);
  }
  if (millis() - eatTimer > 80) {
    noTone(BUZZER);
    eatSoundActive = false;
  }
}

void handleWinMusic() {
  if (!playWinMusic) return;
  if (millis() - winTimer >= winDur[winStep]) {
    winStep++;
    if (winStep < WIN_NOTES) {
      tone(BUZZER, winMelody[winStep]);
      winTimer = millis();
    } else {
      noTone(BUZZER);
      playWinMusic = false;
    }
  }
}

void handleTieMusic() {
  if (!playTieMusic) return;
  if (millis() - tieTimer >= tieDur[tieStep]) {
    tieStep++;
    if (tieStep < TIE_NOTES) {
      tone(BUZZER, tieMelody[tieStep]);
      tieTimer = millis();
    } else {
      noTone(BUZZER);
      playTieMusic = false;
    }
  }
}

void handleGameOverAnimation() {
  if (!gameOverAnimating) {
    gameOverAnimating = true;
    leftB = 3; rightB = 4; topB = 3; bottomB = 4;
    spiralX = 3; spiralY = 3; spiralDir = 0;
    pixelsLit = 0;
    goStep = 0;
    goLoops = 0; 
    goTimer = millis();
    lc.clearDisplay(0);
    tone(BUZZER, goMelody[0]); 
  }

  if (goLoops < 2) {
    if (millis() - goTimer >= goDur[goStep]) {
      goTimer = millis();
      goStep++;
      if (goStep >= 5) {
        goStep = 0;
        goLoops++;
        if (goLoops >= 2) noTone(BUZZER);
        else tone(BUZZER, goMelody[goStep]);
      } else {
        tone(BUZZER, goMelody[goStep]);
      }
    }
  }

  if (millis() - animTimer > animDelay) {
    lc.setLed(0, spiralY, spiralX, true);
    animTimer = millis();
    pixelsLit++;
    switch (spiralDir) {
      case 0: spiralX++; if (spiralX > rightB){ spiralX=rightB; spiralDir=1; bottomB++; spiralY++; } break;
      case 1: spiralY++; if (spiralY > bottomB){ spiralY=bottomB; spiralDir=2; leftB--; spiralX--; } break;
      case 2: spiralX--; if (spiralX < leftB){ spiralX=leftB; spiralDir=3; topB--; spiralY--; } break;
      case 3: spiralY--; if (spiralY < topB){ spiralY=topB; spiralDir=0; rightB++; spiralX++; } break;
    }

    if (pixelsLit >= WIDTH * HEIGHT) {
      noTone(BUZZER);
      delay(500);
      if (currentPlayer == 1) {
        currentPlayer = 2;
        resetGame();
      } else {
        if (playerScore[0] > playerScore[1]) winner = 1;
        else if (playerScore[1] > playerScore[0]) winner = 2;
        else winner = 0;

        for (byte i = 0; i < NUM_CONFETTI; i++) {
          confX[i] = random(0, SCREEN_WIDTH);
          confY[i] = random(-64, 0); 
          confSpeed[i] = random(1, 4); 
        }
        
        
        if (winner != 0) { 
          playWinMusic = true;
          winStep = 0;
          winTimer = millis();
          tone(BUZZER, winMelody[0]); 
        } else {
          playTieMusic = true;
          tieStep = 0;
          tieTimer = millis();
          tone(BUZZER, tieMelody[0]); 
        }
        
        showWinner = true;
      }
    }
  }
}

void updateDisplay() {
  if (showWinner) {
    if (millis() - confettiTimer > 30) {
      confettiTimer = millis();
      display.clearDisplay();
      for (byte i = 0; i < NUM_CONFETTI; i++) {
        display.drawLine(confX[i], confY[i], confX[i], confY[i] + 3, WHITE);
        confY[i] += confSpeed[i];
        if (confY[i] > SCREEN_HEIGHT) {
          confY[i] = random(-10, 0);
          confX[i] = random(0, SCREEN_WIDTH);
        }
      }
      display.setTextColor(WHITE, BLACK);
      if (winner == 0) {
        display.setTextSize(2);
        display.setCursor(25, 30);
        display.println("EMPATE!");
      } else {
        display.setTextSize(1);
        display.setCursor(35, 20); 
        display.print("VENCEDOR:");
        display.setTextSize(2);
        display.setCursor(15, 35);
        display.print("JOGADOR ");
        display.print(winner);
      }
      display.display();
    }
    return;
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  int currentScore = snakeSize - 1;
  display.setTextSize(1);
  display.setCursor(35, 20);
  display.print("JOGADOR ");
  display.print(currentPlayer);
  display.setTextSize(2);
  if (currentScore < 10) display.setCursor(55, 35); 
  else display.setCursor(48, 35);
  display.print(currentScore);
  display.display();
}

void spawnFood() {
  bool valid = false;
  while (!valid) {
    valid = true;
    foodX = random(0, WIDTH);
    foodY = random(0, HEIGHT);
    for (byte i = 0; i < snakeSize; i++) {
      if (tailX[i] == foodX && tailY[i] == foodY) valid = false;
    }
  }
}

void resetGame() {
  noTone(BUZZER);
  playWinMusic = false;
  playTieMusic = false; 
  lc.clearDisplay(0);
  snakeX = 4; snakeY = 4; snakeSize = 1;
  direction = 'r'; lastMovedDir = 'r';
  gameOver = false; gameOverAnimating = false;
  goLoops = 0; 
  gameStarted = false; 
  showWinner = false;
  gameSpeed = 180;
  spawnFood();
  lc.setLed(0, snakeY, snakeX, true);
  lc.setLed(0, foodY, foodX, true);
}