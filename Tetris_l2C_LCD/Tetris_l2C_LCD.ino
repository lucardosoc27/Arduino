#include <LedControl.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================================
// PINOS
// ================================
int DIN = 12;
int CS  = 11;
int CLK = 10;

// 4 matrizes MAX7219
LedControl lc = LedControl(DIN, CLK, CS, 4);

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Joystick + botão + buzzer
const byte JOY_X  = A3;
const byte JOY_Y  = A2;
const byte JOY_SW = 2;
const byte buzzer = 8;

// ================================
// TABULEIRO
// ================================
byte board[32] = {0};

const byte pecas[7][4] = {
  { B0000, B1111, B0000, B0000 }, // I
  { B0110, B0110, B0000, B0000 }, // O
  { B0100, B0111, B0000, B0000 }, // J
  { B0010, B0111, B0000, B0000 }, // L
  { B0011, B0110, B0000, B0000 }, // S
  { B0110, B0011, B0000, B0000 }, // Z
  { B0010, B0111, B0000, B0000 }  // T
};

byte pecaAtual[4];

int pecaX = 2;
int pecaY = 0;

int pontos = 0;
int nivel = 1;

bool jogoRodando = false;

// ================================
// TEMPORIZADORES
// ================================
unsigned long tempoUltimaQueda = 0;
unsigned long tempoUltimoAumentoTempo = 0; // Aumento de velocidade a cada 10s
unsigned long tempoUltimoMovX = 0;         // Cronômetro suave para os lados
unsigned long tempoUltimaRotacao = 0;      // Cronômetro suave para girar

int velocidadeJogo = 250;

// ================================
// SETUP
// ================================
void setup() {
  for (int i = 0; i < 4; i++) {
    lc.shutdown(i, false);
    lc.setIntensity(i, 2);
    lc.clearDisplay(i);
  }

  lcd.init();
  lcd.backlight();

  pinMode(buzzer, OUTPUT);
  pinMode(JOY_SW, INPUT_PULLUP);

  randomSeed(analogRead(A6));

  atualizaLCD(2);
}

// ================================
// LOOP
// ================================
void loop() {
  if (!jogoRodando) {
    if (digitalRead(JOY_SW) == LOW) {
      resetJogo();
      jogoRodando = true;
      delay(100);
    }
    return;
  }

  unsigned long tempoAtual = millis();

  // Aumenta a velocidade baseada no tempo (a cada 10 segundos de sobrevivência)
  if (tempoAtual - tempoUltimoAumentoTempo >= 10000) {
    velocidadeJogo = max(80, velocidadeJogo - 15); 
    tempoUltimoAumentoTempo = tempoAtual;
  }

  leituraControle(tempoAtual);

  // Queda normal controlada pela gravidade
  // Precisamos chamar millis() de novo aqui pois a leituraControle pode ter usado delay
  if (millis() - tempoUltimaQueda >= velocidadeJogo) {
    if (!movePeca(0, 1)) {
      fixaPeca();
      verificaLinhas();
      novaPeca();

      if (!posicaoValida(pecaAtual, pecaX, pecaY)) {
        perdeuJogo();
      }
    }

    tempoUltimaQueda = millis();
    desenhaTela();
  }
}

// ================================
// CONTROLE JOYSTICK
// ================================
void leituraControle(unsigned long tempoAtual) {
  int joyX = analogRead(JOY_X);
  int joyY = analogRead(JOY_Y);
  bool mudou = false;

  // 1. ESQUERDA / DIREITA (Milis para movimento liso e contínuo)
  if (joyX < 400 || joyX > 600) {
    if (tempoAtual - tempoUltimoMovX >= 100) { 
      if (joyX < 400 && movePeca(-1, 0)) {
        mudou = true;
        somMovimento();
      } 
      else if (joyX > 600 && movePeca(1, 0)) {
        mudou = true;
        somMovimento();
      }
      tempoUltimoMovX = tempoAtual; 
    }
  } else {
    tempoUltimoMovX = 0; 
  }

  // 2. ROTAÇÃO - CIMA (Milis para não girar rápido demais)
  if (joyY < 400) {
    if (tempoAtual - tempoUltimaRotacao >= 200) {
      rotacionaPeca();
      mudou = true;
      somMovimento();
      tempoUltimaRotacao = tempoAtual;
    }
  } else {
    tempoUltimaRotacao = 0;
  }

  // 3. QUEDA RÁPIDA - BAIXO (A sua lógica com delay, que funciona perfeitamente!)
  if (joyY > 600) {
    for (int i = 0; i < 2; i++) {
      if (movePeca(0, 1)) {
        mudou = true;
        somMovimento();
      } else {
        break;
      }
    }
    
    // Atualiza o relógio da gravidade para não haver conflito com o loop principal
    tempoUltimaQueda = millis() - (velocidadeJogo - 180);
    delay(5); 
  }

  if (mudou) {
    desenhaTela();
  }
}

