#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo servo1;

char* password = "123";
int caracteres = 3;

const int ledVermelho = 11;
const int ledVerde = 12;
const int Pin_Servo = 10;
const int buzzer = 13; 

int posicao = 0;

const byte N_Lin = 4;
const byte N_Col = 4;

char m_tec[N_Lin][N_Col] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte Pin_Lin[N_Lin] = {9, 8, 7, 6};
byte Pin_Col[N_Col] = {5, 4, 3, 2};

Keypad tec = Keypad(makeKeymap(m_tec), Pin_Lin, Pin_Col, N_Lin, N_Col);

void setup() {
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(buzzer, OUTPUT); // 🔊

  servo1.attach(Pin_Servo);
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.backlight();

  trancada();
  servo1.write(90);
}

void loop() {
  char key = tec.getKey();

  if (key != NO_KEY) {

    if (key == '*' || key == '#') {
      posicao = 0;
      trancada();
    }
    else if (key == password[posicao]) {
      posicao++;
    }
    else {
      
      posicao = 0;
      trancada();
    }

    if (posicao == caracteres) {
      destrancada();
      posicao = 0;
    }
  }

  delay(100);
}

void trancada() {
  digitalWrite(ledVermelho, HIGH);
  digitalWrite(ledVerde, LOW);
  servo1.write(90);

  Serial.println("PORTA TRANCADA");

  // 🔊 som grave
  tone(buzzer, 500);
  delay(200);
  noTone(buzzer);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Status: TRANCADA");
  lcd.setCursor(0, 1);
  lcd.print("Digite a senha:");
}

void destrancada() {
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledVermelho, LOW);
  servo1.write(180);

  Serial.println("PORTA ABERTA");


  tone(buzzer, 1000);
  delay(200);
  noTone(buzzer);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Status: ABERTA");
  lcd.setCursor(0, 1);
  lcd.print("Senha correta!");
}