#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_PM25AQI.h>

// --- OLED Configuration ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
// 0x3C is the standard I2C address for 0.96" OLEDs
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Sensor Configuration ---
Adafruit_PM25AQI aqi = Adafruit_PM25AQI();

void setup() {
  // Main USB serial for computer debugging
  Serial.begin(115200);
  
  // ESP32 Hardware Serial 2 (RX=16, TX=17, baud=9600)
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  // Initialize the OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 OLED allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  display.println("Booting Sensor...");
  display.display();

  // Initialize the PMSA003 over Serial2
  if (!aqi.begin_UART(&Serial2)) {
    Serial.println(F("Could not find PMSA003 sensor! Check wiring."));
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Sensor Error!");
    display.display();
    for(;;); 
  }
  
  Serial.println(F("PMSA003 found!"));
}

void loop() {
  PM25_AQI_Data data;
  
  // Attempt to read data. If it fails, wait and try again.
  if (!aqi.read(&data)) {
    Serial.println("No data found, retrying...");
    delay(500);  
    return;
  }

  // --- Display the Raw Data ---
  display.clearDisplay();
  display.setCursor(0, 0);
  
  // Title
  display.setTextSize(1);
  display.println("Raw Particulates");
  display.println("---------------------");
  
  // The actual particle concentrations in micrograms per cubic meter (ug/m3)
  display.print("PM 1.0: "); display.print(data.pm10_env); display.println(" ug/m3");
  display.print("PM 2.5: "); display.print(data.pm25_env); display.println(" ug/m3");
  display.print("PM 10 : "); display.print(data.pm100_env); display.println(" ug/m3");
  
  display.display();
  
  // Print to the Serial Monitor as well
  Serial.print("PM2.5: ");
  Serial.println(data.pm25_env);

  // Update every 2 seconds
  delay(2000);
}