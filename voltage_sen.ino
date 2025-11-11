const float arduinoVCC = 5.01;//Your Arduino voltage
unsigned long ValueR1 = 5445;
unsigned long ValueR2 = 10000;
double Voltage_Source = 15;
const int alanogPin = A0;//the pin connecting the voltage. 
const int inputResolution =1023;//works with most Arduino boards
const float average_of = 500;//Average of 500 readings
float voltage;
#include "DHT.h"
#define DHTPIN 7 // what pin we're connected to
#define DHTTYPE DHT11 // DHT 11
DHT dht(DHTPIN, DHTTYPE);
#include <SPI.h>
#include <LoRa.h>
int counter = 11;

void setup() {
  Serial.begin(9600);
  Serial.println("DHTxx test!");
  dht.begin();
  delay(500);
  while (!Serial);
  Serial.println("LoRa Sender");
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
}

void loop() {
  readVoltage();
  Serial.print("<");
  Serial.print("1.23");
  Serial.print(",");
  Serial.print(getVoltageAverage());
  int adc = analogRead(A1);
  float voltage = adc*5/1023.0;
  float current = (voltage-2.5)/0.185;
  if (current < 0.1) {
    current = 0;
  }
  Serial.print(",");
  Serial.print(current);

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  Serial.print(",");
Serial.print(t);
Serial.print(",");
Serial.print(h);
Serial.println(">");
  LoRa.beginPacket();
  LoRa.print("hello ");
  LoRa.print(counter);
  LoRa.print(",");
  LoRa.print(getVoltageAverage());
  LoRa.print(",");
  LoRa.print(current);
  LoRa.print(",");
  LoRa.print(t);
  LoRa.print(",");
  LoRa.print(h);
  LoRa.endPacket();
delay(1000);
}

void readVoltage(){
    int A0Value = analogRead(alanogPin);
    float voltage_sensed = A0Value * (arduinoVCC / (float)inputResolution);       
  voltage = voltage_sensed * ( 1 + ( (float) ValueR2 /  (float) ValueR1) );
}

float getVoltageAverage(){
    float voltage_temp_average=0;
    for(int i=0; i < average_of; i++)
    {
       readVoltage();
       voltage_temp_average +=voltage;
    }
  return voltage_temp_average / average_of;
}
