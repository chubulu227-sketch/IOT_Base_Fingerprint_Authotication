#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>
#include <Adafruit_Fingerprint.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const char* ssid = "Chubulu";
const char* password = "chubulu872007";

const char* host = "10.144.197.7";  
const int port = 5000;

// Fingerprint Serial (RX, TX) (Yellow-D5 & Green-D6)
SoftwareSerial mySerial(D5, D6);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

LiquidCrystal_I2C lcd(0x27, 20, 4);
Servo gateServo;

#define servoPin D7
#define red_led D0
#define green_led D3
#define buzzer D4

void setup() {
  gateServo.attach(servoPin);
  gateServo.write(180);  // Gate closed initially
  
  pinMode(red_led, OUTPUT);
  pinMode(green_led, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println("WiFi Connected");

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Exam Centre");
  lcd.setCursor(0,1);
  lcd.print("Authentication");

  finger.begin(57600);

  if (finger.verifyPassword()) {
    Serial.println("Fingerprint Sensor Connected");
    lcd.setCursor(0,2);
    lcd.print("Fingerprint Ready");
  } else {
    Serial.println("Fingerprint Sensor NOT Found");
    lcd.setCursor(0,2);
    lcd.print("Sensor Error");
    while (1);
  }
}

//Send value in server
void sendCode(String code) {

  Serial.println("Sending ID: " + code );

  WiFiClient client;

  if (!client.connect(host, port)) {
    Serial.println("Connection Failed");
    return;
  }

  String url = "/hardware?code=" + code+ "&device=esp";

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");

  delay(1000);

  
 // Wait for server response
  while (client.connected() || client.available()) {
    if (client.available()) {

      String line = client.readStringUntil('\n');

      // JSON starts with {
      if (line.startsWith("{")) {

        StaticJsonDocument<256> doc;
        DeserializationError error = deserializeJson(doc, line);

        if (!error) {

          String status = doc["status"];

          if (status == "verified_successfully") {
            Serial.println("===== VERIFIED =====");
            Serial.println("Name: " + String((const char*)doc["name"]));
            Serial.println("Roll: " + String((const char*)doc["roll"]));

            lcd.clear();
            lcd.setCursor(0,0);
            lcd.print("===== VERIFIED =====");
            lcd.setCursor(0,1);
            lcd.print("Name: " + String((const char*)doc["name"]));
            lcd.setCursor(0,2);
            lcd.print("Roll: " + String((const char*)doc["roll"]));
            
            openGate();  // Open gate
    
            delay(3000);
            lcd.clear();
          }
          else {
            Serial.println("User Not Found");
             lcd.clear();
             lcd.setCursor(0,0);
             lcd.print("Access Denied");
             delay(2000);
          }
        }
      }
    }
  }

  client.stop();
}


//Read the fingerprint value
uint8_t getFingerprintID() {

  if (finger.getImage() != FINGERPRINT_OK) return 0;
  if (finger.image2Tz() != FINGERPRINT_OK) return 0;
  if (finger.fingerFastSearch() != FINGERPRINT_OK) {
    Serial.println("Fingerprint Not Found");
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Fingerprint Not");
    lcd.setCursor(0,1);
    lcd.print("Available");
    delay(2000);
    return 0;
  }

  Serial.print("Matched ID: ");
  Serial.println(finger.fingerID);

  return finger.fingerID;
}

//Send value in router
void loop() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Place Finger...");

  uint8_t id = getFingerprintID();
  Serial.print(id);

  if (id > 0) {
    sendCode(String(id));
    delay(3000);   // prevent multiple rapid sends
  }

  delay(100);
}

//Servo 
void openGate() {
  gateServo.write(0);   // Gate open
  delay(2000);           // Wait 5 seconds
  gateServo.write(180);    // Gate close
}