#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <HardwareSerial.h>

HardwareSerial sim900(2);

// Set LCD address (e.g., 0x27 or 0x3F) and size (16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);
int temp = 33;
int heart = 32;
int res = 34;
float de;
const int ECG_PIN = 35;
int ecgValue = 0;
int bpm = 0;
bool beatDetected = false;
unsigned long lastBeatTime = 0;
int threshold = 600;
int t, h, r;
int a, b, c, count;

String sensor1_status;
String sensor2_status;
String sensor3_status;
String sensor4_status;
String sensor5_status;
String sensor6_status;
String sensor7_status;
String sensor8_status;
String sms_status;
String status;
void setup() {
  Serial.begin(9600);
  sim900.begin(57600, SERIAL_8N1, 16, 17);  // RX=16, TX=17
  Serial.println("Initializing SIM900A...");

  delay(1000);
 
  lcd.init();
  lcd.backlight();
  pinMode(temp, INPUT);
  pinMode(heart, INPUT);
  pinMode(res, INPUT);
  pinMode(ECG_PIN, INPUT);

  WiFi.begin("iotbegin011", "iotbegin011");
  while (WiFi.status() != WL_CONNECTED) {
    lcd.setCursor(0, 0);
    lcd.print("connect to WIFI    ");
    lcd.setCursor(0, 1);
    lcd.print(" iotbegin011");
    Serial.println("Waiting for Wi-Fi connection");
  }
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HEALTH");
  lcd.setCursor(0, 1);
  lcd.print("MONITORING");
  delay(4000);
   sendCommand("AT");
  sendCommand("AT+CSQ");     // Check signal quality
  sendCommand("AT+CREG?");   // Check network registration
  sendCommand("AT+CMGF=1");  // Set SMS mode to text
  lcd.clear();
}

void loop() {

  a = analogRead(temp);
  b = analogRead(heart);
  c = analogRead(res);
  d = analogRead(ECG_PIN);

  Serial.print("T ");
  Serial.println(t);
  Serial.print("H ");
  Serial.println(h);
  Serial.print("R ");
  Serial.println(r);
  Serial.print("EEG ");
  Serial.println(ecgValue);



 
  if (a >= 100) {

    status = "T: " + String(a) + " TEMPERATURE ABNORMAL ";
    sendSMS("+918667500213", status);
  }
   
  if (b >= 85) {
    status = "H: " + String(b) + " HEARTBEAT ABNORMAL ";
    sendSMS("+918667500213", status);
  }

 }
  if (c >= 20) {

    status = "R: " + String(c) + " BREATH LEVEL ABNORMAL ";
    sendSMS("+918667500213", status);
  }
  
 
 
  // --- Classify ECG ---
  sensor1_status = a;
  sensor2_status = b;
  sensor3_status = c;
  sensor4_status = bpm;



  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(a);
  lcd.print("  ");

  lcd.setCursor(8, 0);
  lcd.print("H:");
  lcd.print(b);
  lcd.print("  ");

  lcd.setCursor(0, 1);
  lcd.print("R:");
  lcd.print(c);
  lcd.print("  ");

  lcd.setCursor(8, 1);
  lcd.print("EEG:");
  lcd.print(bpm);
  lcd.print("  ");

  iot();

  delay(1000);
}
void iot() {
  DynamicJsonDocument jsonBuffer(JSON_OBJECT_SIZE(3) + 300);
  JsonObject root = jsonBuffer.to<JsonObject>();
  root["sensor1"] = sensor1_status;
  root["sensor2"] = sensor2_status;
  root["sensor3"] = sensor3_status;
  root["sensor4"] = sensor4_status;
  root["sensor5"] = sensor5_status;
  root["sensor6"] = sensor6_status;
  root["sensor7"] = sensor7_status;
  root["sensor8"] = sensor8_status;
  root["sms"] = sms_status;
  String json;
  serializeJson(jsonBuffer, json);
  if (sensor1_status != "null") {
    HTTPClient http;  //Declare object of class HTTPClient
    http.begin("http://iotbegineer.com/api/sensors");
    http.addHeader("username", "iotbegin011");  //Specify content-type header
    http.addHeader("Content-Type", "application/json");
    int httpCode = http.POST(json);     //Send the request
    String payload = http.getString();  //Get the response payload
    http.end();                         //Close connection
  }
}  // Function to send AT command and print response
void sendCommand(String cmd) {
  sim900.println(cmd);
  delay(1000);
  while (sim900.available()) {
    Serial.write(sim900.read());
  }
  Serial.println();
}
// Function to send SMS
void sendSMS(String number, String text) {
  sim900.println("AT+CMGF=1");  // Text mode
  delay(500);
  sim900.print("AT+CMGS=\"");
  sim900.print(number);
  sim900.println("\"");
  delay(500);
  sim900.print(text);
  delay(500);
  sim900.write(26);  // Ctrl+Z ASCII to send SMS
  delay(3000);
  Serial.println("SMS Sent!");
}