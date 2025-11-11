#include<LiquidCrystal.h>
#include <SPI.h>
#include <LoRa.h>

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
#define ss 10
#define rst 9
#define dio0 2

void setup() {
  Serial.begin(9600);
  lcd.begin(20, 4);
  lcd.clear();
  while (!Serial);

  LoRa.setPins(ss, rst, dio0);

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    lcd.setCursor(0, 0);
    lcd.print("LoRa Error! ");
    while (1);
  }
  Serial.println("LoRa Initializing OK!");
  lcd.setCursor(0, 0);
  lcd.print("LoRa is OK! ");
  lcd.setCursor(0, 1);
  lcd.print("Received packet");
  delay(3000);
  lcd.clear();
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String LoRaData = "";
    while (LoRa.available()) {
      LoRaData += (char)LoRa.read();
    }
    Serial.print("Received packet: ");
    Serial.println(LoRaData);
    

    // Splitting the received data
    int firstComma = LoRaData.indexOf(',');
    int secondComma = LoRaData.indexOf(',', firstComma + 1);
    int thirdComma = LoRaData.indexOf(',', secondComma + 1);
    int fourthComma = LoRaData.indexOf(',', thirdComma + 1);

    if (firstComma != -1 && secondComma != -1 && thirdComma != -1 && fourthComma != -1) {
      String voltage = LoRaData.substring(firstComma + 1, secondComma);
      String current = LoRaData.substring(secondComma + 1, thirdComma);
      String temperature = LoRaData.substring(thirdComma + 1, fourthComma);
      String humidity = LoRaData.substring(fourthComma + 1);
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("V:");
      lcd.print(voltage);
      lcd.print(" I:");
      lcd.print(current);
      
      lcd.setCursor(0, 1);
      lcd.print("T:");
      lcd.print(temperature);
      lcd.print(" H:");
      lcd.print(humidity);
    }

    Serial.print("RSSI: ");
    Serial.println(LoRa.packetRssi());
  }
}
