#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN);

const int ledVermelho = 7;
const int ledVerde = 4;
const int pinBuzzer = 5;
const int pinServo = 6;

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo1;

String idCartaoAbrir = "4C FA 01 04";
String idTagFechar   = "AE 70 C8 01";


void setup() {
  Serial.begin(9600);
  SPI.begin();         
  mfrc522.PCD_Init();

  pinMode(ledVermelho, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  servo1.attach(pinServo);
  
  lcd.init();
  lcd.backlight();
  
  Serial.println("Sistema Iniciado!");
  Serial.println("Aguardando leitura...");
  
  
  trancada();
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  String tagLida = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    tagLida.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    tagLida.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  tagLida.toUpperCase();
  tagLida = tagLida.substring(1); 
  tagLida.trim();

  Serial.print("ID Lido agora: ");
  Serial.println(tagLida);

  if (tagLida == idCartaoAbrir) {
    Serial.println("Comando: ABRIR PORTA");
    destrancada(); 
  } 
  else if (tagLida == idTagFechar) {
    Serial.println("Comando: FECHAR PORTA");
    trancada(); 
  } 
  else {
    Serial.println("Comando: ACESSO NEGADO");
    acessoNegado(); 
  }
  
  delay(1000); 
}

void trancada() {
  digitalWrite(ledVermelho, HIGH);
  digitalWrite(ledVerde, LOW);
  servo1.write(90); 
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PORTA: FECHADA");
  lcd.setCursor(0, 1);
  lcd.print("Passe o Cartao");
  
  tone(pinBuzzer, 400, 150);
  delay(200);
  tone(pinBuzzer, 400, 150);
}

void destrancada() {
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledVermelho, LOW);
  servo1.write(180); 
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PORTA: ABERTA");
  lcd.setCursor(0, 1);
  lcd.print("Passe a Tag");
  
  tone(pinBuzzer, 1200, 150);
  delay(200);
  tone(pinBuzzer, 1500, 150);
}

void acessoNegado() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACESSO NEGADO!");
  lcd.setCursor(0, 1);
  lcd.print("ID Desconhecido");
  
  for(int i=0; i<3; i++){
    digitalWrite(ledVermelho, LOW);
    tone(pinBuzzer, 300, 100);
    delay(150);
    digitalWrite(ledVermelho, HIGH);
    delay(150);
  }
  
  delay(1000);
  if (digitalRead(ledVerde) == HIGH) {
    destrancada();
  } else {
    trancada();
  }
}