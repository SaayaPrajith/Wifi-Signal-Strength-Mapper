#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int getQuality(int rssi) {
  if (rssi <= -100)
    return 0;
  else if (rssi >= -50)
    return 100;
  else
    return 2 * (rssi + 100);
}

String getStatus(int quality) {
  if (quality >= 80)
    return "Excellent";
  else if (quality >= 60)
    return "Good";
  else if (quality >= 40)
    return "Fair";
  else if (quality >= 20)
    return "Weak";
  else
    return "Very Weak";
}

void setup() {

  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Wire.begin(21,22);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED NOT FOUND");
    while(true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(8,18);
  display.println("WiFi");
  display.println("Mapper");
  display.display();

  delay(2000);
}

void loop() {

  int n = WiFi.scanNetworks();

  if(n == 0){

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0,0);
    display.println("No WiFi Found");
    display.display();

    Serial.println("No WiFi Found");

  }

  else{

    int strongest = 0;

    for(int i=1;i<n;i++){
      if(WiFi.RSSI(i) > WiFi.RSSI(strongest))
        strongest = i;
    }

    String ssid = WiFi.SSID(strongest);
    int rssi = WiFi.RSSI(strongest);
    int quality = getQuality(rssi);
    String status = getStatus(quality);

    Serial.println("================================");
    Serial.println("WiFi Signal Strength Mapper");
    Serial.println("================================");
    Serial.print("SSID: ");
    Serial.println(ssid);
    Serial.print("RSSI: ");
    Serial.print(rssi);
    Serial.println(" dBm");
    Serial.print("Quality: ");
    Serial.print(quality);
    Serial.println("%");
    Serial.print("Status: ");
    Serial.println(status);
    Serial.print("Channel: ");
    Serial.println(WiFi.channel(strongest));
    Serial.print("Networks Found: ");
    Serial.println(n);

    display.clearDisplay();

    display.setTextSize(1);

    display.setCursor(0,0);
    display.println("WiFi Mapper");

    display.drawLine(0,10,128,10,SSD1306_WHITE);

    display.setCursor(0,14);
    display.print("SSID:");
    display.println(ssid.substring(0,14));

    display.setCursor(0,28);
    display.print("RSSI:");
    display.print(rssi);
    display.println(" dBm");

    display.setCursor(0,40);
    display.print("Quality:");
    display.print(quality);
    display.println("%");

    display.setCursor(0,52);
    display.print(status);

    display.display();
  }

  delay(5000);
}