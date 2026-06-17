#include <Wire.h>            
#include "RTClib.h"
#include <EEPROM.h>   
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_INA219.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Update.h>
#include "DHT.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>


#define RXD2 26  // Receive pin
#define TXD2 27  // Transmit pin

String motOR ="";
String Temp="";
String HUM="";
String Light="";
String Pressure="";


const char* host = "esp32";
const char* ssid = "Rj saba";
const char* password = "Saba@123";
#define API_KEY "AIzaSyDUyxhqYQ3IIu0oIXNVTE27-lhHSTJEGKI"
#define DATABASE_URL "https://perunthottam-1b8bb-default-rtdb.firebaseio.com/"
// Insert Authorized Email and Corresponding Password
#define USER_EMAIL "sabapathitvg@gmail.com"
#define USER_PASSWORD "Sabapathi#123"



WebServer server(80);
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long sendDataPrevMillis = 0;
bool signupOK = false;

unsigned long firebaseSendPrevMillis = 0;
const long firebaseSendInterval = 5000;  // 5 seconds

unsigned long loraSendPrevMillis = 0;
unsigned long loraSendInterval   = 3000; // Send every 3 sec




unsigned long firebaseWritePrevMillis = 0;
const long firebaseWriteInterval = 5000;  // 5 seconds



int Motor_Status = 0;// if 0 =  stop ; 1=run


void setup() {
  // Initialize Serial Monitor (USB)
  Serial.begin(115200);
  delay(100);
  
  // Initialize UART on pins 26 & 27 (UART2 on ESP32)
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  
  Serial.println("ESP32 UART Receiver Ready");
  Serial.println();
//******************************************************************************************************* Connect WIFI ***********************************************************************************************************************************************

Serial.println("  ");

  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(300);
  }

  Serial.println( );
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());// print connected ip address

 

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;



  if (Firebase.signUp(&config, &auth, "", ""))
  {
    Serial.println("Sign up successful");
    signupOK = true;
  }
  else
  {
    Serial.println(config.signer.signupError.message.c_str());
  }



  config.token_status_callback = tokenStatusCallback;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
 //*******************************************************************************************************************************************************************************************************************************************************************************************







}

void loop() {

 static String receivedString = "";

while (Serial2.available()) {
  char c = Serial2.read();

  if (c == 0xFF) continue;

  if (isPrintable(c)) {
    receivedString += c;
  }

  receivedString.trim();
  receivedString.toUpperCase();

  if (receivedString == "ON") {
    Motor_Status = 1;
    Serial.println("Motor Status -> ON");
    receivedString = "";
  }
  else if (receivedString == "OFF") {
    Motor_Status = 0;
    Serial.println("Motor Status -> OFF");
    receivedString = "";
  }
}


  // ================= NEXTION TEXT UPDATE =================
  Serial2.print("t6.txt=\"");
  Serial2.print(Motor_Status ? "ON" : "OFF");
  Serial2.print("\"");
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial.println("saba");
  Serial.println(Motor_Status);


  Serial2.print("t4.txt=\"");
  Serial2.print(Temp);
  Serial2.print("\"");
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);


  Serial2.print("t9.txt=\"");
  Serial2.print(HUM);
  Serial2.print("\"");
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);

  Serial2.print("t11.txt=\"");
  Serial2.print(Pressure);
  Serial2.print("\"");
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);



  Serial2.print("t13.txt=\"");
  Serial2.print(Light);
  Serial2.print("\"");
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);





  unsigned long currentMillis = millis();

  if (currentMillis - firebaseSendPrevMillis >= firebaseSendInterval) {
    firebaseSendPrevMillis = currentMillis;
    sendDataToFirebase();
  }

  if (currentMillis - firebaseWritePrevMillis >= firebaseWriteInterval) {
    firebaseWritePrevMillis = currentMillis;
    ReadFirebasedata();
  }
}
