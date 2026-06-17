
// Function to process JSON string
void processJsonString(String jsonString) {
    Serial.print(F("Received JSON: "));
    Serial.println(jsonString);

    // Create a StaticJsonDocument for parsing
    StaticJsonDocument<200> doc;

    // Parse the JSON payload
    DeserializationError error = deserializeJson(doc, jsonString);
    if (error) {
        Serial.print(F("JSON parsing failed: "));
        Serial.println(error.c_str());
        return;
    }

    // Extract the command and time fields
    const char* command = doc["command"];
    const char* time = doc["time"];

    // Handle the "clock" command
    if (command && String(command) == "clock" && time) {
        setRTCTime(String(time));
    } else {
        Serial.println(F("Invalid JSON command or missing 'time' field."));
    }
}

// Function to set RTC time based on "YYYY-MM-DD HH:MM:SS"
void setRTCTime(String realtimeString) {
    Serial.print(F("Setting RTC time with string: "));
    Serial.println(realtimeString);

    // Ensure the RTC is initialized (this is just a placeholder)
    if (!rtc.begin()) {
        Serial.println(F("Couldn't find RTC"));
        return;
    }

    // Parse and validate the time string
    if (realtimeString.length() != 19 || realtimeString.charAt(4) != '-' ||
        realtimeString.charAt(7) != '-' || realtimeString.charAt(10) != ' ' ||
        realtimeString.charAt(13) != ':' || realtimeString.charAt(16) != ':') {
        Serial.println(F("Error: Invalid time format. Expected 'YYYY-MM-DD HH:MM:SS'."));
        return;
    }

    int year = realtimeString.substring(0, 4).toInt();
    int month = realtimeString.substring(5, 7).toInt();
    int day = realtimeString.substring(8, 10).toInt();
    int hour = realtimeString.substring(11, 13).toInt();
    int minute = realtimeString.substring(14, 16).toInt();
    int second = realtimeString.substring(17, 19).toInt();

    if (year < 2000 || month < 1 || month > 12 || day < 1 || day > 31 ||
        hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
        Serial.println(F("Error: Invalid date or time values."));
        return;
    }

    // Adjust RTC with the parsed date and time
    rtc.adjust(DateTime(year, month, day, hour, minute, second));

    Serial.print(F("RTC time set to: "));
    Serial.print(year);
    Serial.print(F("-"));
    Serial.print(month);
    Serial.print(F("-"));
    Serial.print(day);
    Serial.print(F(" "));
    Serial.print(hour);
    Serial.print(F(":"));
    Serial.print(minute);
    Serial.print(F(":"));
    Serial.println(second);
}
