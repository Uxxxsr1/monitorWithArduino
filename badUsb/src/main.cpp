#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

LiquidCrystal_I2C lcd1(0x27, 16, 2);  // Первый дисплей
LiquidCrystal_I2C lcd2(0x26, 16, 2);  // Второй дисплей

byte polosochka[] = {
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000
};
byte polosochkaNoDrugay[] = {
  B00001,
  B00001,
  B00001,
  B00001,
  B00001,
  B00001,
  B00001,
  B00001
};

byte strelochkaVerxnay[] = {
  B00000,
  B00000,
  B00100,
  B01110,
  B10101,
  B00100,
  B00100,
  B00100
};

byte strelochkaNychya[] = {
  B00100,
  B00100,
  B00100,
  B10101,
  B01110,
  B00100,
  B00000,
  B00000
};

byte temperatura[] = {
  B00111,
  B00101,
  B00111,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};


int intSpeedVerx = 0;
int intSpeedNiz = 0;

int cpuLoad = 0;
int cpuTemp = 0;

int memLoad = 0;
int diskLoad = 0;
int gpuLoad = 0;
int gpuTemp = 0;


void testDisplays() {
  lcd1.clear();
  lcd2.clear();
  lcd1.backlight();
  lcd2.backlight();
  lcd1.print("initialization");
  for (int i1 = 0; i1 <= 0; i1++) {
    for(int i = 0; i <= 16; i++) {
      if (i == 16) {
        lcd2.clear();
        break;
      }
      lcd2.print(".");
      delay(500);
    }
  }
}

void setup() {
  Serial.begin(9600);
  lcd1.init();
  lcd2.init();
  delay(100);
  
  testDisplays();
  lcd1.clear();
  lcd2.clear();
  
  pinMode(LED_BUILTIN, OUTPUT);
  for (int i = 0; i <= 5; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    delay(100);
  }
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("PineApple was inint!");
  
  byte error, address;
  int nDevices = 0;
  
  for(address = 1; address < 127; address++ ) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      nDevices++;
    }
  }
  
  Serial.print("Total devices found: ");
  Serial.println(nDevices);
  
  if (nDevices == 0) {
    Serial.println("No I2C devices - error");
    for(int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);
      digitalWrite(LED_BUILTIN, LOW);
      delay(200);
    }
  }
  else if (nDevices == 1) {
    Serial.println("Only 1 I2C device found");
    for(int i = 0; i < 2; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);
      digitalWrite(LED_BUILTIN, LOW);
      delay(200);
    }
  }
  else if (nDevices >= 2) {
    Serial.println("Both displays found - OK");
    for(int i = 0; i < 5; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);
      digitalWrite(LED_BUILTIN, LOW);
      delay(200);
    }
  }
  
  digitalWrite(LED_BUILTIN, HIGH);

  // lcd2.createChar(1, polosochka);
  // lcd2.createChar(2, polosochkaNoDrugay);

  // lcd2.setCursor(2,0);
  // lcd2.write(byte(1));
  // lcd2.setCursor(2,1);
  // lcd2.write(byte(1));
  // lcd2.setCursor(13,1);
  // lcd2.write(byte(2));
  // lcd2.setCursor(13,0);
  // lcd2.write(byte(2));

  lcd1.setCursor(1,0);
  lcd1.print(intSpeedVerx);
  lcd1.setCursor(3, 0);
  lcd1.print("MB/S");

  lcd1.setCursor(1,1);
  lcd1.print(intSpeedVerx);
  lcd1.setCursor(3, 1);
  lcd1.print("MB/S");

  lcd1.createChar(3, strelochkaNychya);
  lcd1.setCursor(7, 1);
  lcd1.write(byte(3));
  

  lcd1.createChar(2, strelochkaVerxnay);
  lcd1.setCursor(7, 0);
  lcd1.write(byte(2));

  lcd1.setCursor(9,0);
  lcd1.print("CPU:");
  lcd1.setCursor(13, 0);
  lcd1.print(cpuLoad);
  lcd1.setCursor(15, 0);
  lcd1.print("%");

  lcd1.setCursor(9,1);
  lcd1.print("CPU:");
  lcd1.setCursor(13,1);
  lcd1.print(cpuTemp);
  lcd1.setCursor(15,1);
  lcd1.write(223);

  lcd2.setCursor(1,0);
  lcd2.print(memLoad);
  lcd2.print("%");
  lcd2.setCursor(1,1);
  lcd2.print(diskLoad);
  lcd2.print("%");

}

void loop() {}