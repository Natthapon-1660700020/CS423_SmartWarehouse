#include <Arduino.h>
#include "HX711.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <PubSubClient.h>

// ---------------- ตั้งค่าเซ็นเซอร์และจอ ----------------
const int LOADCELL_DOUT_PIN = 16;
const int LOADCELL_SCK_PIN = 4;
HX711 scale;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const float UNIT_WEIGHT = 0.05; 
const float CALIBRATION_FACTOR = 420.0;

// ---------------- ตั้งค่า Wi-Fi และ MQTT ----------------
const char* ssid = "Wokwi-GUEST"; // Wi-Fi จำลองของ Wokwi
const char* password = "";
const char* mqtt_server = "broker.hivemq.com"; // Public Broker ฟรี
const int mqtt_port = 1883;

// กำหนด Topic ที่ต้องการส่งข้อมูล 
const char* mqtt_topic = "warehouse/inventory"; 

WiFiClient espClient;
PubSubClient client(espClient);

// ฟังก์ชันเชื่อมต่อ Wi-Fi
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

// ฟังก์ชันเชื่อมต่อ MQTT
void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // สร้าง Client ID แบบสุ่ม
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  // เริ่มต้นจอ OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  // เชื่อมต่อ Network
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);

  // เริ่มต้น HX711
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(CALIBRATION_FACTOR); 
  //scale.tare(); 
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); // รักษาการเชื่อมต่อ MQTT

  if (scale.is_ready()) {
    float current_weight = scale.get_units(5);
    if (current_weight < 0) current_weight = 0; 
    
    int item_count = current_weight / UNIT_WEIGHT;

    // ----- สร้าง JSON Payload สำหรับส่งขึ้น MQTT -----
    // ตัวอย่าง: {"weight": 2.95, "items": 59}
    String payload = "{\"weight\": " + String(current_weight, 2) + 
                     ", \"items\": " + String(item_count) + "}";
    
    // ส่งข้อมูล (Publish)
    client.publish(mqtt_topic, payload.c_str());

    // แสดงผลบน Serial
    Serial.print("Published: ");
    Serial.println(payload);

    // แสดงผลบน OLED
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    if(WiFi.status() == WL_CONNECTED) {
      display.println("WiFi: OK | MQTT: OK");
    }
    display.drawLine(0, 10, 128, 10, WHITE);
    
    display.setTextSize(2);
    display.setCursor(0, 20);
    display.print(current_weight, 2);
    display.println(" kg");
    
    display.setTextSize(2);
    display.setCursor(0, 45);
    display.print(item_count);
    display.println(" pcs");
    
    display.display();
  }
  
  delay(2000); // ส่งข้อมูลทุกๆ 2 วินาที เพื่อไม่ให้เซิร์ฟเวอร์รับภาระหนักเกินไป
}