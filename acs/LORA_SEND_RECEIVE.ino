bool waitAUX(uint16_t timeout = 2000) {
  unsigned long start = millis();

  while (digitalRead(AUX) == LOW) {
    if (millis() - start > timeout) {
      Serial.println("⚠ AUX Timeout");
      return false;
    }
    delay(1);
  }

  delay(2);
  return true;
}

// ===============================
// NORMAL MODE
// ===============================
void setNormalMode() {
  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);
  waitAUX();
}

// ===============================
// WAKEUP MODE
// ==============================
void setWakeUpMode() {
  digitalWrite(M0, HIGH);
  digitalWrite(M1, LOW);
  waitAUX();
}
// ===============================
// SLEEP  MODE
// ===============================
void setSleepMode() {
  digitalWrite(M0, HIGH);
  digitalWrite(M1, HIGH);
  waitAUX();
}

// ===============================
// LORA SEND
// ===============================

void sendDataToLoRa() {

  String formattedAlarmTime = alarmTime;
  formattedAlarmTime.replace(":", ".");

  String motorstatus = Motor_Status ? "ON" : "OFF";

  DateTime now = rtc.now();
  String formattedTime =
      String(now.hour()) + "." + String(now.minute()) + "." + String(now.second());
  String formatedDate =
      String(now.day()) + "." + String(now.month()) + "." + String(now.year());

  String data = "";
  data += formattedTime + ",";
  data += formatedDate + ",";
  data += String(shuntVoltage) + ",";
  data += String(busVoltage) + ",";
  data += String(h) + ",";
  data += String(t) + ",";
  data += formattedAlarmTime + ",";
  data += ImpectDetetection + ",";
  data += ina219Status + ",";
  data += RTCStatus + ",";
  data += String(lightPercentage) + ",";
  data += motorstatus + ",";
  data += String(alarmEnabled ? 1 : 0) + ",";
  data += String(g_temperature) + ",";
  data += String(g_humidity) + ",";
  data += String(g_pressure);
  data += "#";   // END MARKER

Serial.println("➡ WakeUp Mode");
  setWakeUpMode();
  if (!waitAUX()) return;

  delay(100);   // IMPORTANT

  Serial.println("➡ Normal Mode");
  setNormalMode();
  if (!waitAUX()) return;

  Serial.println("➡ Sending...");
  Lora.print(data);
  Lora.flush();        // ensure complete TX
  if (!waitAUX()) return;

  delay(50);

  Serial.print("📤 Sent: ");
  Serial.println(data);

  Serial.println("➡ Sleep Mode");
  setSleepMode();
  waitAUX();
}





/*
void loraSend(String msg) {
  setNormalMode();
  waitAUX();
  Lora.print(msg);
  waitAUX();
  Serial.print("📤 Sent: ");
  Serial.println(msg);
}
*/


















/*

// ===============================
// LORA RECEIVE
// ===============================
void loraReceive() {
  if (Lora.available()) {
    String incoming = Lora.readString();
    Serial.print("📩 Received: ");
    Serial.println(incoming);

    // ---------- ACK Reply ----------
    if (incoming.startsWith("MSG:")) {
      Lora.print("ACK");
      Serial.println("✔ ACK Sent");
    }
  }
}

*/


void loraReceive() {
  String incoming = "";

  while (Lora.available()) {
    char c = Lora.read();
    incoming += c;
  }

  if (incoming.length() > 0) {
    Serial.print("📩 Received: ");
    Serial.println(incoming);

    if (incoming.startsWith("MSG:")) {
      Lora.print("ACK#");
      Serial.println("✔ ACK Sent");
    }
  }
}