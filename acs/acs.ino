#include <Wire.h>            
#include "RTClib.h"
#include <EEPROM.h>   
#include <ArduinoJson.h>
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
#include <Adafruit_PCF8574.h>

#define DHTPIN 2     // Digital pin connected to the DHT sensor
#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321

const char* host = "esp32";
//const char* ssid = "Home 2.4 GHZ";
//const char* password = "PasswordSollaMaten@1997";

const char* ssid = "ACT-ai_108776583524";
const char* password = "98128510";



#define API_KEY "AIzaSyDUyxhqYQ3IIu0oIXNVTE27-lhHSTJEGKI"
#define DATABASE_URL "https://perunthottam-1b8bb-default-rtdb.firebaseio.com/"
// Insert Authorized Email and Corresponding Password
#define USER_EMAIL "sabapathitvg@gmail.com"
#define USER_PASSWORD "Sabapathi#123"

#define buzzer  5  // buzzer
unsigned long webServerPrevMillis = 0;
const unsigned long webServerInterval = 20;  // 20 ms (safe)

#define RXD2 26  // Receive pin
#define TXD2 27  // Transmit pin

#define M0   12
#define M1   19
#define AUX  23

HardwareSerial Lora(1);

WebServer server(80);

//PCF8574 ex1(0x20);

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long sendDataPrevMillis = 0;
bool signupOK = false;

unsigned long firebaseSendPrevMillis = 0;
const long firebaseSendInterval = 3000;  // 5 seconds

unsigned long loraSendPrevMillis = 0;
unsigned long loraSendInterval   = 30000; // Send every 3 sec
TaskHandle_t Task1;

Adafruit_BME280 bme; // use I2C interface
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();




float g_temperature = 0;
float g_humidity = 0;
float g_pressure = 0;

unsigned long firebaseWritePrevMillis = 0;
const long firebaseWriteInterval = 5000;  // 5 seconds


int ldrPin = 36;  // Analog pin for LDR
int minValue = 0;   // Minimum LDR value (darkest)
int maxValue = 4095; // Maximum LDR value (brightest for ESP32, 1023 for Arduino)
float lightPercentage = 0.00;//Light persentage

String acclerometer =""; //acclerometer value
String Gyroscope = "";
String ImpectDetetection="";//impectdetection

String alarmTime = "";
bool alarmEnabled = false;

int Motor_Status = 0;// if 0 =  stop ; 1=run
Adafruit_PCF8574 pcf;
const int EEPROM_SIZE = 512;// Constants for EEPROM memory layout
const int EEPROM_ALARM_ADDR = 0;  // Starting address to store alarm time


float shuntVoltage = 0.00; // ina 219 sensor
float busVoltage = 0.00; // ina 219 sensor 
float RTC_temperaTure = 0.00;//RTC temperature

bool Mode = false; // manual and automatic modes

Adafruit_MPU6050 mpu;


float h,t,f =0.00;
// Create an INA219 instance
Adafruit_INA219 ina219;
RTC_DS3231 rtc;

//LiquidCrystal_I2C lcd(0x27, 16,2 );
DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;  // Stores last time the display was updated
const long interval = 2000;        // Fire base Update interval (5 second)

String ina219Status = ""; //store current sensor status
String RTCStatus = ""; //store the RTC status

// Offsets to store initial values
float accelOffsetX = 0, accelOffsetY = 0, accelOffsetZ = 0;
float gyroOffsetX = 0, gyroOffsetY = 0, gyroOffsetZ = 0;

// Impact detection threshold (adjust as needed)
const float impactThreshold = 15.0;  // m/s²

//***************************************************************************CSS,HTML,JS********************************************************************************************************************************************************************************************************
String style = 
"<style>"
"body {"
"   background-color: #f0f0f0; /* Fallback color */"
//"   background: url('https://drive.google.com/uc?id=1PTh7RNKUFwvusKYi9tSqOHtvY0DzjKxj') no-repeat center center fixed; "
"   background-size: cover; "
"   font-family: sans-serif; "
"   font-size: 14px; "
"   color: #fff; "
"   text-align: center; "
"   padding: 10px;"
"}"

