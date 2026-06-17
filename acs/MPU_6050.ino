 void impectDetection() {
   sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Subtract initial offsets
    float correctedAx = a.acceleration.x - accelOffsetX;
    float correctedAy = a.acceleration.y - accelOffsetY;
    float correctedAz = a.acceleration.z - accelOffsetZ;

    float correctedGx = g.gyro.x - gyroOffsetX;
    float correctedGy = g.gyro.y - gyroOffsetY;
    float correctedGz = g.gyro.z - gyroOffsetZ;

    // Define motion thresholds
    float forwardThreshold = 2.0;  
    float reverseThreshold = -2.0; 

    // Check motion direction
    if (correctedAx > forwardThreshold) {
       
        Serial.println("Moving Forward");
    } else if (correctedAx < reverseThreshold) {
       
        Serial.println("Moving Backward");
    }

    // **Impact Detection**
    if (abs(correctedAx) > impactThreshold || abs(correctedAy) > impactThreshold || abs(correctedAz) > impactThreshold) {
        Serial.println("⚠️ Impact Detected! ⚠️");
        digitalWrite(buzzer, HIGH);
        delay(1000);
        digitalWrite(buzzer, LOW); // Turn OFF
        delay(1000);
        ImpectDetetection = "Detected !!";
    }
    else{
        ImpectDetetection = "Normal";


   }
    // Print Corrected Accelerometer Data
    Serial.print("Accel X: "); Serial.print(correctedAx); Serial.print(" m/s² ");
    acclerometer = String(correctedAx)+","+String(correctedAy)+","+String(correctedAz);
   // Serial.print("Y: "); Serial.print(correctedAy); Serial.print(" m/s² ");
   // Serial.print("Z: "); Serial.println(correctedAz); Serial.print(" m/s² ");

    // Print Corrected Gyroscope Data
    Serial.print("Gyro X: "); Serial.print(correctedGx); Serial.print(" rad/s ");
    Gyroscope = String(correctedGx)+","+String(correctedGy)+","+String(correctedGz);
    //Serial.print("Y: "); Serial.print(correctedGy); Serial.print(" rad/s ");
    //Serial.print("Z: "); Serial.println(correctedGz); Serial.print(" rad/s ");

    // Print Temperature
    //Serial.print("Temperature: "); Serial.print(temp.temperature); Serial.println(" °C");

    Serial.println("-------------------------------------------------");
 }


void calibrateSensor() {
    Serial.println("Calibrating... Please keep MPU6050 steady");

    int samples = 100;  // Number of samples to average

    for (int i = 0; i < samples; i++) {
        sensors_event_t a, g, temp;
        mpu.getEvent(&a, &g, &temp);

        accelOffsetX += a.acceleration.x;
        accelOffsetY += a.acceleration.y;
        accelOffsetZ += a.acceleration.z;
        
        gyroOffsetX += g.gyro.x;
        gyroOffsetY += g.gyro.y;
        gyroOffsetZ += g.gyro.z;

        delay(10);  // Small delay to avoid rapid polling
    }

    // Average the offsets
    accelOffsetX /= samples;
    accelOffsetY /= samples;
    accelOffsetZ /= samples;
    
    gyroOffsetX /= samples;
    gyroOffsetY /= samples;
    gyroOffsetZ /= samples;

    Serial.println("Calibration Complete!");
}