// ================================
// MOVIMENTO
// ================================
bool movePeca(int movX, int movY) {
  if (posicaoValida(pecaAtual, pecaX + movX, pecaY + movY)) {
    pecaX += movX;
    pecaY += movY;
    return true;
  }
  return false;
}

void rotacionaPeca() {
  byte temp[4] = {0, 0, 0, 0};

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (bitRead(pecaAtual[i], 3 - j)) {
        bitSet(temp[j], i);
      }
    }
  }

  if (posicaoValida(temp, pecaX, pecaY)) {
    for (int i = 0; i < 4; i++) {
      pecaAtual[i] = temp[i];
    }
  }
}

bool posicaoValida(byte formato[4], int posX, int posY) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (bitRead(formato[i], 3 - j)) {
        int telaX = posX + j;
        int telaY = posY + i;

        if (telaX < 0 || telaX > 7 || telaY > 31) {
          return false;
        }

        if (telaY >= 0 && bitRead(board[telaY], 7 - telaX)) {
          return false;
        }
      }
    }
  }
  return true;
}

// ================================
// FIXAR PEÇA
// ================================
void fixaPeca() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (bitRead(pecaAtual[i], 3 - j)) {
        int telaX = pecaX + j;
        int telaY = pecaY + i;

        if (telaY >= 0 && telaY < 32) {
          bitSet(board[telaY], 7 - telaX);
        }
      }
    }
  }

  somEncaixe();
}

// ================================
// LINHAS
// ================================
void verificaLinhas() {
  int linhasCompletas = 0;

  for (int i = 31; i >= 0; i--) {
    if (board[i] == B11111111) {
      linhasCompletas++;

      for (int k = i; k > 0; k--) {
        board[k] = board[k - 1];
      }

      board[0] = 0;
      i++;
    }
  }

  if (linhasCompletas > 0) {
    somPonto();

    pontos += (linhasCompletas * 10) * nivel;

    if (pontos >= nivel * 30) {
      nivel++;
      velocidadeJogo = max(80, velocidadeJogo - 30); 
    }

    atualizaLCD(0);
  }
}

// ================================
// NOVA PEÇA
// ================================
void novaPeca() {
  int r = random(0, 7);

  for (int i = 0; i < 4; i++) {
    pecaAtual[i] = pecas[r][i];
  }

  pecaX = 2;
  pecaY = 0;
}

// ================================
// DESENHO MATRIZ
// ================================
void desenhaTela() {
  byte telaTemp[32];

  for (int i = 0; i < 32; i++) {
    telaTemp[i] = board[i];
  }

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (bitRead(pecaAtual[i], 3 - j)) {
        int tX = pecaX + j;
        int tY = pecaY + i;

        if (tY >= 0 && tY < 32 && tX >= 0 && tX < 8) {
          bitSet(telaTemp[tY], 7 - tX);
        }
      }
    }
  }

  for (int m = 0; m < 4; m++) {
    int matrizFisica = 3 - m;

    for (int y = 0; y < 8; y++) {
      int yLogico = (m * 8) + y;
      byte linha = telaTemp[yLogico];

      lc.setColumn(matrizFisica, y, linha);
    }
  }
}

// ================================
// LCD
// ================================
void atualizaLCD(int estado) {
  lcd.clear();

  // GAME OVER
  if (estado == 1) {
    lcd.setCursor(3, 0);
    lcd.print("GAME OVER!");

    lcd.setCursor(1, 1);
    lcd.print("Pontuacao: ");
    lcd.print(pontos);
  }

  // TELA INICIAL
  else if (estado == 2) {
    lcd.setCursor(1, 0);
    lcd.print("    TETRIS");

    lcd.setCursor(1, 1);
    lcd.print("Aperte o botao");
  }

  // DURANTE O JOGO
  else {
    lcd.setCursor(0, 0);
    lcd.print("Pontuacao: ");
    lcd.print(pontos);
  }
}

// ================================
// RESET
// ================================
void resetJogo() {
  for (int i = 0; i < 32; i++) {
    board[i] = 0;
  }

  pontos = 0;
  nivel = 1;
  velocidadeJogo = 250;
  tempoUltimoAumentoTempo = millis();

  novaPeca();
  atualizaLCD(0);
  desenhaTela();
}

// ================================
// SONS
// ================================
void perdeuJogo() {
  jogoRodando = false;
  atualizaLCD(1);

  tone(buzzer, 600, 200);
  delay(250);

  tone(buzzer, 500, 200);
  delay(250);

  tone(buzzer, 400, 250);
  delay(300);

  tone(buzzer, 250, 500);
  delay(550);

  noTone(buzzer);
}

void somMovimento() {
  tone(buzzer, 800, 20);
}

void somEncaixe() {
  tone(buzzer, 400, 50);
}

void somPonto() {
  tone(buzzer, 1200, 100);
  delay(100);
  tone(buzzer, 1500, 150);
}