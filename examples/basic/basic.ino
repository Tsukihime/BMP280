#include <BMP280.h>

BMP280 bmp;

void setup() {
  Serial.begin(115200);
  
  if (!bmp.begin()) {
    Serial.println("Failed to find BMP280!");
    while (1);
  }
}

void loop() {
  bmp.measure();

  float temp = bmp.getTemperature() / 100.0;
  float press = bmp.getPressurePa() / 100.0;

  Serial.print("Temperature: "); Serial.print(temp, 2); Serial.println(" °C");
  Serial.print("Pressure: ");    Serial.print(press, 2); Serial.println(" hPa");
  
  delay(1000);
}
