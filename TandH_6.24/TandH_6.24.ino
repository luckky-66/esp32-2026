#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>

#define Addr_SHT30 0x44    // SHT30 硬件地址,传感器3.3v供电
#define SDA_PIN 16         // SDA 引脚连接 Pin21
#define SCL_PIN 17         // SCL 引脚连接 Pin22

const char *ssid = "CIAlab";         // WiFi 热点名称
const char *password = "81234567";   // WiFi 密码
const char* server_host = "47.113.229.47";  // 服务器 IP 地址
const int server_port = 3007;        // 服务器端口号
WiFiClient client;

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);  // 初始化 I2C
  Serial.begin(9600);            // 初始化串口
  connectWiFi();                 // 连接 WiFi
}

void loop() {
  float temperature, humidity;
  if (readSHT30(temperature, humidity)) {
    if (client.connected() || client.connect(server_host, server_port)) {
      sendTemperatureHumidity(temperature, humidity);
    }
  }
  delay(2000); // 每2秒发送一次数据
}

bool readSHT30(float &temperature, float &humidity) {
  byte data[6];
  Wire.beginTransmission(Addr_SHT30);
  Wire.write(0x2C);
  Wire.write(0x06);
  Wire.endTransmission();
  delay(500);

  Wire.requestFrom(Addr_SHT30, 6);
  if (Wire.available() == 6) {
    for (int i = 0; i < 6; i++) {
      data[i] = Wire.read();
    }

    temperature = (((data[0] * 256.0) + data[1]) * 175.0 / 65535.0) - 45.0;
    humidity = (((data[3] * 256.0) + data[4]) * 100.0 / 65535.0);
    return true;
  } else {
    Serial.println("Failed to read from SHT30 sensor!");
    return false;
  }
}

void sendTemperatureHumidity(float temperature, float humidity) {
  String message;

  // 发送湿度数据
  message = "~35fd679b-8b9f-4b2c-8399-34d343fd5758|H:" + String(humidity, 2);
  client.print(message);
  Serial.println("Sent humidity: " + message);
  
  delay(100);

  // 发送温度数据
  message = "~61f195f1-9463-410e-81f1-850b1ab1c63a|T:" + String(temperature, 2);
  client.print(message);
  Serial.println("Sent temperature: " + message);
}

void connectWiFi() {
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}
