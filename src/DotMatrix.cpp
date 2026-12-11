// DOC_CAT DotMatrix library developed by Dinura Pasan in November 2023.
// Provides Arduino support for controlling LED dot matrix display.

// Source code: https://github.com/DinuraPasan/DOC_CAT/

#include <Arduino.h>
#include <EEPROM.h>
#include <DOC_CAT.h>

/// Initializes the DotMatrix object with its dimensions and data buffer.
/// @param width Dot matrix width in pixels.
/// @param height Dot matrix height in pixels.
/// @param buffer Pointer to the pixel data buffer.
DotMatrix::DotMatrix(int width, int height, uint8_t *buffer) {
  _X = width;
  _Y = height;
  _A = buffer;
}

/// Sets the state of a specific pixel in the dot matrix.
/// @param x Horizontal pixel coordinate.
/// @param y Vertical pixel coordinate.
/// @param state Pixel state (true = ON, false = OFF).
void DotMatrix::Set(int x, int y, bool state) {
  if (_X > x && 0 <= x && _Y > y && 0 <= y && _X > 0 && _Y > 0)   bitWrite(_A[((y * _Y) + x) / 8], ((y * _Y) + x) % 8, state);
}

/// Sets all pixels in the dot matrix to the specified state.
/// @param state Pixel state (true = ON, false = OFF).
void DotMatrix::SetAll(bool state) {
  for (int y = 0; y < _Y; y++) {
    for (int x = 0; x < _X; x++) {
      Set(x, y, state);
    }
  }
}

/// Draws a bitmap pattern onto the dot matrix with optional pixel inversion and boundary handling.
/// @param invert Drawing mode (true = normal, false = inverted).
/// @param bitmap Array containing bitmap dimensions, boundaries, and destination coordinates.
///                 [0] Display_Width           : width of region to draw
///                 [1] Display_Height          : height of region to draw
///                 [2] Array_Width_for_bytes   : source bitmap width in bytes (1 byte = 8 pixels)
///                 [3] Array_Height            : source bitmap height in rows
///                 [4] Start_X                 : destination X offset on the matrix
///                 [5] Start_Y                 : destination Y offset on the matrix
///                 [6] Move_X                  : horizontal source crop or pan offset
///                 [7] Move_Y                  : vertical source crop or pan offset
/// @param data Pointer to the bitmap pixel data.
void DotMatrix::DrawBitmap(bool invert, int bitmap[8], byte data[]) {
  if (bitmap[0] > 0 && bitmap[1] > 0 && bitmap[2] > 0 && bitmap[3] > 0) {
    for (int DH = 0; DH < bitmap[1]; DH++) {
      for (int DW = 0; DW < bitmap[0]; DW++) {
        int index = (((bitmap[7] + DH) * (bitmap[2] * 8)) + DW + bitmap[6]);
        if ((DH + bitmap[7] >= bitmap[3]) || (DH + bitmap[7] < 0) || (DW + bitmap[6] >= (bitmap[2] * 8)) || (DW + bitmap[6] < 0)) {
          Set(DW + bitmap[4], DH + bitmap[5], !invert);
        } else {
          if (invert == true) Set(DW + bitmap[4], DH + bitmap[5], bitRead(data[index / 8], (index % 8)));
          else                Set(DW + bitmap[4], DH + bitmap[5], !bitRead(data[index / 8], (index % 8)));
        }
      }
    }
  }
}

