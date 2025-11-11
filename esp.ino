#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#define DATABASE_URL "https://lora-pv-sub-default-rtdb.firebaseio.com/"
#define API_KEY "AIzaSyBU49qylruP0wqxluhXpkcBgPJwX6ZfSbE"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

String data = "";
bool signupOK = false;

void setup() {
    Serial.begin(9600);
    WiFi.begin("KubeTech", "KubeTech@123");

    while (WiFi.status() != WL_CONNECTED) {
        delay(200);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected!");

    config.api_key = API_KEY;
    config.database_url = DATABASE_URL;

    if (Firebase.signUp(&config, &auth, "", "")) {
        Serial.println("Firebase authentication successful!");
        signupOK = true;
    } else {
        Serial.printf("Firebase signup error: %s\n", config.signer.signupError.message.c_str());
    }

    config.token_status_callback = tokenStatusCallback;
    Firebase.begin(&config, &auth);
    Firebase.reconnectWiFi(true);
}



void loop() {
    // Read and process incoming serial data
    while (Serial.available() > 0) {
        char c = Serial.read();
        if (c == '\n') {  // End of line received
            Serial.println("Received: " + data);

            // Parse data and update Firebase
            int firstComma = data.indexOf(',');
            int secondComma = data.indexOf(',', firstComma + 1);
            int thirdComma = data.indexOf(',', secondComma + 1);
            int fourthComma = data.indexOf(',', thirdComma + 1);

            if (firstComma != -1 && secondComma != -1 && thirdComma != -1 && fourthComma != -1) {
                float R = data.substring(0, firstComma).toFloat();
                float V = data.substring(firstComma + 1, secondComma).toFloat();
                float I = data.substring(secondComma + 1, thirdComma).toFloat();
                float T = data.substring(thirdComma + 1, fourthComma).toFloat();
                float H = data.substring(fourthComma + 1).toFloat();
                
                

                Serial.println("Parsed Data:");
                Serial.println("Current (I): " + String(I));
                Serial.println("Voltage (V): " + String(V));
                Serial.println("Temperature (T): " + String(T));
                Serial.println("Humidity (H): " + String(H));

                // Update Firebase
                if (signupOK) {
                    Firebase.RTDB.setFloat(&fbdo, "random/current", I);
                    Firebase.RTDB.setFloat(&fbdo, "random/voltage", V);
                    Firebase.RTDB.setFloat(&fbdo, "random/temperature", T);
                    Firebase.RTDB.setFloat(&fbdo, "random/humidity", H);
                }
                delay (2000);
            } else {
                Serial.println("Error: Data format mismatch");
            }

            data = "";  // Clear buffer for the next set of data
        } else {
            data += c;  // Append character to buffer
        }
    }
}
