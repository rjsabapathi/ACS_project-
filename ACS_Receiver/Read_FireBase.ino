void ReadFirebasedata() {



    if (Firebase.RTDB.getInt(&fbdo, "/DeviceControl/Motor_status")) {
        motOR = fbdo.stringData();
        Serial.println("motor : " + motOR);
    }
  

    if (Firebase.RTDB.getInt(&fbdo, "/DeviceData/BME_Temperature")) {
        Temp = fbdo.stringData();
        Serial.println("Temperature : " + Temp);
    }
 
 

if (Firebase.RTDB.getFloat(&fbdo, "/DeviceData/BME_Humidity")) {

  float humVal = fbdo.floatData();   // ✅ read float
  humVal = abs(humVal);              // safety

  HUM = String(humVal, 2);           // ✅ keep 2 digits AFTER decimal

  Serial.println("Humidity : " + HUM);
}



if (Firebase.RTDB.getFloat(&fbdo, "/DeviceData/BME_Pressure")) {

  float presVal = fbdo.floatData();   // ✅ read float
  presVal = abs(presVal);             // safety

  Pressure = String(presVal, 2);      // ✅ keep 2 digits AFTER decimal

  Serial.println("Pressure : " + Pressure);
}


if (Firebase.RTDB.getInt(&fbdo, "/DeviceData/Light_Sensor")) {

  int lightVal = fbdo.intData();   // ✅ correct read
  lightVal = constrain(lightVal, 0, 100);

  Light = String(lightVal);        // convert to string

  Serial.println("Light : " + Light);
}
 
     return;  

}

