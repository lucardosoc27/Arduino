#include <LedControl.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

int DIN = 12;
int CS =  11;
int CLK = 10;
LedControl lc = LedControl(DIN, CLK, CS, 1);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const byte JOY_X = A2;
const byte JOY_SW = 2; 
const byte buzzer = 8;

byte mascaraBola = B00000100;           
byte mascaraPlataforma = B00000111;     
byte zero = B00000000;                  

byte b1[8] = { B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000 };
byte b2[8] = { B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111 };
byte b3[8] = { B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000 };

int l = 2;    
int c = 3;    

int v = 0;    
int h = 0;    

int posPlataforma = 1;  

int tempoJogo = 200;    
int pontos = 0;         
bool jogoRodando = false; 

unsigned long tempoUltimaBola = 0;
unsigned long tempoUltimaPlataforma = 0;
const int velPlataforma = 70;

void setup() {
  lc.shutdown(0, false);
  lc.setIntensity(0, 1);
  lc.clearDisplay(0);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); 
  }
  display.setTextColor(SSD1306_WHITE);

  pinMode(buzzer, OUTPUT);  
  pinMode(JOY_SW, INPUT_PULLUP);      
  randomSeed(analogRead(A6));     
  
  atualizaOLED(2); 
}

void loop() {
  
  if (!jogoRodando) {
    if (digitalRead(JOY_SW) == LOW) { 
      resetJogo(); 
      jogoRodando = true;
      delay(200); 
    }
    return; 
  }

  unsigned long tempoAtual = millis();

  if (tempoAtual - tempoUltimaPlataforma >= velPlataforma) {
    leituraControle();    
    printTela();
    tempoUltimaPlataforma = tempoAtual;
  }

  if (tempoAtual - tempoUltimaBola >= tempoJogo) {
    
    if ( l == 7 && ( (posPlataforma == (c + 1) && h == 0) || (posPlataforma == (c - 3) && h == 1) ) ) { 
      quicaBolaQuina();
    } else {
      if ( l == 7 && ( c >= (posPlataforma + 3)  || c <= (posPlataforma - 1)  ) ) { 
        perdeuJogo();
      } else {
        moveBola();        
      }
    }
    
    if (jogoRodando) {
      printTela(); 

      tempoJogo = 200 - (pontos * 5);
      if (tempoJogo < 40) {
        tempoJogo = 40; 
      }
    }
    
    tempoUltimaBola = tempoAtual;
  }
}

void atualizaOLED(int estado) {
  display.clearDisplay();
  
  if (estado == 1) { 
    display.setTextSize(2);
    display.setCursor(10, 10);
    display.print("GAME OVER");
    display.setTextSize(1);
    display.setCursor(10, 40);
    display.print("Tente Novamente!");
    
  } else if (estado == 2) { 
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.print("Ping Pong");
    display.drawLine(0, 20, 128, 20, SSD1306_WHITE);
    
    display.setTextSize(1);
    display.setCursor(0, 35);
    display.print("Aperte o botao");
    display.setCursor(0, 45);
    display.print("para iniciar o jogo");
    
  } else { 
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.print("Ping Pong");
    display.drawLine(0, 20, 128, 20, SSD1306_WHITE);
    
    display.setTextSize(1);
    display.setCursor(0, 35);
    display.print("Pontos: ");
    
    display.setTextSize(2);
    display.setCursor(50, 30);
    display.print(pontos);
  }
  
  display.display();
}

void printTela() {
  b1[(l - 1)] = mascaraBola;
  b1[7] = mascaraPlataforma;
  printByte(0, b1);
}

void printByte(int lcd, byte caracter []) {
  for (int i = 0; i < 8; i++) {
    lc.setRow(lcd, i, caracter[i]);
  }
}

