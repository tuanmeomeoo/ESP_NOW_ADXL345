#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
    float x;
    float y;
    float z;
} struct_message;

struct_message incoming;

void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
    memcpy(&incoming, data, sizeof(incoming));
    Serial.printf("Nhận được -> X: %.2f | Y: %.2f | Z: %.2f\n", incoming.x, incoming.y, incoming.z);
}

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    Serial.print("MAC MÁY NHẬN: ");
    Serial.println(WiFi.macAddress());

    if (esp_now_init() != ESP_OK) {
        Serial.println("Lỗi ESP-NOW");
        return;
    }
    
    esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
}

void loop() {}