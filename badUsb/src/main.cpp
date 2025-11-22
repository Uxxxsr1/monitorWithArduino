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

// Буфер для приема данных
String inputString = "";
bool stringComplete = false;

void updateDisplays() {
  lcd1.clear();
  lcd2.clear();
  
  // Первый дисплей - скорость и CPU
  lcd1.setCursor(1,0);
  lcd1.print(intSpeedVerx);
  lcd1.setCursor(3, 0);
  lcd1.print("MB/S");

  lcd1.setCursor(1,1);
  lcd1.print(intSpeedNiz);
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
  lcd1.write(223); // Символ градуса

  // Второй дисплей - память и диск
  lcd2.setCursor(1,0);
  lcd2.print("RAM:");
  lcd2.setCursor(5,0);
  lcd2.print(memLoad);
  lcd2.setCursor(7,0);
  lcd2.print("%");
  
  lcd2.setCursor(9,0);
  lcd2.print("GPU:");
  lcd2.setCursor(13,0);
  lcd2.print(gpuLoad);
  lcd2.setCursor(15,0);
  lcd2.print("%");

  lcd2.setCursor(1,1);
  lcd2.print("DSK:");
  lcd2.setCursor(5,1);
  lcd2.print(diskLoad);
  lcd2.setCursor(7,1);
  lcd2.print("%");
  
  lcd2.setCursor(9,1);
  lcd2.print("GPU:");
  lcd2.setCursor(13,1);
  lcd2.print(gpuTemp);
  lcd2.setCursor(15,1);
  lcd2.write(223); // Символ градуса
}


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

// Метод для приема данных от Python
void receiveDataFromPython() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    
    if (inChar == '\n') {
      stringComplete = true;
    }
  }

  if (stringComplete) {
    inputString.trim(); // Убираем лишние пробелы и символы
    
    // Парсим данные в формате: CPU_LOAD,CPU_TEMP,MEM_LOAD,DISK_LOAD,SPEED_UP,SPEED_DOWN,GPU_LOAD,GPU_TEMP
    int values[8];
    int valueIndex = 0;
    int lastIndex = 0;
    
    for (int i = 0; i < inputString.length(); i++) {
      if (inputString[i] == ',') {
        values[valueIndex] = inputString.substring(lastIndex, i).toInt();
        valueIndex++;
        lastIndex = i + 1;
      }
    }
    // Последнее значение
    if (valueIndex < 8) {
      values[valueIndex] = inputString.substring(lastIndex).toInt();
    }
    
    // Обновляем переменные
    if (valueIndex >= 7) {
      cpuLoad = values[0];
      cpuTemp = values[1];
      memLoad = values[2];
      diskLoad = values[3];
      intSpeedVerx = values[4];
      intSpeedNiz = values[5];
      gpuLoad = values[6];
      gpuTemp = values[7];
      
      // Обновляем дисплеи
      updateDisplays();
      
      // Отправляем подтверждение обратно в Python
      Serial.println("OK");
    } else {
      Serial.println("ERROR: Invalid data format");
    }
    
    inputString = "";
    stringComplete = false;
  }
}

// Метод для обновления данных на дисплеях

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
  
  // Инициализация дисплеев начальными значениями
  updateDisplays();
}

void loop() {
  receiveDataFromPython();
  delay(100); // Небольшая задержка для стабильности
}
