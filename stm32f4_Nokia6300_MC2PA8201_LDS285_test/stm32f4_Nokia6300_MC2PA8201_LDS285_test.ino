#include <Adafruit_GFX.h>

// Управляющие пины дисплея (шина данных D0-D7 подключена к PA0-PA7)
#define LCD_WR    PB0
#define LCD_RS    PB1
#define LCD_RST   PB10
#define LCD_RD    PB11

// Если красный и синий цвета перепутаны -> поменяйте false на true
#define SWAP_RED_BLUE   false  

// Стандартные цвета RGB565
#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

class Nokia6300_GFX : public Adafruit_GFX {
  public:
    Nokia6300_GFX() : Adafruit_GFX(240, 320) {}

    // Конвертация 24-битного цвета (R, G, B) в 16-битный формат RGB565
    uint16_t color565(uint8_t r, uint8_t g, uint8_t b) {
      return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
    }

    inline void writeBus(uint8_t data) {
      GPIOA->ODR = (GPIOA->ODR & 0xFF00) | data;
      GPIOB->BSRR = (1 << (0 + 16)); // PB0 (WR) LOW
      __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
      __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
      GPIOB->BSRR = (1 << 0);        // PB0 (WR) HIGH
      __NOP(); __NOP(); __NOP(); __NOP();
    }

    void writeCommand(uint8_t cmd) {
      GPIOB->BSRR = (1 << (1 + 16)); // RS = LOW
      writeBus(cmd);
    }

    void writeData(uint8_t data) {
      GPIOB->BSRR = (1 << 1);        // RS = HIGH
      writeBus(data);
    }

    void begin() {
      for (int i = 0; i < 8; i++) {
        pinMode(PA0 + i, OUTPUT);
      }
      pinMode(LCD_WR, OUTPUT);
      pinMode(LCD_RS, OUTPUT);
      pinMode(LCD_RST, OUTPUT);
      pinMode(LCD_RD, OUTPUT);

      digitalWrite(LCD_WR, HIGH);
      digitalWrite(LCD_RS, HIGH);
      digitalWrite(LCD_RD, HIGH);

      // Аппаратный сброс при подаче питания
      digitalWrite(LCD_RST, LOW);
      delay(400);
      digitalWrite(LCD_RST, HIGH);
      delay(200);

      // Инициализация MC2PA8201 / LDS285
      writeCommand(0x11); // Sleep Out
      delay(200);

      writeCommand(0x3A); // Interface Pixel Format
      writeData(0x07);    // 24-bit режим (3 байта на пиксель: R, G, B)

      writeCommand(0x13); // Normal Display Mode ON
      writeCommand(0x20); // Display Inversion OFF

      writeCommand(0x29); // Display ON
      delay(50);
    }

    void setWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
      writeCommand(0x2A);
      writeData(x0 >> 8); writeData(x0 & 0xFF);
      writeData(x1 >> 8); writeData(x1 & 0xFF);

      writeCommand(0x2B);
      writeData(y0 >> 8); writeData(y0 & 0xFF);
      writeData(y1 >> 8); writeData(y1 & 0xFF);

      writeCommand(0x2C);
    }

    void drawPixel(int16_t x, int16_t y, uint16_t color) override {
      if ((x < 0) || (x >= _width) || (y < 0) || (y >= _height)) return;
      setWindow(x, y, x, y);
      
      uint8_t r = (color >> 8) & 0xF8;
      uint8_t g = (color >> 3) & 0xFC;
      uint8_t b = (color << 3) & 0xF8;

      GPIOB->BSRR = (1 << 1);
      writeBus(r); writeBus(g); writeBus(b);
    }

    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override {
      if ((x >= _width) || (y >= _height)) return;
      if ((x + w - 1) >= _width)  w = _width  - x;
      if ((y + h - 1) >= _height) h = _height - y;

      setWindow(x, y, x + w - 1, y + h - 1);
      uint32_t totalPixels = (uint32_t)w * h;
      
      uint8_t r = (color >> 8) & 0xF8;
      uint8_t g = (color >> 3) & 0xFC;
      uint8_t b = (color << 3) & 0xF8;

      GPIOB->BSRR = (1 << 1);
      for (uint32_t i = 0; i < totalPixels; i++) {
        writeBus(r); writeBus(g); writeBus(b);
      }
    }

    void fillScreen(uint16_t color) override {
      fillRect(0, 0, _width, _height, color);
    }

    void setRotation(uint8_t r) override {
      rotation = r % 4;
      uint8_t madctl = 0x00;
      switch (rotation) {
        case 0: madctl = 0x00; _width = 240; _height = 320; break;
        case 1: madctl = 0x60; _width = 320; _height = 240; break;
        case 2: madctl = 0xC0; _width = 240; _height = 320; break;
        case 3: madctl = 0xA0; _width = 320; _height = 240; break;
      }
      if (SWAP_RED_BLUE) {
        madctl |= 0x08;
      }
      writeCommand(0x36);
      writeData(madctl);
    }
};

Nokia6300_GFX tft;

// --- СТАНДАРТНЫЕ ТЕСТЫ ADAFRUIT_GFX ---

void testFillScreen() {
  tft.fillScreen(BLACK);
  tft.fillScreen(RED);
  tft.fillScreen(GREEN);
  tft.fillScreen(BLUE);
  tft.fillScreen(BLACK);
}

