#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>

// ピン定義
//#define TFT_CS   10
//#define TFT_DC    8
//#define TFT_RST   9
//#define TOUCH_CS  4
//#define TOUCH_IRQ 2

#define TFT_CS       5    // CS
#define TFT_RST      27   // Reset 
#define TFT_DC       26   // DC
#define TFT_MOSI     23   // MOSI
#define TFT_CLK      18   // Clock
#define TFT_MISO     19   // MISO
#define TOUCH_CS  2
#define TOUCH_IRQ 15



Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

// 画面サイズ（横向き）
#define SCREEN_W 320
#define SCREEN_H 240

// タッチ座標→液晶座標のマッピング（要キャリブレーション）
#define TOUCH_X_MIN  300
#define TOUCH_X_MAX  3800
#define TOUCH_Y_MIN  300
#define TOUCH_Y_MAX  3800

// ボタンの定義（x, y, 幅, 高さ）
struct Button {
  int x, y, w, h;
  const char* label;
  uint16_t color;
};

// 3つのメニューボタン
Button buttons[] = {
  {20,  60, 280, 40, "LED ON",    ILI9341_GREEN},
  {20, 110, 280, 40, "LED OFF",   ILI9341_RED},
  {20, 160, 280, 40, "INFO",      ILI9341_CYAN}
};
const int BTN_COUNT = 3;

// タッチ座標を液晶のピクセル座標に変換
int mapTouch(int val, int minVal, int maxVal, int screenSize) {
  return map(val, minVal, maxVal, 0, screenSize);
}

void drawMenu() {
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 20);
  tft.println("Select Menu:");

  for (int i = 0; i < BTN_COUNT; i++) {
    Button& b = buttons[i];
    tft.fillRoundRect(b.x, b.y, b.w, b.h, 8, b.color); // 角丸ボタン
    tft.setTextColor(ILI9341_BLACK);
    tft.setTextSize(2);
    tft.setCursor(b.x + 10, b.y + 12);
    tft.print(b.label);
  }
}

void handleButton(int idx) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);

  if (idx == 0) {
    tft.println("LED: ON");
    digitalWrite(13, HIGH); // D5に付けた外付けLEDを点灯（D13はSPIのSCKで使用中）
  } else if (idx == 1) {
    tft.println("LED: OFF");
    digitalWrite(13, LOW);  // D5に付けた外付けLEDを消灯
  } else if (idx == 2) {
    tft.println("Arduino TFT UI");
    tft.setCursor(10, 40);
    tft.println("ILI9341 + XPT2046");
    tft.setCursor(10, 70);
    tft.println("Touch Menu Demo");
  }

  // 2秒後にメニューに戻る
  delay(2000);
  drawMenu();
}

void setup() {
  pinMode(5, OUTPUT); // LEDはD5へ（D13はTFTのSCKなのでLED_BUILTINは使えない）
  tft.begin();
  tft.setRotation(3);
  ts.begin();
  ts.setRotation(1);
  drawMenu(); // 最初にメニューを描画
}

void loop() {
  if (!ts.touched()) return;

  TS_Point p = ts.getPoint();

  // 生座標 → 液晶ピクセル座標に変換
  int px = mapTouch(p.x, TOUCH_X_MIN, TOUCH_X_MAX, SCREEN_W);
  int py = mapTouch(p.y, TOUCH_Y_MIN, TOUCH_Y_MAX, SCREEN_H);

  // どのボタンが押されたか判定
  for (int i = 0; i < BTN_COUNT; i++) {
    Button& b = buttons[i];
    if (px >= b.x && px <= b.x + b.w &&
        py >= b.y && py <= b.y + b.h) {
      handleButton(i);
      break;
    }
  }
  delay(150); // チャタリング防止
}

