void sendDataToFirebase() {

 //String formattedAlarmTime = alarmTime;
 //formattedAlarmTime.replace(":", ".");
       
  String motorstatus;
  //String ALARM_TIME = alarmTime;

  if (Motor_Status == 1) {
    motorstatus = "ON";
  } 
  else if (Motor_Status == 0) {

    motorstatus = "OFF";
  } 
/*
// Fetch current time from RTC
    DateTime now = rtc.now();
    String formattedTime = String(now.hour()) + "." + String(now.minute()) + "." + String(now.second());
    String formatedDate = String(now.day())+ "." + String(now.month()) + "."+ String(now.year()); 

   //Temperature get from RTC ds3232
    float Temp = rtc.getTemperature();

         String tem = String(Temp);
*/

if (Firebase.ready() && (millis() - sendDataPrevMillis > 5000 || sendDataPrevMillis == 0)) {
    sendDataPrevMillis = millis();

    // Create a FirebaseJson object
    FirebaseJson json;

    // Add data to JSON object
    //json.add("time", formattedTime);
   // json.add("Date", formatedDate);
   // json.add("current", shuntVoltage);  
   // json.add("voltage", busVoltage);
    //json.add("Hum", h);
    //json.add("Tem", t);
    //json.add("AlarmTime", formattedAlarmTime);
    //json.add("impect", ImpectDetetection);
    //json.add("Current_Sensor", ina219Status);
    //json.add("RTC_Status", RTCStatus);
    //json.add("Light_Sensor", lightPercentage);
    json.add("Motor_status", motorstatus);
    //json.add("Alarm_Enabled", alarmEnabled ? 1 : 0); // Send 1 if true, 0 if false
    //json.add("BME_Temperature", g_temperature);
    //json.add("BME_Humidity", g_humidity);
    //json.add("BME_Pressure", g_pressure);


    // Send JSON data to Firebase
    if (Firebase.RTDB.setJSON(&fbdo, "/DeviceControl/Motor_status", &json)) {
      Serial.println("JSON successfully sent to Firebase!");
    } else {
      Serial.println("FAILED: " + fbdo.errorReason());
    }

  }
     return;  
 
}