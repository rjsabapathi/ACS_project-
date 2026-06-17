
/*

void ReadFirebasedata() {
    String hh, mm;

    if (Firebase.RTDB.getInt(&fbdo, "APP/alarm_HH")) {
        hh = fbdo.stringData();
        Serial.println("HH Read: " + hh);
    }

    if (Firebase.RTDB.getInt(&fbdo, "APP/alarm_MM")) {
        mm = fbdo.stringData();
        Serial.println("MM Read: " + mm);
    }







    // Ensure HH and MM are valid before storing
    if (!hh.isEmpty() && !mm.isEmpty()) {
        alarmTime = hh + ":" + mm;  // Format as HH:MM
        saveAlarmToEEPROM(alarmTime);  // Store in EEPROM
        Serial.println("Alarm Time Saved: " + alarmTime);
    }
}


*/


/*
String lastRTCSetTime = "";   // Store last updated time


void ReadFirebasedata() {
    int hh_val = -1, mm_val = -1;

    if (Firebase.ready() && Firebase.RTDB.getInt(&fbdo, "/APP/alarm_HH")) {
        hh_val = fbdo.intData();
        Serial.println("HH Read: " + String(hh_val));
    } else {
        Serial.println("HH Read FAILED: " + fbdo.errorReason());
    }

    if (Firebase.ready() && Firebase.RTDB.getInt(&fbdo, "/APP/alarm_MM")) {
        mm_val = fbdo.intData();
        Serial.println("MM Read: " + String(mm_val));
    } else {
        Serial.println("MM Read FAILED: " + fbdo.errorReason());
    }

    // ✅ Validate before use
    if (hh_val >= 0 && mm_val >= 0) {
        alarmTime = String(hh_val) + ":" + String(mm_val);
        saveAlarmToEEPROM(alarmTime);
        Serial.println("Alarm Time Saved: " + alarmTime);
    }
  return;
}
*/



String lastRTCSetTime = "";   // Store last updated time
String dateString = "";


void ReadFirebasedata() {

    int hh_val = -1, mm_val = -1;
    String realtimeString = "";

    // ===== READ HH =====
    if (Firebase.ready() && Firebase.RTDB.getInt(&fbdo, "/APP/alarm_HH")) {
        hh_val = fbdo.intData();
        Serial.println("HH Read: " + String(hh_val));
    } else {
        Serial.println("HH Read FAILED: " + fbdo.errorReason());
    }

    // ===== READ MM =====
    if (Firebase.ready() && Firebase.RTDB.getInt(&fbdo, "/APP/alarm_MM")) {
        mm_val = fbdo.intData();
        Serial.println("MM Read: " + String(mm_val));
    } else {
        Serial.println("MM Read FAILED: " + fbdo.errorReason());
    }

    // ===== READ FULL TIME STRING =====
    if (Firebase.ready() && Firebase.RTDB.getString(&fbdo, "/APP/TIME")) {
        realtimeString = fbdo.stringData();
        Serial.println("TIME Read: " + realtimeString);
    } else {
        Serial.println("TIME Read FAILED: " + fbdo.errorReason());
    }

//===== read full date string ======

if (Firebase.ready() && Firebase.RTDB.getString(&fbdo, "/APP/DATE")) {
    dateString = fbdo.stringData();
    Serial.println("DATE Read: " + dateString);
}

    // ===== SAVE ALARM TIME =====
    if (hh_val >= 0 && mm_val >= 0) {
        alarmTime = String(hh_val) + ":" + String(mm_val);
        saveAlarmToEEPROM(alarmTime);
        Serial.println("Alarm Time Saved: " + alarmTime);
    }

// ===== SET RTC ONLY ONCE =====
if (realtimeString != "") {

    // 🔥 Clean Firebase string
    realtimeString.replace("\"", "");
    realtimeString.trim();

   // Serial.println("Clean TIME: " + realtimeString);

    // 🔥 Ensure correct length
    if (realtimeString.length() >= 8) {

        String formattedTime = realtimeString.substring(0, 8);

       // Serial.println("Formatted TIME: " + formattedTime);

        if (formattedTime != lastRTCSetTime) {

            setrTCTime(formattedTime);   // ✅ your same function

            lastRTCSetTime = formattedTime;

            Serial.println("RTC UPDATED: " + formattedTime);
        }
    } else {
        Serial.println("Invalid TIME from Firebase");
    }
}

if (dateString != "") {

    dateString.replace("\"", "");
    dateString.trim();

    static String lastDate = "";

    if (dateString != lastDate) {

        setRTCDate(dateString);   // ✅ Only date update

        lastDate = dateString;

        Serial.println("DATE UPDATED: " + dateString);
    }
}



}







