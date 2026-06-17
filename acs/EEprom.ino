

/*
// Save alarm time to EEPROM
void saveAlarmToEEPROM(String alarmTime) {
  for (int i = 0; i < alarmTime.length(); i++) {
    EEPROM.write(EEPROM_ALARM_ADDR + i, alarmTime[i]);
  }
  EEPROM.write(EEPROM_ALARM_ADDR + alarmTime.length(), '\0');  // Null-terminate the string
  EEPROM.commit();  // Commit changes to EEPROM
  Serial.println("Alarm time saved to EEPROM: " + alarmTime);
}

*/


// Function to save alarm time with default "00" seconds if missing
void saveAlarmToEEPROM(String alarmTime) {

    // Ensure format HH:MM:SS
    if (alarmTime.length() == 5) {
        alarmTime += ":00";
    }

    // 🔹 Clear old data
    for (int i = 0; i < 10; i++) {
        EEPROM.write(EEPROM_ALARM_ADDR + i, 0);
    }

    // 🔹 Write new data
    for (int i = 0; i < alarmTime.length(); i++) {
        EEPROM.write(EEPROM_ALARM_ADDR + i, alarmTime[i]);
    }

    EEPROM.write(EEPROM_ALARM_ADDR + alarmTime.length(), '\0');
    EEPROM.commit();

    Serial.println("Alarm time saved to EEPROM: " + alarmTime);
}



// Read alarm time from EEPROM
void readAlarmFromEEPROM() {
  char storedAlarm[10];  // Buffer to hold the stored alarm time
  for (int i = 0; i < 9; i++) {  // Limit to 8 characters (HH:MM:SS) + 1 for null terminator
    storedAlarm[i] = EEPROM.read(EEPROM_ALARM_ADDR + i);
  }
  storedAlarm[9] = '\0';  // Null-terminate the string

  alarmTime = String(storedAlarm);
  if (alarmTime != "") {
    Serial.println("Alarm read from EEPROM: " + alarmTime);
  } else {
    Serial.println("No alarm set.");
  }
}