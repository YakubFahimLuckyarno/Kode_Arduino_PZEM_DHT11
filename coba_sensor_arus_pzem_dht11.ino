#include <PZEM004Tv30.h>
#include "DHT.h"

#define PZEM_RX_PIN 16
#define PZEM_TX_PIN 17

#define DHTPIN 12
#define DHTTYPE DHT22

PZEM004Tv30 pzem(Serial2, PZEM_RX_PIN, PZEM_TX_PIN);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // put your setup code here,m to run once:
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, PZEM_RX_PIN, PZEM_TX_PIN);
  Serial.println("PZEM-004T V3.0 Power Meter - ESP32");
  Serial.println(F("DHTxx test!"));

  // Dibuka untuk reset energy counter
  // pzem.resetEnergy();
  dht.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("Custom Address: ");
  Serial.println(pzem.readAddress(), HEX);

  // Baca data sensor PZEM
  float voltage = pzem.voltage();
  float current = pzem.current();
  float power = pzem.power();
  float energy = pzem.energy();
  float frequency = pzem.frequency();
  float pf = pzem.pf();

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);

  // Periksa apakah data valid
    // if(isnan(voltage)){
    //     Serial.println("Error reading voltage");
    // } else if (isnan(current)) {
    //     Serial.println("Error reading current");
    // } else if (isnan(power)) {
    //     Serial.println("Error reading power");
    // } else if (isnan(energy)) {
    //     Serial.println("Error reading energy");
    // } else if (isnan(frequency)) {
    //     Serial.println("Error reading frequency");
    // } else if (isnan(pf)) {
    //     Serial.println("Error reading power factor");
    // } else {

        // Print the values to the Serial console
        Serial.print("Voltage: ");      Serial.print(voltage);      Serial.println("V");
        Serial.print("Current: ");      Serial.print(current);      Serial.println("A");
        Serial.print("Power: ");        Serial.print(power);        Serial.println("W");
        Serial.print("Energy: ");       Serial.print(energy,3);     Serial.println("kWh");
        Serial.print("Frequency: ");    Serial.print(frequency, 1); Serial.println("Hz");
        Serial.print("PF: ");           Serial.println(pf);
        Serial.print("Humidity: ");     Serial.println(h);
        Serial.print("% Temperature: "); Serial.print(t);           Serial.println("°C");         
        Serial.print("% Temperature: "); Serial.print(f);           Serial.println("°F");
        Serial.print("Heat index: ");   Serial.print(hic);          Serial.println("°C");
        Serial.print("Heat index: ");   Serial.print(hif);          Serial.println("°F");
    // }

    Serial.println();
    delay(2000);
}
