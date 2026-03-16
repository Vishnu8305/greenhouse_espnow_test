#include <WiFi.h>
#include <esp_now.h>

/* ================= RECEIVE CALLBACK ================= */
void onDataRecv(const esp_now_recv_info *info,
                const uint8_t *data,
                int len) {

  Serial.println("📥 ESP-NOW Packet Received");
  Serial.print("Length: ");
  Serial.println(len);

  Serial.print("From MAC: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", info->src_addr[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

  Serial.print("Raw data: ");
  for (int i = 0; i < len; i++) {
    Serial.printf("%02X ", data[i]);
  }
  Serial.println();
  Serial.println("--------------------------------");
}

/* ================= SETUP ================= */
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("ESP-NOW RECEIVER (RAW MODE)");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.print("Receiver MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(onDataRecv);

  Serial.println("✅ ESP-NOW Receiver Ready");
}

/* ================= LOOP ================= */
void loop() {
  // nothing needed
}