"#file-input, input, .btn {height: 44px; border-radius: 4px; font-size: 15px;}"
"input, .btn {background: #f1f1f1; border: 0; padding: 0 15px; color: #3498db; margin-bottom: 10px;}"
"form {"
"   background: rgba(34, 34, 34, 0.8);" /* Gray background */
"   max-width: 600px;" /* Increased width */
"   margin: 75px auto;"
"   padding: 30px;" /* Increased padding */
"   border-radius: 5px;"
"   text-align: left;"
"   color: #fff;"
"}"

"#file-container {display: flex; justify-content: flex-end; align-items: center; gap: 10px; margin-bottom: 20px;}"
"#file-input {padding: 0; background: #3498db; color: #fff; cursor: pointer; width: auto;}"
"#bar, #prgbar {background-color: #f1f1f1; border-radius: 10px; width: 100%; height: 10px;}"
"#bar {background-color: #3498db; width: 0%; height: 10px;}"
"#alarmTime {width: 120px; margin-bottom: 10px;}"
"h2, h3 {color: #fff; margin-bottom: 10px;}"
"#status {margin-bottom: 20px; color: #fff;}"
"#driveSlider, #brushSlider {width: 300px;}"
".container {display: flex; flex-direction: column; align-items: flex-start; margin-top: 20px;}"

// Media query for mobile devices
"@media (max-width: 600px) {"
"   body {padding: 5px;}"
"   form {padding: 15px; max-width: 95%; margin: 50px auto;}" /* Adjusted width */
"   #driveSlider, #brushSlider {width: 100%;}"
"   .container {align-items: center;}"
"}"

// Media query for tablets and laptops
"@media (min-width: 600px) {"
"   body {padding: 20px;}"
"   form {padding: 30px; max-width: 600px; margin: 75px auto;}" /* Increased width */
"}"

"</style>";


String loginIndex = 
"<form name='loginForm'>"
"<h1>AUTOMATIC AGRICULTURE CULTIVATING SYSTEM LOGIN</h1>"
"<input name='userid' placeholder='User ID'>"
"<input name='pwd' placeholder='Password' type='Password'>"
"<input type='button' onclick='check(this.form)' class='btn' value='Login'></form>"
"<script>"
"function check(form) {"
"if(form.userid.value === 'Saba' && form.pwd.value === 'Saba@123') {"
"window.location.replace('/serverIndex');"
"} else {"
"alert('Error Password or Username');"
"}"
"}"
"</script>" + style;

//************************************************************************************************************************************************************************************************

String serverIndex = 
"<script src='https://ajax.googleapis.com/ajax/libs/jquery/3.2.1/jquery.min.js'></script>"
"<form method='POST' action='#' enctype='multipart/form-data' id='upload_form'>"

"<h2>PERUNTHOTTAM</h2>"
"<h2>AUTOMATIC AGRICULTURE CULTIVATING SYSTEM </h2>"
// File Upload Section
"<div id='file-container'>"
"<label id='file-input' for='file'>Choose file...</label>"
"<input type='file' name='update' id='file' onchange='sub(this)' style='display:none'>"
"<input type='submit' class='btn' value='Upload'>"
"</div>"
"<div id='prgbar'><div id='bar'></div></div>"
"<p id='prg'>Progress: 0%</p>"

// Container for all options
"<div class='container'>"
    "<h3>System Status</h3>"
    
    "<!-- Container 1: Main Metrics -->"
    "<div class='status-container' id='container1'>"
        "<p>Time: <span id='rtcTime'></span></p>"
        "<p>Date: <span id= 'date'></span></p>"
        "<p>Voltage: <span id='voltage'></span> V</p>"
        "<p>Current: <span id='current'></span> A</p>"
        "<p>Humidity: <span id='Humi'></span> %</p>"
        "<p>Temperature: <span id='temp'></span> C</p>"
        "<p>Motor Status: <span id='Motorstatus'></span></p>"
        "<p>Alarm Time: <span id='AlarmTime'></span></p>"
        "<p>Light Intensity: <span id='lightsensor'></span> %</p>"
        "<p>BME Temperature: <span id='bmeTemp'></span> °C</p>"
        "<p>BME Humidity: <span id='bmeHum'></span> %</p>"
        "<p>BME Pressure: <span id='bmePres'></span> hPa</p>"

    "</div>"
    
    "<!-- Container 2: Sensor Status -->"
    "<div class='status-container' id='container2'>"
        "<p>Current Sensor Status: <span id='Current_Sensor_Status'></span></p>"
        "<p>RTC Status: <span id='RTC_IC_status'></span></p>"
        "<p>Impact Detection: <span id='impect_Status'></span></p>"


    "</div>"
