#include <Arduino.h>
#include "Stepper.h"

Stepper xAxis(5, 4, 3, 2, 12);
Stepper yAxis(6, 7, 10, 9, 8);

struct Point
{
  long x, y;
};

// Simplified cursive-style continuous strokes
Point cursivePath[] = {

    {0, 0},
    // === H ===
    {880, 300},
    {880, 380},
    {880, 340},
    {840, 340},
    {840, 300},
    {840, 380},

    // === E ===
    {820, 380},
    {780, 380},
    {820, 380},
    {820, 300},
    {820, 340},
    {790, 340},
    {820, 300},
    {780, 300},

    // === L ===
    {760, 380},
    {760, 300},
    {760, 300},
    {720, 310},

    // === L ===
    {700, 380},
    {700, 300},
    {700, 300},
    {660, 310},

    // === O ===
    {640, 300},
    {630, 310},
    {620, 340},
    {630, 370},
    {640, 380},
    {640, 380},
    {660, 380},
    {680, 360},
    {680, 320},
    {660, 300},
    {640, 300},

    // --- space ---
    {620, 300},

    // === W ===
{590,380},{580,300},{570,340},{560,300},{550,380},
{550,380},{540,370},

// === O ===
{530,300},{520,310},{510,340},{520,370},{530,380},
{530,380},{550,380},{570,360},{570,320},{550,300},{530,300},

// === R ===
{470,300},{470,380},{510,380},{510,340},{470,340},
{470,340},{510,300}, // diagonal leg

// === L ===
{410,380},{410,300},{410,300},{370,310},

// === D (upright)
{350,300},{350,380},{350,300},{370,305},{390,320},{390,360},{370,375},{350,380}
  };
const int numPoints = sizeof(cursivePath) / sizeof(cursivePath[0]);

void drawBresenhamLine(Stepper &xAxis, Stepper &yAxis, long x0, long y0, long x1, long y1)
{
  long dx = abs(x1 - x0);
  long dy = abs(y1 - y0);
  int sx = (x0 < x1) ? 1 : -1;
  int sy = (y0 < y1) ? 1 : -1;
  long err = dx - dy;

  while (true)
  {
    xAxis.setDirection(sx > 0);
    yAxis.setDirection(sy > 0);

    if (x0 == x1 && y0 == y1)
      break;

    long e2 = 2 * err;
    if (e2 > -dy)
    {
      err -= dy;
      x0 += sx;
      xAxis.stepOnce();
    }
    if (e2 < dx)
    {
      err += dx;
      y0 += sy;
      yAxis.stepOnce();
    }

    delayMicroseconds(5000); // smooth step rate
  }
}

void drawCursiveHelloWorld()
{
  Point prev = cursivePath[0];
  for (int i = 1; i < numPoints; i++)
  {
    Point next = cursivePath[i];
    drawBresenhamLine(xAxis, yAxis, prev.x, prev.y, next.x, next.y);
    prev = next;
  }
}

void setup()
{
  xAxis.begin();
  yAxis.begin();
  xAxis.enable();
  yAxis.enable();

  xAxis.homeBlocking();
  yAxis.homeBlocking();

  delay(500);
  drawCursiveHelloWorld();
}

void loop() {}