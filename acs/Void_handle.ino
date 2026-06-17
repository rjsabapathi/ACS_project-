void handleGetStatus(){

  String motorstatus;
  //String ALARM_TIME = alarmTime;

  if (Motor_Status == 1) {
    motorstatus = "ON";
  } 
  else if (Motor_Status == 0) {

    motorstatus = "OFF";
  } 

// Fetch current time from RTC
    DateTime now = rtc.now();
    String formattedTime = String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
    String formatedDate = String(now.day())+ ":" + String(now.month()) + ":"+ String(now.year()); 

   //Temperature get from RTC ds3232
    float Temp = rtc.getTemperature();

         String tem = String(Temp);


    // Create the JSON response
    String jsonResponse = "{";
    jsonResponse += "\"time\":\"" + formattedTime + "\",";
    jsonResponse += "\"Date\":\"" + formatedDate + "\",";
    jsonResponse += "\"current\":\"" + String(shuntVoltage, 2) + "\",";
    jsonResponse += "\"voltage\":\"" + String(busVoltage, 2) + "\",";
    jsonResponse += "\"Hum\":\"" + String(h, 2) + "\",";
    jsonResponse += "\"Tem\":\"" + String(t, 2) + "\",";
    jsonResponse += "\"AlarmTime\":\"" + alarmTime + "\","; // alarem time
    jsonResponse +="\"impect\":\"" + ImpectDetetection +"\",";//store the impect detection
    jsonResponse +="\"Current_Sensor\":\"" + ina219Status +"\","; //store current sensor status
    jsonResponse +="\"RTC_Status\":\"" + RTCStatus + "\","; //store the RTC status
    jsonResponse +="\"Light_Sensor\":\"" + String(lightPercentage) +"\",";//Light sensor value
    jsonResponse +="\"Motor_status\":\"" + motorstatus +"\",";
    jsonResponse += "\"temperature\": " + String(g_temperature) + ",";
    jsonResponse += "\"humidity\": " + String(g_humidity) + ",";
    jsonResponse += "\"pressure\": " + String(g_pressure);
    jsonResponse += "}";
    server.send(200, "application/json", jsonResponse);// Send JSON response

}

void handleRootCommand() { 
  if (server.hasArg("plain")) {  // Check if there's a JSON payload
    String command = server.arg("plain");  // Get the raw JSON payload

    // Parse the JSON command
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, command);

    if (error) {
      Serial.print("Failed to parse JSON: ");
      Serial.println(error.c_str());
      server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"Invalid JSON\"}");
      return;
    }

    // Extract the "command" value from the parsed JSON
    String receivedCommand = doc["command"];

    if (receivedCommand == "Motor On") {
      // Execute the forward movement
      Serial.println("Motor ON...");
      Serial.println("Manual Mode...");
      Motor_Status = 1;
      Serial.print(Motor_Status);

if (Firebase.RTDB.setString(&fbdo, "/DeviceControl/Motor_status", "ON")) {
  Serial.println("Motor status string sent to Firebase!");
} else {
  Serial.println("FAILED: " + fbdo.errorReason());
}



    }

     else if (receivedCommand == "Motor Off") {
      Serial.println("Motor OFF...");
      Serial.println("Manual Mode...");
       Motor_Status = 0;
     // lcd.print("****Motor off****");
if (Firebase.RTDB.setString(&fbdo, "/DeviceControl/Motor_status", "OFF")) {
  Serial.println("Motor status string sent to Firebase!");
} else {
  Serial.println("FAILED: " + fbdo.errorReason());
}
 

    } else {
      // Unrecognized command
      Serial.println("Unknown command received: " + receivedCommand);
      server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"Unknown command\"}");
      return;
    }

    // Send success response to the client
    server.send(200, "application/json", "{\"status\":\"success\"}");
  } else {
    server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"No command received\"}");
  }
}

// Function to handle setting Real Time (RTC - DS3232)
void handlesetrealTime() {
    if (server.hasArg("plain")) {  // Check for request body
        String body = server.arg("plain");  // Get body content
        DynamicJsonDocument doc(1024);  // JSON document

        // Deserialize JSON and check for errors
        DeserializationError error = deserializeJson(doc, body);
        if (error) {
            Serial.print("Failed to parse JSON: ");
            Serial.println(error.c_str());
            server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"Invalid JSON\"}");
            return;
        }

        // Extract real-time string from JSON
        String realtimeString = doc["Set_time"].as<String>();
        setrTCTime(realtimeString);  // Call function to set RTC time

        // Send success response
        server.send(200, "application/json", "{\"status\":\"success\"}");
    } else {
        // Send error if no data received
        server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"No data received\"}");
    }
}



void handleSetAlarm() {
  if (server.hasArg("plain")) {
    String json = server.arg("plain");
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, json);

    // Retrieve the data from the JSON object
    alarmEnabled = doc["alarmEnabled"];
    alarmTime = doc["time"].as<String>();
    saveAlarmToEEPROM(alarmTime);

    Serial.println(alarmEnabled ? "Alarm Enabled" : "Alarm Disabled");
    Serial.println("Alarm Time: " + alarmTime);

    server.send(200, "application/json", "{\"status\": \"OK\"}");
  }
}

void getAlarmStatus() {
  DynamicJsonDocument doc(1024);
  doc["alarmEnabled"] = alarmEnabled;
  doc["alarmTime"] = alarmTime;

  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}
