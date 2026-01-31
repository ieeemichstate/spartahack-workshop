// LIBRARIES
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// GLOBAL VARIABLES
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int count = 0;                 // ← integer counter
bool lastButtonState = HIGH;   // for edge detection

void setup() {
  pinMode(10, INPUT_PULLUP);
  Serial.begin(9600);

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("COUNT:");
  display.display();
}

void loop() {

  // repeatedly detect if button is pressed or not.
  // if pressed, increment count by 1 and print on screen.
  bool buttonState = digitalRead(10);

  // detect button press (HIGH → LOW)
  if (lastButtonState == HIGH && buttonState == LOW) {
    count++;   // increment counter
    Serial.println(count);
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("COUNT:");
    display.setCursor(0, 20);
    display.println(count);
    display.display();
    delay(200);
  }

  lastButtonState = buttonState;
}
