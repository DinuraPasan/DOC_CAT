// ============================================================================
// EEPROM Font & Character Table Writer Sketch
// Purpose: Writes an ASCII character lookup table and 8x8 bitmap font glyphs
//          into non-volatile EEPROM for use by a companion display library.
// Warning: Run once to provision EEPROM. Avoid re-running unnecessarily to
//          preserve EEPROM write endurance.
// ============================================================================

#include <EEPROM.h>

// 8x8 bitmap font table stored as 64-bit unsigned integers (8 bytes per glyph).
// Each uint64_t encodes 8 rows (least-significant byte to most-significant byte),
// where each set bit (1) represents an active pixel in that row.
// Must stay aligned 1-to-1 with the `Key[]` array below (95 characters total).
const uint64_t KEY_FONT[] = {
  0x6666667e66663c00,  // Index 0  -> 'A'
  0x3e66663e66663e00,  // Index 1  -> 'B'
  0x3c66060606663c00,  // Index 2  -> 'C'
  0x3e66666666663e00,  // Index 3  -> 'D'
  0x7e06063e06067e00,  // Index 4  -> 'E'
  0x0606063e06067e00,  // Index 5  -> 'F'
  0x3c66760606663c00,  // Index 6  -> 'G'
  0x6666667e66666600,  // Index 7  -> 'H'
  0x3c18181818183c00,  // Index 8  -> 'I'
  0x1c36363030307800,  // Index 9  -> 'J'
  0x66361e0e1e366600,  // Index 10 -> 'K'
  0x7e06060606060600,  // Index 11 -> 'L'
  0xc6c6c6d6feeec600,  // Index 12 -> 'M'
  0xc6c6e6f6decec600,  // Index 13 -> 'N'
  0x3c66666666663c00,  // Index 14 -> 'O'
  0x06063e6666663e00,  // Index 15 -> 'P'
  0x603c766666663c00,  // Index 16 -> 'Q'
  0x66361e3e66663e00,  // Index 17 -> 'R'
  0x3c66603c06663c00,  // Index 18 -> 'S'
  0x18181818185a7e00,  // Index 19 -> 'T'
  0x7c66666666666600,  // Index 20 -> 'U'
  0x183c666666666600,  // Index 21 -> 'V'
  0xc6eefed6c6c6c600,  // Index 22 -> 'W'
  0xc6c66c386cc6c600,  // Index 23 -> 'X'
  0x1818183c66666600,  // Index 24 -> 'Y'
  0x7e060c1830607e00,  // Index 25 -> 'Z'
  0x7c667c603c000000,  // Index 26 -> 'a'
  0x3e66663e06060600,  // Index 27 -> 'b'
  0x3c6606663c000000,  // Index 28 -> 'c'
  0x7c66667c60606000,  // Index 29 -> 'd'
  0x3c067e663c000000,  // Index 30 -> 'e'
  0x0c0c0c3e0c6c3800,  // Index 31 -> 'f'
  0x3c607c66667c6000,  // Index 32 -> 'g'
  0x6666663e06060600,  // Index 33 -> 'h'
  0x3c18181800180000,  // Index 34 -> 'i'
  0x1c36363030003000,  // Index 35 -> 'j'
  0x66361e3666060600,  // Index 36 -> 'k'
  0x1818181818181800,  // Index 37 -> 'l'
  0xd6d6feeec6000000,  // Index 38 -> 'm'
  0x6666667e3e000000,  // Index 39 -> 'n'
  0x3c6666663c000000,  // Index 40 -> 'o'
  0x06063e66663e0000,  // Index 41 -> 'p'
  0xf0b03c36363c0000,  // Index 42 -> 'q'
  0x060666663e060000,  // Index 43 -> 'r'
  0x3e403c027c000000,  // Index 44 -> 's'
  0x181818187e181800,  // Index 45 -> 't'
  0x7c66666666000000,  // Index 46 -> 'u'
  0x183c666666000000,  // Index 47 -> 'v'
  0x7cd6d6d6c6000000,  // Index 48 -> 'w'
  0x663c183c66000000,  // Index 49 -> 'x'
  0x3c607c6666000000,  // Index 50 -> 'y'
  0x7e0c18307e000000,  // Index 51 -> 'z'
  0x7ccedef6e6c67c00,  // Index 52 -> '0'
  0x7e1818181a1c1800,  // Index 53 -> '1'
  0x7e660c3860663c00,  // Index 54 -> '2'
  0x3c66603860663c00,  // Index 55 -> '3'
  0xf060fe666c787000,  // Index 56 -> '4'
  0x3c6660603e067e00,  // Index 57 -> '5'
  0x3c66663e060c3800,  // Index 58 -> '6'
  0x1818183060667e00,  // Index 59 -> '7'
  0x3c66663c66663c00,  // Index 60 -> '8'
  0x1c30607c66663c00,  // Index 61 -> '9'
  0x6030180c18306000,  // Index 62 -> '<'
  0x060c1830180c0600,  // Index 63 -> '>'
  0x6030181818306000,  // Index 64 -> '('
  0x060c1818180c0600,  // Index 65 -> ')'
  0x7018180c18187000,  // Index 66 -> '{'
  0x0e18183018180e00,  // Index 67 -> '}'
  0x7818181818187800,  // Index 68 -> '['
  0x1e18181818181e00,  // Index 69 -> ']'
  0x0010107c10100000,  // Index 70 -> '+'
  0x0000003c00000000,  // Index 71 -> '-'
  0x006c38fe386c0000,  // Index 72 -> '*'
  0x00060c1830600000,  // Index 73 -> '/'
  0x7e00000000000000,  // Index 74 -> '_'
  0x00007e007e000000,  // Index 75 -> '='
  0x1800181818181800,  // Index 76 -> '!'
  0x3c421a3a221c0000,  // Index 77 -> '@'
  0x6c6cfe6cfe6c6c00,  // Index 78 -> '#'
  0x103c503814781000,  // Index 79 -> '$'
  0x60660c1830660600,  // Index 80 -> '%'
  0x000000c66c381000,  // Index 81 -> '^'
  0xbc66a61c3c663c00,  // Index 82 -> '&'
  0x0018180000181800,  // Index 83 -> ':'
  0x0c18180000181800,  // Index 84 -> ';'
  0x0018181818181800,  // Index 85 -> '|'
  0x0c18180000000000,  // Index 86 -> ','
  0x1818000000000000,  // Index 87 -> '.'
  0x1800183866663c00,  // Index 88 -> '?'
  0x006030180c060200,  // Index 89 -> '\\'
  0x00000000180c0600,  // Index 90 -> '`'
  0x000000003b6e0000,  // Index 91 -> '~'
  0x0000006666666600,  // Index 92 -> '"'
  0x0000000606060600,  // Index 93 -> '\''
  0x0000000000000000   // Index 94 -> ' ' (space)
};

