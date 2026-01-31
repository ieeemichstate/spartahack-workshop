#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <IRremote.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// IR receiver
int receiver = 7;
IRrecv irrecv(receiver);
uint32_t last_decodedRawData = 0;

// ---------- OLED helper ----------
void showOnOLED(const char* text) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(text);
  display.display();
}

// ---------- IR decode ----------
void translateIR() {
  if (irrecv.decodedIRData.flags) {
    irrecv.decodedIRData.decodedRawData = last_decodedRawData;
  }

  switch (irrecv.decodedIRData.decodedRawData) {
    case 0xBA45FF00: showOnOLED("POWER"); break;
    case 0xB847FF00: showOnOLED("FUNC"); break;
    case 0xB946FF00: showOnOLED("VOL+"); break;
    case 0xBB44FF00: showOnOLED("BACK"); break;
    case 0xBF40FF00: showOnOLED("PAUSE"); break;
    case 0xBC43FF00: showOnOLED("FWD"); break;
    case 0xF807FF00: showOnOLED("DOWN"); break;
    case 0xEA15FF00: showOnOLED("VOL-"); break;
    case 0xF609FF00: showOnOLED("UP"); break;
    case 0xE916FF00: showOnOLED("0"); break;
    case 0xF30CFF00: showOnOLED("1"); break;
    case 0xE718FF00: showOnOLED("2"); break;
    case 0xA15EFF00: showOnOLED("3"); break;
    case 0xF708FF00: showOnOLED("4"); break;
    case 0xE31CFF00: showOnOLED("5"); break;
    case 0xA55AFF00: showOnOLED("6"); break;
    case 0xBD42FF00: showOnOLED("7"); break;
    case 0xAD52FF00: showOnOLED("8"); break;
    case 0xB54AFF00: showOnOLED("9"); break;
    default: showOnOLED("UNKNOWN");
  }

  last_decodedRawData = irrecv.decodedIRData.decodedRawData;
  delay(300);
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(9600);

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  showOnOLED("READY");

  irrecv.enableIRIn();
}

// ---------- LOOP ----------
void loop() {
  if (irrecv.decode()) {
    translateIR();
    irrecv.resume();
  }
}
