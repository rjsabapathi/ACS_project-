/*
void sendDataToFirebase() {

 String formattedAlarmTime = alarmTime;
 formattedAlarmTime.replace(":", ".");
       
  String motorstatus;
  //String ALARM_TIME = alarmTime;

if (Firebase.RTDB.getString(&fbdo,"/DeviceControl/Motor_status")) {

    motorstatus = fbdo.stringData();   // "ON" or "OFF"
   motorstatus.trim();

  if ( motorstatus == "ON") {
    Motor_Status = 1;
  }
  else if ( motorstatus == "OFF") {
    Motor_Status = 0;
  }

  Serial.println("Motor : " +  motorstatus);
}

// Fetch current time from RTC
    DateTime now = rtc.now();
    String formattedTime = String(now.hour()) + "." + String(now.minute()) + "." + String(now.second());
    String formatedDate = String(now.day())+ "." + String(now.month()) + "."+ String(now.year()); 

   //Temperature get from RTC ds3232
    float Temp = rtc.getTemperature();

         String tem = String(Temp);


if (Firebase.ready() && (millis() - sendDataPrevMillis > 5000 || sendDataPrevMillis == 0)) {
    sendDataPrevMillis = millis();

    // Create a FirebaseJson object
    FirebaseJson json;

    // Add data to JSON object
    json.add("time", formattedTime);
    json.add("Date", formatedDate);
    json.add("current", shuntVoltage);  
    json.add("voltage", busVoltage);
    json.add("Hum", h);
    json.add("Tem", t);
    json.add("AlarmTime", formattedAlarmTime);
    json.add("impect", ImpectDetetection);
    json.add("Current_Sensor", ina219Status);
    json.add("RTC_Status", RTCStatus);
    json.add("Light_Sensor", lightPercentage);
    //json.add("Motor_status", motorstatus);
    json.add("Alarm_Enabled", alarmEnabled ? 1 : 0); // Send 1 if true, 0 if false
    json.add("BME_Temperature", g_temperature);
    json.add("BME_Humidity", g_humidity);
    json.add("BME_Pressure", g_pressure);


    // Send JSON data to Firebase
    if (Firebase.RTDB.setJSON(&fbdo, "/DeviceData", &json)) {
      Serial.println("JSON successfully sent to Firebase!");

        // 🔹 Send Motor Status to other locations
      Firebase.RTDB.setString(&fbdo, "/DeviceControl/Motor_status", motorstatus);
   //  Firebase.RTDB.setString(&fbdo, "/Status/Motor", motorstatus);
   //  Firebase.RTDB.setInt(&fbdo, "/Status/Motor_Int", Motor_Status);
    } else {
      Serial.println("FAILED: " + fbdo.errorReason());
    }
  }
    
  return;
}
*/


void sendDataToFirebase() {
/*
  if (!Firebase.ready()) return;

  String motorstatus = "";

  // 🔹 Read motor status safely
  if (Firebase.RTDB.getString(&fbdo,"/DeviceControl/Motor_status")) {

    if (fbdo.dataType() == "string") {
      motorstatus = fbdo.stringData();
      motorstatus.trim();

      Motor_Status = (motorstatus == "ON") ? 1 :
                     (motorstatus == "OFF") ? 0 : Motor_Status;

      Serial.println("Motor : " + motorstatus);
    }

  } else {
    Serial.println("GET FAILED: " + fbdo.errorReason());
  }

  */



static int lastMotor = -1;

if (Motor_Status != lastMotor) {

  lastMotor = Motor_Status;

  if (Firebase.RTDB.setString(&fbdo,
      "/DeviceControl/Motor_status",
      Motor_Status ? "ON" : "OFF")) {

    Serial.println("Motor synced to Firebase");

  } else {
    Serial.println("SET FAILED: " + fbdo.errorReason());
  }
}



  //WIFI SIGNAL STRENGTH
  int wifiSignal = WiFi.RSSI();   // get WiFi strength

  // RTC
  DateTime now = rtc.now();
  String formattedTime = String(now.hour()) + "." + String(now.minute()) + "." + String(now.second());
  String formatedDate = String(now.day())+ "." + String(now.month()) + "."+ String(now.year());

  // JSON
  FirebaseJson json;
  json.add("time", formattedTime);
  json.add("Date", formatedDate);
  json.add("current", shuntVoltage);
  json.add("voltage", busVoltage);
  json.add("Hum", h);
  json.add("Tem", t);
  json.add("AlarmTime", alarmTime);
  json.add("impect", ImpectDetetection);
  json.add("Current_Sensor", ina219Status);
  json.add("RTC_Status", RTCStatus);
  json.add("Light_Sensor", lightPercentage);
  json.add("Alarm_Enabled", alarmEnabled ? 1 : 0);
  json.add("BME_Temperature", g_temperature);
  json.add("BME_Humidity", g_humidity);
  json.add("BME_Pressure", g_pressure);
  json.add("WiFi_Signal", wifiSignal);

  // 🔹 Send JSON
  
  if (Firebase.RTDB.setJSON(&fbdo, "/DeviceData", &json)) {
    Serial.println("JSON successfully sent to Firebase!");
  } else {
    Serial.println("SET FAILED: " + fbdo.errorReason());
  }
}