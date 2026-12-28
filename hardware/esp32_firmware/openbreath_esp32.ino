
#include <Wire.h>
#include <Adafruit_SGP40.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OpenBreath - ESP32-S3
// Initial sensor acquisition firmware

#define SDA_PIN 8
#define SCL_PIN 9

#define MQ_SENSOR_PIN 4

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SGP40 sgp;
Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);
  analogReadResolution(12);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not detected");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("OpenBreath");
  display.println("Initializing...");
  display.display();

  if (!sgp.begin()) {
    Serial.println("SGP40 not detected");
  } else {
    Serial.println("SGP40 ready");
  }

  pinMode(MQ_SENSOR_PIN, INPUT);
}

void loop() {
  int mqValue = analogRead(MQ_SENSOR_PIN);

  uint16_t sgpRaw = 0;

  if (sgp.begin()) {
    sgpRaw = sgp.measureRaw(0x8000, 0x6666);
  }

  Serial.print("MQ Raw: ");
  Serial.print(mqValue);

  Serial.print(" | SGP40 Raw: ");
  Serial.println(sgpRaw);

  display.clearDisplay();
  display.setCursor(0, 0);

  display.println("OpenBreath");
  display.println("----------------");
  display.print("MQ Raw: ");
  display.println(mqValue);

  display.print("SGP40 Raw: ");
  display.println(sgpRaw);

  display.println("Sensor Monitoring");
  display.display();

  delay(1000);
}