void testText() {
  tft.fillScreen(BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(1);
  tft.println("Hello World!");
  tft.setTextColor(YELLOW); tft.setTextSize(2);
  tft.println(1234.56);
  tft.setTextColor(RED);    tft.setTextSize(3);
  tft.println(0xDEADBEEF, HEX);
  tft.println();
  tft.setTextColor(GREEN);
  tft.setTextSize(5);
  tft.println("Groop");
  tft.setTextSize(2);
  tft.println("I implore thee,");
  tft.setTextSize(1);
  tft.println("my foonting turlingdromes.");
  tft.println("And hooptiously drangle me");
  tft.println("with crinkly bindlewurdles,");
  tft.println("Or I will rend thee");
  tft.println("in the gobberwarts");
  tft.println("with my blurglecruncheon,");
  tft.println("see if I don't!");
}

void testLines(uint16_t color) {
  int x1, y1, x2, y2;
  int w = tft.width();
  int h = tft.height();

  tft.fillScreen(BLACK);
  x1 = y1 = 0;
  y2 = h - 1;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = w - 1;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = w - 1;
  y1 = 0;
  y2 = h - 1;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = 0;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = 0;
  y1 = h - 1;
  y2 = 0;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = w - 1;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = w - 1;
  y1 = h - 1;
  y2 = 0;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = 0;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);
}

void testFastLines(uint16_t color1, uint16_t color2) {
  int x, y;
  int w = tft.width();
  int h = tft.height();

  tft.fillScreen(BLACK);
  for (y = 0; y < h; y += 5) tft.drawFastHLine(0, y, w, color1);
  for (x = 0; x < w; x += 5) tft.drawFastVLine(x, 0, h, color2);
}

void testRects(uint16_t color) {
  int n, i, i2;
  int cx = tft.width()  / 2;
  int cy = tft.height() / 2;

  tft.fillScreen(BLACK);
  n = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = 2; i < n; i += 6) {
    i2 = i / 2;
    tft.drawRect(cx - i2, cy - i2, i, i, color);
  }
}

void testFilledRects(uint16_t color1, uint16_t color2) {
  int n, i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  n = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = n; i > 0; i -= 6) {
    i2 = i / 2;
    tft.fillRect(cx - i2, cy - i2, i, i, color1);
    tft.drawRect(cx - i2, cy - i2, i, i, color2);
  }
}

void testFilledCircles(uint8_t radius, uint16_t color) {
  int x, y;
  int w = tft.width();
  int h = tft.height();
  int r2 = radius * 2;

  tft.fillScreen(BLACK);
  for (x = radius; x < w; x += r2) {
    for (y = radius; y < h; y += r2) {
      tft.fillCircle(x, y, radius, color);
    }
  }
}

void testCircles(uint8_t radius, uint16_t color) {
  int x, y;
  int r2 = radius * 2;
  int w = tft.width()  + radius;
  int h = tft.height() + radius;

  for (x = 0; x < w; x += r2) {
    for (y = 0; y < h; y += r2) {
      tft.drawCircle(x, y, radius, color);
    }
  }
}

void testTriangles() {
  int n, i;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  n = (cx < cy) ? cx : cy;
  for (i = 0; i < n; i += 5) {
    tft.drawTriangle(
      cx    , cy - i,
      cx - i, cy + i,
      cx + i, cy + i,
      tft.color565(0, 0, i));
  }
}

void testFilledTriangles() {
  int i;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  int start = (cx < cy) ? cx : cy;
  for (i = start; i > 10; i -= 5) {
    tft.fillTriangle(cx, cy - i, cx - i, cy + i, cx + i, cy + i,
      tft.color565(0, i, i));
    tft.drawTriangle(cx, cy - i, cx - i, cy + i, cx + i, cy + i,
      tft.color565(i, i, 0));
  }
}

void testRoundRects() {
  int w, i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  w = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = 0; i < w; i += 6) {
    i2 = i / 2;
    tft.drawRoundRect(cx - i2, cy - i2, i, i, i / 8, tft.color565(i, 0, 0));
  }
}

void testFilledRoundRects() {
  int i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  int start = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = start; i > 20; i -= 6) {
    i2 = i / 2;
    tft.fillRoundRect(cx - i2, cy - i2, i, i, i / 8, tft.color565(0, i, 0));
  }
}

void setup() {
  tft.begin();

  // Последовательный запуск всех графических тестов Adafruit
  testFillScreen();
  delay(500);

  testText();
  delay(3000);

  testLines(CYAN);
  delay(500);

  testFastLines(RED, BLUE);
  delay(500);

  testRects(GREEN);
  delay(500);

  testFilledRects(YELLOW, MAGENTA);
  delay(500);

  testFilledCircles(10, MAGENTA);
  testCircles(10, WHITE);
  delay(500);

  testTriangles();
  delay(500);

  testFilledTriangles();
  delay(500);

  testRoundRects();
  delay(500);

  testFilledRoundRects();
  delay(500);
}

void loop() {
  // Демонстрация всех 4 ориентаций экрана (0, 1, 2, 3)
  for (uint8_t rotation = 0; rotation < 4; rotation++) {
    tft.setRotation(rotation);
    testText();
    delay(2000);
  }
}