"</div>"

"<style>"
    ".container {"
       " display: flex;"
        "flex-wrap: wrap;"
        "gap: 20px;"
    "}"
    ".status-container {"
        "flex: 1;"
       " min-width: 300px;"
        "border: 1px solid #ccc;"
        "padding: 10px;"
       "border-radius: 5px;"
        "background-color: #606060;"
    "}"
"</style>"


// Manual Controls for Robot Operation
"<h3>Manual Controls</h3>"
"<button type='button' class='btn' onclick='sendCommand(\"Motor On\")'>Motor ON</button>"
"<button type='button' class='btn' onclick='sendCommand(\"Motor Off\")'>Motor OFF</button><br><br>"

//Auto Enable/Disable
"<h3>Enable/Disable Auto Mode</h3>"
"<label class='switch'>"
  "<input type='checkbox' id='alarmToggle' onchange='toggleAlarm()'>"
  "<span class='slider round'></span>"
"</label>"
"<span id='alarmStatus'>Auto Mode: Disabled</span>"

"<style>"
  /* Align the text beside the toggle switch */
  ".switch {"
    "position: relative;"
    "display: inline-block;"
    "width: 40px;" /* Reduced width */
    "height: 20px;" /* Reduced height */
  "}"

  ".switch input {"
    "opacity: 0;"
    "width: 0;"
    "height: 0;"
  "}"

  ".slider {"
    "position: absolute;"
    "cursor: pointer;"
    "top: 0;"
    "left: 0;"
    "right: 0;"
    "bottom: 0;"
    "background-color: #d02a2a;"
    "transition: .4s;"
    "border-radius: 20px;" /* Adjusted for new height */
  "}"

  ".slider:before {"
    "position: absolute;"
    "content: '';"
    "height: 16px;" /* Reduced height */
    "width: 16px;" /* Reduced width */
    "border-radius: 50%;"
    "left: 2px;" /* Adjusted position */
    "bottom: 2px;"
    "background-color: white;"
    "transition: .4s;"
  "}"

  "input:checked + .slider {"
    "background-color: #9bc736;"
  "}"

  "input:checked + .slider:before {"
    "transform: translateX(20px);" /* Adjusted translation */
  "}"

  "#alarmStatus {"
    "margin-left: 20px;"
    "font-size: 14px;" /* Slightly reduced font size */
    "color: white;"
  "}"
"</style>"




//Set Auto Mode
"<h3>Set Auto Mode Time</h3>"
"<input type='text' id='alarmTime' placeholder='HH:MM:SS' pattern='[0-2][0-3]:[0-5][0-9]:[0-5][0-9]' title='Please enter a time in HH:MM:SS format'>"
"<button type='button' class='btn' id='setAlarmBtn' onclick='setAlarm()' disabled>Set Alarm</button><br>"

// Set Real Time
"<h3>Set Real Time</h3>"
"<input type='text' id='RealTime' placeholder='HH:MM:SS' pattern='[0-2][0-3]:[0-5][0-9]:[0-5][0-9]' title='Please enter a time in HH:MM:SS format'>"
"<button type='button' class='btn' onclick='setRealTime()'>RTC</button><br>"





// JavaScript section
"<script>"
"function sub(obj) {"
"var fileName = obj.value.split('\\\\');"
"document.getElementById('file-input').innerHTML = fileName[fileName.length - 1];"
"};"

"$('#upload_form').on('submit', function(e) {"
"e.preventDefault();"
"var formData = new FormData(this);"
"$.ajax({"
"url: '/update',"
"type: 'POST',"
"data: formData,"
"contentType: false,"
"processData: false,"
"xhr: function() {"
"var xhr = new window.XMLHttpRequest();"
"xhr.upload.addEventListener('progress', function(evt) {"
"if (evt.lengthComputable) {"
"var percentComplete = (evt.loaded / evt.total) * 100;"
"$('#prg').html('Progress: ' + Math.round(percentComplete) + '%');"
"$('#bar').css('width', percentComplete + '%');"
"}"
"}, false);"
"return xhr;"
"}"
"});"
"});"




