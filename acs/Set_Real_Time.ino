
// Function to change clock time based on the input string "YYYY-MM-DD HH:MM:SS"
void setrTCTime(String realtimeString) {
Serial.println("saba");
Serial.print(realtimeString);

    if (!rtc.begin()) {
        Serial.println("Couldn't find RTC");
        return;
    }
    
    // Check if the RTC lost power and if so, reset it
    if (rtc.lostPower()) {
        Serial.println("RTC lost power, resetting time...");
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    int hour = realtimeString.substring(0, 2).toInt();
    int minute = realtimeString.substring(3, 5).toInt();
    int second = realtimeString.substring(6, 8).toInt();

    // Get current date to retain while updating time
    DateTime now = rtc.now();
    rtc.adjust(DateTime(now.year(), now.month(), now.day(), hour, minute, second));

    Serial.print("RTC time set to: ");
    Serial.print(hour);
    Serial.print(":");
    Serial.print(minute);
    Serial.print(":");
    Serial.println(second);
}

void setRTCDate(String dateString) {

    Serial.println("SET DATE FUNCTION CALLED");
    Serial.println("Received DATE: " + dateString);

    // 🔥 Clean string
    dateString.replace("\"", "");
    dateString.trim();

    // ✅ Validate format DD/MM/YYYY
    if (dateString.length() != 10) {
        Serial.println("Invalid DATE format");
        return;
    }

    int day   = dateString.substring(0, 2).toInt();
    int month = dateString.substring(3, 5).toInt();
    int year  = dateString.substring(6, 10).toInt();

    Serial.print("Parsed DATE: ");
    Serial.print(day); Serial.print("/");
    Serial.print(month); Serial.print("/");
    Serial.println(year);

    // ✅ Get current time
    DateTime now = rtc.now();

    // ✅ Set RTC
    rtc.adjust(DateTime(year, month, day, now.hour(), now.minute(), now.second()));

    Serial.println("RTC DATE UPDATED SUCCESS");
}