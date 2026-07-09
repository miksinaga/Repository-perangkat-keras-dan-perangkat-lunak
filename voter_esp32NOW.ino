#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define THRESHOLD 30.0
#define BUZZER_PIN 25

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== STRUKTUR DATA =====
typedef struct struct_message {
  int id;
  float temperature;
} struct_message;

struct_message data;

// ===== SIMPAN SUHU =====
float temp1 = 0;
float temp2 = 0;
float temp3 = 0;

// ===== STATUS LOGIKA =====
int A = 0;
int B = 0;
int C = 0;

// ===== FUNGSI TMR =====
int TMR(int A, int B, int C) {
  return (A && B) || (A && C) || (B && C);
}

// ===== CALLBACK RECEIVE =====
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {

  memcpy(&data, incomingData, sizeof(data));

  int value = (data.temperature >= THRESHOLD) ? 1 : 0;

  if (data.id == 1) {
    A = value;
    temp1 = data.temperature;
  }
  else if (data.id == 2) {
    B = value;
    temp2 = data.temperature;
  }
  else if (data.id == 3) {
    C = value;
    temp3 = data.temperature;
  }

  int Y = TMR(A, B, C);

  // ===== SERIAL MONITOR =====
  Serial.println("===== DATA =====");
  Serial.print("S1 : ");
  Serial.print(temp1);
  Serial.println(" C");

  Serial.print("S2 : ");
  Serial.print(temp2);
  Serial.println(" C");

  Serial.print("S3 : ");
  Serial.print(temp3);
  Serial.println(" C");

  Serial.print("OUTPUT (Y): ");
  Serial.println(Y);
  Serial.println();

  // ===== LCD =====
  lcd.clear();

  // Baris 1
  lcd.setCursor(0, 0);
  lcd.print("S1:");
  lcd.print(temp1, 1);
  lcd.print((char)223);

  lcd.print(" ");

  lcd.print("S2:");
  lcd.print(temp2, 1);
  lcd.print((char)223);

  // Baris 2
  lcd.setCursor(0, 1);
  lcd.print("S3:");
  lcd.print(temp3, 1);
  lcd.print((char)223);

  lcd.print(" Y:");
  lcd.print(Y);

  // ===== BUZZER =====
  digitalWrite(BUZZER_PIN, Y ? HIGH : LOW);
}

// ===== SETUP =====
void setup() {

  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("TMR System Ready");

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Error");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

// ===== LOOP =====
void loop() {

}