// Function to send commands for manual controls
"function sendCommand(command) {"
"$.ajax({"
"url: '/command',"
"type: 'POST',"
"contentType: 'application/json',"
"data: JSON.stringify({ command: command }),"
"success: function(response) {"
"console.log('Command sent:', command);"
"}"
"});"
"}"

// JavaScript function to set Real Time
"function setRealTime() {"
"var RealTime = document.getElementById('RealTime').value;"  // Get input value
"$.ajax({"
"url: '/setRealTime'," // Server endpoint
"type: 'POST',"
"contentType: 'application/json',"
"data: JSON.stringify({'Set_time': RealTime }),"  // JSON format expected by server
"success: function(response) {"
"console.log('Real time set to:', RealTime);"
"alert('Real time set to: ' + RealTime);"  // Notify user of success
"},"
"error: function() {"
"alert('Failed to set real time. Please try again.');"
"}"
"});"
"}"


// Function to toggle alarm and update status
"function toggleAlarm() {"
    "let alarmToggle = document.getElementById('alarmToggle');"
    "let alarmStatus = document.getElementById('alarmStatus');"
    "let setAlarmBtn = document.getElementById('setAlarmBtn');"

    "if (alarmToggle.checked) {"
        "alarmStatus.innerText = 'Alarm: Enabled';"
        "setAlarmBtn.disabled = false;"  // Enable "Set Alarm" button
    "}"
     "else {"
        "alarmStatus.innerText = 'Alarm: Disabled';"
        "setAlarmBtn.disabled = true;"  // Disable "Set Alarm" button
    "}"
"}"

// Function to set the alarm time
"function setAlarm() {"
    "let alarmTime = document.getElementById('alarmTime').value;"
    "let alarmEnabled = document.getElementById('alarmToggle').checked;"

    // Ensure the alarm is enabled before setting the time
    "if (!alarmEnabled) {"
        "alert('Enable the alarm toggle first!');"
        "return;"
    "}"

    "if (!alarmTime) {"
        "alert('Please enter a valid alarm time.');"
        "return;"
    "}"

    // Send the alarm time and state (enabled/disabled) via POST request
    "$.ajax({"
        "url: '/setAlarm',"
        "type: 'POST',"
        "contentType: 'application/json',"
        "data: JSON.stringify({ command: 'setAlarm', time: alarmTime, alarmEnabled: alarmEnabled }),"
        "success: function(response) {"
            "console.log('Alarm set:', alarmTime);"
            "alert('Alarm set to: ' + alarmTime);"
        "},"
        "error: function(xhr, status, error) {"
            "console.error('Error setting alarm:', error);"
            "alert('Failed to set alarm. Try again.');"
        "}"
    "});"
"}"
// Function to toggle alarm and update status
"function toggleAlarm() {"
    "let alarmToggle = document.getElementById('alarmToggle');"
    "let alarmStatus = document.getElementById('alarmStatus');"
    "let setAlarmBtn = document.getElementById('setAlarmBtn');"

    "if (alarmToggle.checked) {"
        "alarmStatus.innerText = 'Alarm: Enabled';"
        "setAlarmBtn.disabled = false;"
    "}"
    " else {"
        "alarmStatus.innerText = 'Alarm: Disabled';"
        "setAlarmBtn.disabled = true;"
    "}"

    // Send updated alarm status to server
    "$.ajax({"
        "url: '/setAlarm',"
        "type: 'POST',"
        "contentType: 'application/json',"
        "data: JSON.stringify({ command: 'setAlarm', time: document.getElementById('alarmTime').value, alarmEnabled: alarmToggle.checked }),"
        "success: function(response) {"
            "console.log('Alarm status updated');"
        "},"
        "error: function(xhr, status, error) {"
            "console.error('Error updating alarm status:', error);"
        "}"
    "});"
"}"

