void Automaic_mode(){

DateTime now = rtc.now();
  
  // Extract hours, minutes, and seconds from current RTC time
  String currentTime = "";
  if (now.hour() < 10) currentTime += "0";  // Pad single digits with a leading zero
  currentTime += String(now.hour()) + ":";
  
  if (now.minute() < 10) currentTime += "0";
  currentTime += String(now.minute()) + ":";

  if (now.second() < 10) currentTime += "0";
  currentTime += String(now.second());

  // Compare with alarm time
  if (currentTime == alarmTime && alarmEnabled) {
    // Display on LCD at row 0, column 3 "Time matches"
   // lcd.clear();
   // lcd.setCursor(0,0);
    //lcd.print("****FORWARD****");
    delay(100);
    // Also display on the Serial Monitor
    Serial.println("Time matches the alarm!");
    Motor_Status=1;

  
}}