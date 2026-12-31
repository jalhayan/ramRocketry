#include <Adafruit_BMP280.h>
#include <Time.h>
#include <Wire.h>
#include <vector>

Adafruit_BMP280 bmp;
std::vector<float> altLog;
const float threshold = 0.5;

const float seaLevelPressure = 1023.028419F;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  if (!bmp.begin(0x76) && !bmp.begin(0x77)) {
    Serial.println("BMP280 not found. Check wiring.");
    while (true)
      delay(1000);
  }

  altLog.reserve(2000);
  altLog.push_back(bmp.readAltitude(seaLevelPressure));
}
void loop() {
  float currentAlt = bmp.readAltitude(seaLevelPressure);
  float pastAlt = altLog.back();
  float altitudeValue = bmp.readAltitude(seaLevelPressure);

  if (abs(currentAlt - prevAlt) > threshold) {
    altLog.push_back(currentAlt);
  }

  Serial.print("Altitude: ");
  Serial.print(bmp.readAltitude(seaLevelPressure));
  Serial.println(" m");
}