// Function to get alarm status from server
"function getAlarmStatus() {"
    "$.ajax({"
        "url: '/getAlarmStatus',"
        "type: 'GET',"
        "success: function(response) {"
            "let alarmEnabled = response.alarmEnabled;"
            "let alarmTime = response.alarmTime;"

            "let alarmToggle = document.getElementById('alarmToggle');"
            "let alarmStatus = document.getElementById('alarmStatus');"
            "let setAlarmBtn = document.getElementById('setAlarmBtn');"

            "alarmToggle.checked = alarmEnabled;"
            "alarmStatus.innerText = alarmEnabled ? 'Alarm: Enabled' : 'Alarm: Disabled';"
            "setAlarmBtn.disabled = !alarmEnabled;"

            "if (alarmEnabled) {"
                "document.getElementById('alarmTime').value = alarmTime;"
            "}" 
            "else {"
                "document.getElementById('alarmTime').value = '';"
            "}"
        "},"
        "error: function(xhr, status, error) {"
            "console.error('Error fetching alarm status:', error);"
        "}"
    "});"
"}"

// Ensure the correct alarm status is displayed on page load
"document.addEventListener('DOMContentLoaded', function() {"
    "getAlarmStatus();"
"});"


// Fetch and update RTC time, voltage, current, and robot status
"setInterval(function() {"
"$.get('/getStatus', function(data) {"
"$('#rtcTime').text(data.time);"
"$('#voltage').text(data.voltage);"
"$('#current').text(data.current);"
"$('#date').text(data.Date);"
"$('#Humi').text(data.Hum);"
"$('#temp').text(data.Tem);"
"$('#AlarmTime').text(data.AlarmTime);"
"$('#impect_Status').text(data.impect);"
"$('#RTC_IC_status').text(data.RTC_Status);"
"$('#Current_Sensor_Status').text(data.Current_Sensor);"
"$('#lightsensor').text(data.Light_Sensor);"
"$('#Motorstatus').text(data.Motor_status);"
"$('#bmeTemp').text(data.BME_Temperature);"
"$('#bmeHum').text(data.BME_Humidity);"
"$('#bmePres').text(data.BME_Pressure);"

"});"
"}, 1000);"
"</script>" + style;

//***************************************************************************CSS,HTML,JS********************************************************************************************************************************************************************************************************

void setup() {

  //rtc_wdt_protect_off();
  //rtc_wdt_disable();

 
 Serial.begin(115200);
  Wire.begin(21, 22);

  // Serial2 for Nextion
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);  // ⚠ match Nextion baud
  Lora.begin(9600, SERIAL_8N1, 16, 17);  // RX=16 TX=17
  


 pinMode(M0, OUTPUT);
 pinMode(M1, OUTPUT);
 pinMode(AUX, INPUT_PULLUP);
 //Lora.begin(9600, SERIAL_8N1, 16, 17);
 dht.begin();

 pinMode(buzzer, OUTPUT);
 // pcf.pinMode(7, OUTPUT);
  Serial.print("setup() running on core ");
  Serial.println(xPortGetCoreID());
 //pcf.pinMode(0, OUTPUT);// MOTOR ON AND OFF
 ///pcf.pinMode(1, OUTPUT);// SOLINOID VALVE 
 //pcf.pinMode(2, OUTPUT);// SOLINOID VALVE 
 //pcf.pinMode(3, OUTPUT);
 //pcf.pinMode(4, OUTPUT);
 //pcf.pinMode(5, OUTPUT);
 //pcf.pinMode(6, OUTPUT);
 //pcf.pinMode(7, OUTPUT);
//**********************************************************************Json commend ******************************************************************************************************************************************************************************************************
 Serial.println("  ");

 Serial.println("Enter JSON Payload commends:");

 Serial.println("{\"command\": \"clock\", \"time\": \"2025-01-04 14:30:15\"}");// json serial commend
 Serial.println("  ");


 EEPROM.begin(EEPROM_SIZE); // Initialize EEPROM                                               

 readAlarmFromEEPROM(); // Read the alarm time from EEPROM
 //************************************************************************Lora Initlization******************************************************************************************************************************************************************************************** 
 delay(100);
 setNormalMode();

 Serial.println("LoRa Bi-Directional Ready");

 


