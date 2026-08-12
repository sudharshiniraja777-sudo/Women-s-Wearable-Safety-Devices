#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// GSM pins
SoftwareSerial gsm(7, 8);   // RX, TX

// GPS pins
SoftwareSerial gpsSerial(4, 3); // RX, TX
TinyGPSPlus gps;

// Button
#define BUTTON 2

// 📞 Your phone number
String phoneNumber = "+919629433917";

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  gpsSerial.begin(9600);

  pinMode(BUTTON, INPUT_PULLUP);

  Serial.println("Emergency System Ready...");
}

void loop() {

  // Read GPS continuously
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Button pressed
  if (digitalRead(BUTTON) == LOW) {
    delay(100); // debounce

    String message;
      // ✅ GPS WORKING
      float lat = gps.location.lat();
      float lon = gps.location.lng();

      message = "EMERGENCY!\nLive Location:\n";
      message += "https://maps.google.com/?q=";
      message += String(lat, 6);
      message += ",";
      message += String(lon, 6);

      Serial.println("GPS Location Sent");

    sendSMS(message);

    delay(5000); // avoid multiple sends
  }
}

// 📩 Function to send SMS
void sendSMS(String msg) {

  gsm.println("AT+CMGF=1"); // Text mode
  delay(1000);

  gsm.print("AT+CMGS=\"");
  gsm.print(phoneNumber);
  gsm.println("\"");
  delay(1000);

  gsm.print(msg);
  delay(500);

  gsm.write(26); // CTRL+Z to send
  delay(5000);

  Serial.println("SMS Sent!");
}
