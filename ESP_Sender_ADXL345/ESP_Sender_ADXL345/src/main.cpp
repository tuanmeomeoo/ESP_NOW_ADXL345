#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// THAY ĐỊA CHỈ MAC CỦA MÁY NHẬN VÀO ĐÂY
uint8_t broadcastAddress[] = {0x68, 0xFE, 0x71, 0x12, 0x80, 0x14}; 

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

typedef struct struct_message {
    float x;
    float y;
    float z;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("\r\nTrạng thái gửi: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");
}

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    // Khởi tạo cảm biến (I2C mặc định trên DevKit V1 là SDA=21, SCL=22)
    if(!accel.begin()) {
        Serial.println("Lỗi: Không thấy ADXL345!");
        while(1);
    }

    if (esp_now_init() != ESP_OK) {
        Serial.println("Lỗi ESP-NOW");
        return;
    }

    esp_now_register_send_cb(OnDataSent);
    
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;  
    peerInfo.encrypt = false;
    
    if (esp_now_add_peer(&peerInfo) != ESP_OK){
        Serial.println("Lỗi thêm Peer");
        return;
    }
}

void loop() {
    sensors_event_t event; 
    accel.getEvent(&event);

    myData.x = event.acceleration.x;
    myData.y = event.acceleration.y;
    myData.z = event.acceleration.z;

    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    
    Serial.printf("X:%.2f Y:%.2f Z:%.2f\n", myData.x, myData.y, myData.z);
    delay(1000);
}