//***********************************************************************ina 219 current sensor check *************************************************************************************************************************************************************************************************

 // Attempt to initialize the INA219
  if (!ina219.begin()) {
    // If initialization failed, print error to Serial and LCD
    Serial.println("Failed to find INA219 chip");
    
    ina219Status = "Failed";
    delay(2000);
  //  while (1) { delay(10); }  // Stay here if INA219 isn't found
    Serial.println("  ");
  }


else{
  // If initialization succeeded, print success to Serial and LCD
  Serial.println("INA219 current sensor initialized!");

  ina219Status = "Normal";
  delay(1000);

 Serial.println("  ");

}
//******************************************************************** RTC INITILITION ********************************************************************************************************************************
  // Initialize the RTC module
  if (!rtc.begin()) {
    Serial.println("Failed to find find RTC");
  //  lcd.setCursor(0, 1);  // Set cursor to 0th row, 0th column
   // lcd.print("RTC: Failed");  // Display failure message
    RTCStatus = "Failed"; //store the RTC status 
    delay(2000);
    while (1) { delay(10); }; // Stop if RTC is not found
    Serial.println("  ");

  }
  Serial.println("RTC sensor initialized!");
 // lcd.setCursor(0, 1);  // Set cursor to 0th row, 0th column
  //lcd.print("RTC: OK");  // Display success message
  RTCStatus = "Normal"; //store the RTC status 
  if (rtc.lostPower()) {
        Serial.println("RTC lost power, resetting time...");
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // Set to compile time
    }
  delay(1000);


//******************************************************************** MPU 6050 *********************************************************************************************************************************************************
    if (!mpu.begin(0x69)) {  
      Serial.println("  ");

        Serial.println("MPU6050 not found at 0x69!");
      //  lcd.setCursor(0,1);  // Set cursor to 0th row, 0th column
       // lcd.print("MPU 6050 not OK");  // Display failure messag
 //       MPU6050Status = "Failed";
        delay(2000);
    }
    else{
      Serial.println("MPU6050 Found at 0x69!");
    //  lcd.print("MPU 6050  OK"); 
 //     MPU6050Status = "Normal"; 
      delay(2000);
    }

    // Configure the sensor
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    delay(100);

    calibrateSensor();

//********************************************************************************** AGS02MA *************************************************************************************************************************************************************************************************************

  Serial.println(F("BME280 Sensor event test"));

  if (!bme.begin()) {
    Serial.println(F("Could not find a valid BME280 sensor, check wiring!"));
    while (1) delay(10);
  }
  
  bme_temp->printSensorDetails();
  bme_pressure->printSensorDetails();
  bme_humidity->printSensorDetails();

//********************************************************************************* PCF8574 *************************************************************************************************************************************************************************************************************************
if (!pcf.begin(0x20, &Wire)) {
    Serial.println("Couldn't find PCF8574");
 //   while (1);

}

//*********************************************************************Connect WIFI*******************************************************************************************************************************************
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
 
 //************************************************************************************WEB_PAGE******************************************************************************************************************************************************************************************************************************************************

  /*use mdns for host name resolution*/
  if (!MDNS.begin(host)) { 
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("mDNS responder started");
  /*return index page which is stored in serverIndex */
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Connection", "close");
    server.send(200, "text/html", loginIndex);
  });
  server.on("/serverIndex", HTTP_GET, []() {
    server.sendHeader("Connection", "close");
    server.send(200, "text/html", serverIndex);
  });
  /*handling uploading firmware file */
  server.on("/update", HTTP_POST, []() {
    server.sendHeader("Connection", "close");
    server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
    ESP.restart();
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      Serial.printf("Update: %s\n", upload.filename.c_str());
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { //start with max available size
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      /* flashing firmware to ESP*/
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.end(true)) { //true to set the size to the current progress
        Serial.printf("Update Success: %u\nRebooting...\n", upload.totalSize);
      } else {
        Update.printError(Serial);
      }
    }
  });
  
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Origin, X-Requested-With, Content-Type, Accept");
   
  server.begin();

  server.on("/getStatus", HTTP_GET, handleGetStatus);//Handle robot status
  server.on("/command", HTTP_POST, handleRootCommand);  // Handle manual control commands
  server.on("/setRealTime",HTTP_POST, handlesetrealTime); // Handle Set-Realtime
  server.on("/setAlarm", HTTP_POST, handleSetAlarm);
  server.on("/getAlarmStatus", HTTP_GET, getAlarmStatus);