// Ordered list of supported ASCII characters (95 entries: indices 0..94).
// Stored at EEPROM addresses [0..94] so the library can find a character's
// index and calculate its glyph offset in the font block.
const char Key[] = {
  'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
  'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
  '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '<', '>', '(', ')', '{', '}', '[', ']', '+', '-', '*', '/', '_', '=', '!', '@',
  '#', '$', '%', '^', '&', ':', ';', '|', ',', '.', '?', '\\', '`', '~', '"', '\'', ' '
};

void setup() {
  Serial.begin(9600);

  // Print total available EEPROM size for the target ATmega microcontroller.
  Serial.println(String(EEPROM.length()) + " byts from this ATMega Chip EEPROM Length");

  // Populate EEPROM in sequence:
  // 1. Zero out all bytes to ensure a clean state
  // 2. Write character lookup table at addresses 0..94
  // 3. Write 8-byte glyph bitmaps starting at address 95
  Clear();
  Key_Write();
  KEY_FONT_Write();

  Serial.println("EEPROM Write Finish");
}

// Nothing runs continuously; provisioning happens once during setup().
void loop() {}

// Overwrites every EEPROM address with 0x00.
void Clear() {
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);
  }
  Serial.println("EEPROM All Index Clear");
}

// Writes the 95-character lookup table into EEPROM addresses 0 through 94.
void Key_Write() {
  for (int i = 0; i <= 94; i++) {
    EEPROM.write(i, Key[i]);
  }
  Serial.println("EEPROM Write Key_Array Finish");
}

// Serializes each 64-bit glyph into 8 individual bytes (row by row).
// and writes them sequentially to EEPROM starting at index 95.
// Total font bytes written = 95 glyphs * 8 bytes = 760 bytes (addresses 95..854).
void KEY_FONT_Write() {
  int index = 95;  // Start immediately after the 95-byte Key[] table (0..94).

  for (int k = 0; k < 95; k++) {   // Loop through all 95 characters.
    for (int i = 0; i < 8; i++) {  // Extract each of the 8 bytes from the uint64_t glyph.
      // Shift right by (i * 8) bits and mask the lowest 8 bits to get one byte.
      byte row = (KEY_FONT[k] >> i * 8) & 0xFF;
      EEPROM.write(index, row);
      index++;
    }
  }

  Serial.println("EEPROM Write Key_Font Array Finish");
  Serial.println();

  // Note: `index` ends at 855 (the next free address), so `index - 1` is the
  // highest address written (854), which equals total bytes used when starting at 0.
  Serial.println("Uses " + String(index - 1) + " byte for EEPROM Spase");
  Serial.println("Available " + String(EEPROM.length() - (index - 1)) + "byte EEPROM Spase");
}