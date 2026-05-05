#include<Keypad.h>

const byte Rows = 4;
const byte Cols = 4;

char rowscols [Rows] [Cols] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'},
};

byte rowsPins[Rows] = {9,8,7,6};
byte colPins[Cols] = {5,4,3,2};

Keypad customKeypad = Keypad (makeKeymap (rowscols), rowsPins, colPins, Rows, Cols);

const int pinoLED = 13;

void setup () {
  pinMode(pinoLED, OUTPUT);
  Serial.begin(9600); 
}

void loop () {
  char leitura_teclas = customKeypad.getKey();

  if (leitura_teclas) {
   
    if (leitura_teclas == 'B') {
      digitalWrite(pinoLED, HIGH);
    }
   
    else if (leitura_teclas == 'D') {
      digitalWrite(pinoLED, LOW);
    }
  }
}