xTaskCreatePinnedToCore(
                    Task1code,   /* Task function. */
                    "Task1",     /* name of task. */
                    20000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &Task1,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 0 */         



}






void Task1code(void * pvParameters) {


 static String receivedString = "";
  for (;;) {

    
displayTimeAndTemperature();

while (Serial2.available()) {
  char c = Serial2.read();

  // Ignore Nextion ending bytes
  if (c == 0xFF) continue;

  // Collect characters
  if (isPrintable(c)) {
    receivedString += c;
  }

  // 🔥 Detect command without newline
  if (receivedString.endsWith("ON")) {
    Motor_Status = 1;
    Serial.println("Motor ON");
   
    receivedString = "";
  }
  else if (receivedString.endsWith("OFF")) {
    Motor_Status = 0;
    Serial.println("Motor OFF");
    receivedString = "";
  
  }
}

    // ✅ SEND TO NEXTION HERE ONLY
   // String cmd = "t3.txt=\"" + String(Motor_Status ? "ON" : "OFF") + "\"";
sendToNextion("t3.txt=\"" + String(Motor_Status ? "ON" : "OFF") + "\"");
    // ================= BME280 =================
sendToNextion("t5.txt=\"" + String(g_temperature, 1) + " C\"");
sendToNextion("t7.txt=\"" + String(g_humidity, 1) + " %\"");
sendToNextion("t9.txt=\"" + String(g_pressure, 1) + " hPa\"");

// ================= LIGHT =================
light_intensity();  // update value
sendToNextion("t11.txt=\"" + String(lightPercentage, 1) + " %\"");


//========= RTC TIME ======================
DateTime now = rtc.now();

// Format TIME → HH:MM:SS
String timeStr = String(now.hour()) + ":" +
                 String(now.minute()) + ":" +
                 String(now.second());

// Format DATE → DD/MM/YYYY
String dateStr = String(now.day()) + "/" +
                 String(now.month()) + "/" +
                 String(now.year());

// Send to Nextion
sendToNextion("t0.txt=\"" + timeStr + "\"");
sendToNextion("t1.txt=\"" + dateStr + "\"");

 // ✅ RTC STATUS (t14)
  
sendToNextion("t14.txt=\"RTC " + RTCStatus + "\"");

    // ================= INA219 =================
    // (Make sure you already read these values before this)
    // float busVoltage = ina219.getBusVoltage_V();
    // float current_mA = ina219.getCurrent_mA();

    if (busVoltage > 0) {
      sendToNextion("t16.txt=\"INA OK\"");
    } else {
      sendToNextion("t16.txt=\"INA FAIL\"");
    }

    // Voltage → t18
    sendToNextion("t18.txt=\"" + String(busVoltage, 2) + " V\"");

    // Current → t20
    sendToNextion("t20.txt=\"" + String(shuntVoltage, 2) + " mA\"");

    // ================= IMPACT =================
    // Assume impactValue variable exists
    sendToNextion("t22.txt=\"" + String(ImpectDetetection) + "\"");


// ================= WIFI SIGNAL =================
int wifiRSSI = WiFi.RSSI();
int wifiPercent = map(wifiRSSI, -100, -40, 0, 100);
wifiPercent = constrain(wifiPercent, 0, 100);
sendToNextion("j1.val=" + String(wifiPercent));

   // Serial.println(cmd);
   // sendToNextion(cmd);


    vTaskDelay(1000 / portTICK_PERIOD_MS);  // IMPORTANT
  }
}



