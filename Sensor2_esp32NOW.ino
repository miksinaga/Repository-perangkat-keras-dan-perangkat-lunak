#include <WiFi.h>
#include <esp_now.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// ID SENSOR
int sensorID = 2;

// MAC ESP VOTER
uint8_t receiverAddress[] = {0xB0, 0xCB, 0xD8, 0xEA, 0xBD, 0x14};

// Struktur data yang dikirim
typedef struct struct_message {
  int id;
  float temperature;
} struct_message;

struct_message data;

esp_now_peer_info_t peerInfo;

// Callback pengiriman data
void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "GAGAL");
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  dht.begin();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW error");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}

void loop() {
  data.id = sensorID;
  data.temperature = dht.readTemperature();

  // Cek apakah pembacaan suhu berhasil
  if (isnan(data.temperature)) {
    Serial.println("DHT error");
    delay(2000);
    return;
  }

  // Kirim data suhu ke ESP32 Voter
  esp_now_send(receiverAddress, (uint8_t *)&data, sizeof(data));

  Serial.print("Kirim dari Sensor ");
  Serial.print(sensorID);
  Serial.print(" | Suhu: ");
  Serial.print(data.temperature);
  Serial.println(" °C");

  delay(2000);
}