void quicaBolaQuina() {
  if (8 > c && c > 1 && h == 0) {
    mascaraBola >>= 1; c--;
  } else {
    if (8 > c && c > 1 && h == 1) {
      mascaraBola <<= 1; c++;
    } else {
      if (c == 1 && h == 1) {
        mascaraBola <<= 1; c++; h = 0;
      } else {
        if (c == 8 && h == 0) {
          mascaraBola >>= 1; c--; h = 1;
        }
      }
    }
  }

  b1[6] = zero;
  l = 6;
  v = 1;
  h = (h == 0) ? 1 : 0;

  pontos++;
  atualizaOLED(0); 
  somBola2();
}

void leituraControle() {
  int joyVal = analogRead(JOY_X);
  
  if (joyVal < 400 && posPlataforma < 6) {
    mascaraPlataforma <<= 1;
    posPlataforma++;
  }
  else if (joyVal > 600 && posPlataforma > 1) {
    mascaraPlataforma >>= 1;
    posPlataforma--;
  }
}

void moveBola() {
  if (8 > c && c > 1 && h == 0) {
    mascaraBola <<= 1; c++;
  } else {
    if (8 > c && c > 1 && h == 1) {
      mascaraBola >>= 1; c--;
    } else {
      if (c == 1 && h == 1) {
        mascaraBola <<= 1; c++; h = 0; somBola();
      } else {
        if (c == 8 && h == 0) {
          mascaraBola >>= 1; c--; h = 1; somBola();
        }
      }
    }
  }

  if (7 > l && l > 1 && v == 0) {
    b1[(l - 1)] = zero; l++;
  } else {
    if (7 > l && l > 1 && v == 1) {
      b1[(l - 1)] = zero; l--;
    } else {
      if (l == 1 && v == 1) {
        b1[(l - 1)] = zero; l++; v = 0; somBola();
      } else {
        if (l == 7 && v == 0) {
          b1[(l - 1)] = zero; l--; v = 1; 
          pontos++; 
          atualizaOLED(0); 
          somBola2();
        }
      }
    }
  }
}

void perdeuJogo() {
  if (h == 0) mascaraBola <<= 1;
  else mascaraBola >>= 1;
  
  mascaraBola |= mascaraPlataforma;
  b1[6] = zero;
  b1[7] = mascaraBola;
  printByte(0, b1);

  atualizaOLED(1);

  delay(300);   

  for (int i = 0; i < 10 ; i++) {
    printByte(0, b2);
    tone(buzzer, 1500);   
    delay (100);
    printByte(0, b3);
    tone(buzzer, 200);   
    delay (100);
  }
  noTone(buzzer);

  pontos = 0;
  tempoJogo = 200;
  
  jogoRodando = false; 
  atualizaOLED(2); 
  
  lc.clearDisplay(0);
}

void resetJogo() {
  c = random (2, 8); 
  switch (c) {
    case 1: mascaraBola = B00000001; break;
    case 2: mascaraBola = B00000010; break;
    case 3: mascaraBola = B00000100; break;
    case 4: mascaraBola = B00001000; break;
    case 5: mascaraBola = B00010000; break;
    case 6: mascaraBola = B00100000; break;
    case 7: mascaraBola = B01000000; break;
    case 8: mascaraBola = B10000000; break;
  }

  posPlataforma = 1;
  mascaraPlataforma = B00000111;

  h = 0; 
  zero = B00000000; 
  for(int i=0; i<8; i++) b1[i] = zero;

  l = 2; 
  v = 0; 

  pontos = 0;
  tempoJogo = 200;
  
  tempoUltimaBola = millis();
  tempoUltimaPlataforma = millis();
  
  atualizaOLED(0);
}

void somBola() {
  tone(buzzer, (850 + pontos * 5));  
  delay(20);                        
  tone(buzzer, (750 + pontos * 5));  
  delay(20);                        
  noTone(buzzer);                   
}

void somBola2() {
  tone(buzzer, (200 + pontos * 5));  
  delay(30);                        
  noTone(buzzer);                   
}