void loop(){ 





readBME280();
//   server.handleClient();

//impectDetection();

   busVoltage = ina219.getBusVoltage_V();// Get Bus voltage in V

   shuntVoltage = ina219.getShuntVoltage_mV();  //Get shunt voltage in mV



    if (Serial.available()) {
        String jsonString = Serial.readStringUntil('\n'); // Read JSON string line
        processJsonString(jsonString);                   // Process the JSON string
        Serial.print("Json rceived");
    }




   Automaic_mode();

 //  readMotorStatusFromFirebase();  // Read motor status from Firebase










// Non-blocking delay mechanism using millis()
  unsigned long currentMillis = millis();






if (currentMillis - firebaseSendPrevMillis >= firebaseSendInterval) {
        firebaseSendPrevMillis = currentMillis;


        sendDataToFirebase();  // Send data every 5 sec
        //Serial.println("1");
}




  // 🔹 Web Server (non-blocking)
  if (currentMillis - webServerPrevMillis >= webServerInterval) {
    webServerPrevMillis = currentMillis;
    server.handleClient();
  }




if (currentMillis - firebaseWritePrevMillis >= firebaseWriteInterval) {
        firebaseWritePrevMillis = currentMillis;
          // Send data every 5 sec
           ReadFirebasedata();
           //Serial.println("2");
    }


    loraReceive();   // Runs fast, non-blocking

 if (currentMillis - loraSendPrevMillis >= loraSendInterval) {
        loraSendPrevMillis = currentMillis;
       // loraSend("RTJ SABA");   // example send
       sendDataToLoRa();  // <--- Add this
       delay (1000);
   }

//Serial.println("motor_status");
//Serial.println(Motor_Status);
}






void displayTimeAndTemperature() {
  DateTime now = rtc.now();

  delay(1000);
  // Display date and time on Serial Monitor
  Serial.print("Date: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" Time: ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.println(now.second(), DEC);

  // Display temperature on Serial Monitor
 RTC_temperaTure = rtc.getTemperature();
  Serial.print("RTC_Temperature: ");
  Serial.print(RTC_temperaTure);
  Serial.println(F(" C"));

  // Get the current time (in milliseconds) to check if it is time to update voltage and current readings


  //lcd.setCursor(0, 1);
  //lcd.print(F("Time: "));
  //lcd.print(now.hour());
  //lcd.print(F(":"));
  //lcd.print(now.minute());
 // lcd.print(F(":"));
 // lcd.print(now.second());
 // lcd.print(F("     "));
  
 // lcd.setCursor(0, 0); 
  //lcd.print(F("Temp:"));
 // lcd.print(RTC_temperaTure);
  //lcd.print(F(" C"));
}


void Dht(){
  // Reading temperature or humidity takes about 250 milliseconds!
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
   h = dht.readHumidity();
  // Read temperature as Celsius (the default)
   t = dht.readTemperature();
  // Read temperature as Fahrenheit (isFahrenheit = true)
   f = dht.readTemperature(true);

  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  // Compute heat index in Fahrenheit (the default)
  float hif = dht.computeHeatIndex(f, h);
  // Compute heat index in Celsius (isFahreheit = false)
  float hic = dht.computeHeatIndex(t, h, false);

  //Serial.print(F("Humidity: "));
  //Serial.print(h);
  //Serial.print(F("%  Temperature: "));
  //Serial.print(t);
  //Serial.print(F("°C "));
  //Serial.print(f);
  //Serial.print(F("°F  Heat index: "));
  //Serial.print(hic);
 // Serial.print(F("°C "));
 // Serial.print(hif);
  //Serial.println(F("°F"));

}



void light_intensity(){

int lightValue = analogRead(ldrPin);
  
  // Calculate percentage
   lightPercentage = ((lightValue - minValue) / (float)(maxValue - minValue)) * 100;

 // Serial.print("Light Intensity: ");
 // Serial.print(lightPercentage);
  //Serial.println("%");

}


void readBME280() {
  sensors_event_t temp_event, pressure_event, humidity_event;
  bme.getTemperatureSensor()->getEvent(&temp_event);
  bme.getPressureSensor()->getEvent(&pressure_event);
  bme.getHumiditySensor()->getEvent(&humidity_event);

  g_temperature = temp_event.temperature;
  g_humidity = humidity_event.relative_humidity;
  g_pressure = pressure_event.pressure;

 // Serial.println("BME280 Updated:");
 // Serial.println(g_temperature);
 //Serial.println(g_humidity);
  //Serial.println(g_pressure);
}

void sendToNextion(String cmd) {
  Serial2.print(cmd);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
  Serial2.write(0xFF);
}
