#define BLYNK_TEMPLATE_ID "TMPL3mi1lDTCO"
#define BLYNK_TEMPLATE_NAME "Soil Monitoring"
#define BLYNK_AUTH_TOKEN "v_MLnayuK_zT8WL4i6K54rqhd4-bdqW3"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

char ssid[] = "uk";
char pass[] = "12345678";

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define RXD2 16
#define TXD2 17
#define RE_DE 4

uint8_t requestData[8] =
{
  0x01, 0x03, 0x00, 0x00,
  0x00, 0x07, 0x04, 0x08
};

uint8_t responseData[19];

BlynkTimer timer;

void readSensor()
{
  while (Serial2.available())
  {
    Serial2.read();
  }

  digitalWrite(RE_DE, HIGH);
  delay(10);

  Serial2.write(requestData, sizeof(requestData));
  Serial2.flush();

  digitalWrite(RE_DE, LOW);

  delay(300);

  if (Serial2.available() >= 19)
  {
    Serial2.readBytes(responseData, 19);

    float moisture =
      ((responseData[3] << 8) | responseData[4]) / 10.0;

    float temperature =
      ((responseData[5] << 8) | responseData[6]) / 10.0;

    int ec =
      ((responseData[7] << 8) | responseData[8]);

    float ph =
      ((responseData[9] << 8) | responseData[10]) / 10.0;

    int nitrogen =
      ((responseData[11] << 8) | responseData[12]);

    int phosphorus =
      ((responseData[13] << 8) | responseData[14]);

    int potassium =
      ((responseData[15] << 8) | responseData[16]);

    Serial.println("================================");
    Serial.printf("Moisture: %.1f %%\n", moisture);
    Serial.printf("Temperature: %.1f C\n", temperature);
    Serial.printf("EC: %d\n", ec);
    Serial.printf("pH: %.1f\n", ph);
    Serial.printf("Nitrogen: %d\n", nitrogen);
    Serial.printf("Phosphorus: %d\n", phosphorus);
    Serial.printf("Potassium: %d\n", potassium);
    Serial.println("================================");

    Blynk.virtualWrite(V0, moisture);
    Blynk.virtualWrite(V1, temperature);
    Blynk.virtualWrite(V2, ec);
    Blynk.virtualWrite(V3, ph);
    Blynk.virtualWrite(V4, nitrogen);
    Blynk.virtualWrite(V5, phosphorus);
    Blynk.virtualWrite(V6, potassium);

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("M:");
    display.print(moisture);
    display.print("%");

    display.setCursor(70, 0);
    display.print("pH:");
    display.print(ph);

    display.setCursor(0, 16);
    display.print("T:");
    display.print(temperature);
    display.print("C");

    display.setCursor(70, 16);
    display.print("EC:");
    display.print(ec);

    display.setCursor(0, 32);
    display.print("N:");
    display.print(nitrogen);

    display.setCursor(70, 32);
    display.print("P:");
    display.print(phosphorus);

    display.setCursor(0, 48);
    display.print("K:");
    display.print(potassium);

    display.display();
  }
  else
  {
    Serial.println("No Response From Sensor");

    display.clearDisplay();
    display.setCursor(0, 25);
    display.println("Sensor Not Found");
    display.display();
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(RE_DE, OUTPUT);
  digitalWrite(RE_DE, LOW);

  Serial2.begin(4800, SERIAL_8N1, RXD2, TXD2);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED Failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Soil Monitoring");
  display.println("Connecting WiFi...");
  display.display();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(5000L, readSensor);
}

void loop()
{
  Blynk.run();
  timer.run();
}