/// Displays a text string on the dot matrix using character patterns stored in EEPROM.
/// @param text Null-terminated text string to display.
/// @param pixelState Pixel state (true = ON, false = OFF).
/// @param drawParams Array containing display position, dimensions, and drawing parameters.
///                     [0] Display_Width  : visible width on the matrix (e.g., 8)
///                     [1] Display_Height : visible height on the matrix (e.g., 8)
///                     [2] Start_X        : destination X offset on the matrix (e.g., 0)
///                     [3] Start_Y        : destination Y offset on the matrix (e.g., 0)
///                     [4] Move_X         : horizontal scroll offset, updated in loop() (e.g., 0)
///                     [5] Move_Y         : vertical scroll offset (e.g., 0)
void DotMatrix::Text(char text[], bool pixelState, int drawParams[6]) {
  byte V[strlen(text) * 8];
  int DD[8] = {drawParams[0], drawParams[1], strlen(text), 8, drawParams[2], drawParams[3], drawParams[4], drawParams[5]};
  int index = 0;
  for (int t = 0; t < strlen(text); t++) {
    for (int k = 0; k <= 94; k++) {
      if (text[t] == char(EEPROM.read(k))) {
        index = t;
        for (int e = 95 + (k * 8); e < 95 + (( k + 1) * 8); e++) {
          V[index] = EEPROM.read(e);
          index = index + strlen(text);
        }
      }
    }
  }
  DrawBitmap(pixelState, DD, V);
}

/// Draws a straight line between two specified coordinates on the dot matrix.
/// @param x Starting horizontal coordinate.
/// @param y Starting vertical coordinate.
/// @param xx Ending horizontal coordinate.
/// @param yy Ending vertical coordinate.
/// @param pixelState Pixel state (true = ON, false = OFF).
void DotMatrix::Line(int x, int y, int xx, int yy, bool pixelState) {
  if (x == xx) {
    for (int i = (min(y, yy)); i <= max(y, yy); i++) {
      Set(x, i, pixelState);
    }
  } else {
    float xy = xx;
    float m = (((y) - (yy)) / ((x) - (xy)));
    float c = y - (m * x);
    for (int i = (min(x, xx)); i <= max(x, xx); i++) {
      int b = round((m * i) + c);
      Set(i, b, pixelState);
    }
  }
}

/// Draws a filled rectangle with a configurable outline on the dot matrix.
/// @param x Top-left horizontal coordinate.
/// @param y Top-left vertical coordinate.
/// @param width Rectangle width in pixels.
/// @param height Rectangle height in pixels.
/// @param fill Pixel state for the rectangle fill (true = ON, false = OFF).
/// @param outline Pixel state for the rectangle outline (true = ON, false = OFF).
void DotMatrix::Rectangle(int x, int y, int width, int height, bool fill, bool outline) {
  for (int i = y; i <= y + height; i++) {
    Line(x, i, x + width, i, fill);
  }
  Line(x, y, x + width, y, outline);
  Line(x + width, y, x + width, y + height, outline);
  Line(x + width, y + height, x, y + height, outline);
  Line(x, y + height, x, y, outline);
}

/// Draws a filled circle with a configurable outline on the dot matrix.
/// @param x Circle center horizontal coordinate.
/// @param y Circle center vertical coordinate.
/// @param radius Circle radius in pixels.
/// @param outline Pixel state for the circle outline (true = ON, false = OFF).
/// @param fill Pixel state for the circle fill (true = ON, false = OFF).
void DotMatrix::Circle(int x, int y, int radius, bool outline, bool fill) {
  for (int i = 0; i <= radius; i++) {
    float a = sqrt(sq(radius) - sq(i));
    int yy = round(a);
    Line(x - i, y - yy, x - i, y + yy, fill);
    Line(x + i, y - yy, x + i, y + yy, fill);
    Set(x - i, y - yy, outline);
    Set(x + i, y - yy, outline);
    Set(x - i, y + yy, outline);
    Set(x + i, y + yy, outline);
  }
}

/// Draws a triangle outline on the dot matrix using three connected lines.
/// @param x1 First vertex horizontal coordinate.
/// @param y1 First vertex vertical coordinate.
/// @param x2 Second vertex horizontal coordinate.
/// @param y2 Second vertex vertical coordinate.
/// @param x3 Third vertex horizontal coordinate.
/// @param y3 Third vertex vertical coordinate.
/// @param outline Pixel state for the triangle outline (true = ON, false = OFF).
void DotMatrix::Trangale(int x1, int y1, int x2, int y2, int x3, int y3, bool outline) {
  Line(x1, y1, x2, y2, outline);
  Line(x1, y1, x3, y3, outline);
  Line(x2, y2, x3, y3, outline);
}