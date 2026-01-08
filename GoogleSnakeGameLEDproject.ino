#include <FastLED.h>
#include <avr/pgmspace.h>

#define NUM_LEDS 256
#define DATA_PIN 12

CRGB leds[NUM_LEDS];

// ------------------------
// ARRAYS STORED IN PROGMEM
// ------------------------

const uint16_t Border[] PROGMEM = {
  240,241,242,244,243,245,246,247,248,249,250,251,252,253,254,255,
  254,239,208,207,176,175,144,143,112,111,80,79,48,47,16,15,
  14,13,12,11,10,9,8,7,6,5,4,3,2,1,0,31,32,63,
  64,95,96,127,128,159,160,191,192,223,224
};

const uint16_t LightSquare[] PROGMEM = {
  238,235,234,231,230,227,226,210,211,214,215,218,219,222,
  205,204,201,200,197,196,193,177,180,181,184,185,188,189,
  174,171,170,167,166,163,162,146,147,149,150,151,154,155,
  158,141,140,137,136,133,132,129,113,116,117,120,121,124,
  125,110,107,106,103,102,99,98,82,83,86,87,90,91,94,
  77,76,73,72,69,68,65,49,52,53,56,57,60,61,
  46,43,42,39,38,35,34,18,19,22,23,26,27,30
};

const uint16_t DarkSquare[] PROGMEM = {
  237,236,233,232,229,228,225,209,212,213,216,217,220,221,
  206,203,202,199,198,195,194,178,179,182,183,186,187,190,
  173,172,169,168,165,164,161,145,148,149,152,153,156,157,
  142,139,138,135,134,131,130,114,115,118,119,122,123,126,
  109,108,105,104,101,100,97,81,84,85,88,89,92,93,
  78,75,74,71,70,67,66,50,51,54,55,58,59,
  62,45,44,41,40,37,36,33,17,20,21,24,25,28,29
};

// -------- Symbols --------
const uint16_t PlayButton[] PROGMEM = {
  136,135,119,120,150,151,152,153,
  137,118,105,104,103,102,
  134,121,154,133,149,138,87,88
};

const uint16_t ExclamationMark[] PROGMEM = {
  140,115,139,116,138,117,137,118,
  136,119,135,120,134,121,132,123,131,124
};

const uint16_t SkullFace[] PROGMEM = {
  170, 169, 149, 159, 138, 137, 106, 105, 85, 86,
  182, 183, 136, 135, 119, 120, 134, 121, 73, 72,
  184, 185, 71, 70, 165, 164, 133, 132, 122, 123, 
  90, 91, 166, 153, 102, 89
};

const uint16_t AppleFruit1[] PROGMEM = {86, 87, 73, 72};
const uint16_t AppleFruit2[] PROGMEM = {186, 187, 165, 164};
const uint16_t AppleFruit3[] PROGMEM = {82, 83, 77, 76};
const uint16_t AppleFruit4[] PROGMEM = {54, 55, 41, 40};

const uint16_t AppleLeaf1[] PROGMEM = {74, 54};
const uint16_t AppleLeaf2[] PROGMEM = {185, 197};
const uint16_t AppleLeaf3[] PROGMEM = {78, 50};
const uint16_t AppleLeaf4[] PROGMEM = {42, 22};

const uint16_t Snake1[]  PROGMEM = {214,201,215,200,182,183,169,168};
const uint16_t Snake2[]  PROGMEM = {182,183,169,168,150,151,137,136};
const uint16_t Snake3[]  PROGMEM = {150,151,137,136,118,119,104,105,86,87,73,72};
const uint16_t Snake4[]  PROGMEM = {150,151,137,136,118,119,105,104,86,87,73,72};
const uint16_t Snake5[]  PROGMEM = {118,119,105,104,86,87,73,72,88,89,70,71};
const uint16_t Snake6[]  PROGMEM = {86,87,73,72,88,89,70,71,120,121,103,102};
const uint16_t Snake7[]  PROGMEM = {88,89,70,71,120,121,103,102,122,123,101,100};
const uint16_t Snake8[]  PROGMEM = {120,121,103,102,122,123,101,100,154,155,133,132};
const uint16_t Snake9[]  PROGMEM = {120,121,103,102,122,123,101,100,154,155,133,132,186,187,165,164};
const uint16_t Snake10[] PROGMEM = {120,121,103,102,122,123,101,100,154,155,133,132,186,187,165,164};
const uint16_t Snake11[] PROGMEM = {122,123,101,100,154,155,133,132,186,187,165,164,184,185,167,166};
const uint16_t Snake12[] PROGMEM = {154,155,133,132,186,187,165,164,184,185,167,166,182,183,169,168};
const uint16_t Snake13[] PROGMEM = {186,187,165,164,184,185,167,166,182,183,169,168,150,151,137,136};
const uint16_t Snake14[] PROGMEM = {184,185,167,166,182,183,169,168,150,151,137,136,118,119,105,104};
const uint16_t Snake15[] PROGMEM = {182,183,169,168,150,151,137,136,118,119,105,104,116,117,107,106};
const uint16_t Snake16[] PROGMEM = {150,151,137,136,118,119,105,104,116,117,107,106,84,85,74,75};
const uint16_t Snake17[] PROGMEM = {150,151,137,136,118,119,105,104,116,117,107,106,84,85,74,75,82,83,77,76};
const uint16_t Snake18[] PROGMEM = {118,119,105,104,116,117,107,106,84,85,74,75,82,83,77,76,81,78};

// ------------------------
// PROGMEM reader function
// ------------------------
void setLEDColors_P(const uint16_t* arr, uint16_t len, const CRGB& color) {
  for (uint16_t i = 0; i < len; i++) {
    uint16_t idx = pgm_read_word(&arr[i]);
    if (idx < NUM_LEDS) leds[idx] = color;
  }
}

void setup() {
  delay(1000);
  FastLED.addLeds<WS2811, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.setBrightness(5);
  delay(500);
}

void loop() {
  const CRGB BORDER_GREEN = CRGB(0,255,0);
  const CRGB BOARD_GREEN  = CRGB(89,113,6);
  const CRGB SNAKE_BLUE   = CRGB(0,0,255);
  const CRGB APPLE_RED    = CRGB(255,0,0);
  const CRGB LEAF_GREEN   = CRGB(0,255,0);

  // --- blink play button 3 times ---
  for (uint8_t i = 0; i < 3; i++) {
    FastLED.clear();
    setLEDColors_P(Border,      sizeof(Border)/2,      BORDER_GREEN);
    setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
    setLEDColors_P(DarkSquare,  sizeof(DarkSquare)/2,  BOARD_GREEN);
    setLEDColors_P(PlayButton,  sizeof(PlayButton)/2,  CRGB::White);
    FastLED.show(); delay(400);

    FastLED.clear();
    setLEDColors_P(Border,      sizeof(Border)/2,      BORDER_GREEN);
    setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
    setLEDColors_P(DarkSquare,  sizeof(DarkSquare)/2,  BOARD_GREEN);
    FastLED.show(); delay(400);
  }

  // --- snake frames ---
  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake1, sizeof(Snake1)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit1, sizeof(AppleFruit1)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf1, sizeof(AppleLeaf1)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake2, sizeof(Snake2)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit1, sizeof(AppleFruit1)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf1, sizeof(AppleLeaf1)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake3, sizeof(Snake3)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit1, sizeof(AppleFruit1)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf1, sizeof(AppleLeaf1)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake4, sizeof(Snake4)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake5, sizeof(Snake5)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake6, sizeof(Snake6)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake7, sizeof(Snake7)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake8, sizeof(Snake8)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake9, sizeof(Snake9)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit2, sizeof(AppleFruit2)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf2, sizeof(AppleLeaf2)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake10, sizeof(Snake10)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake11, sizeof(Snake11)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake12, sizeof(Snake12)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake13, sizeof(Snake13)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake14, sizeof(Snake14)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake15, sizeof(Snake15)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake16, sizeof(Snake16)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit3, sizeof(AppleFruit3)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf3, sizeof(AppleLeaf3)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake17, sizeof(Snake17)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  // Snake18 frame
  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  // Snake18 + Exclamation (blink on/off)
  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  setLEDColors_P(ExclamationMark, sizeof(ExclamationMark)/2, CRGB(255,0,0));
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  setLEDColors_P(ExclamationMark, sizeof(ExclamationMark)/2, CRGB(255,0,0));
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  // Snake18 + Skull (blink on/off)
  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  setLEDColors_P(SkullFace, sizeof(SkullFace)/2, CRGB::White);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  setLEDColors_P(SkullFace, sizeof(SkullFace)/2, CRGB::White);
  FastLED.show(); delay(400);

  FastLED.clear();
  setLEDColors_P(Border, sizeof(Border)/2, BORDER_GREEN);
  setLEDColors_P(LightSquare, sizeof(LightSquare)/2, BOARD_GREEN);
  setLEDColors_P(DarkSquare, sizeof(DarkSquare)/2, BOARD_GREEN);
  setLEDColors_P(Snake18, sizeof(Snake18)/2, SNAKE_BLUE);
  setLEDColors_P(AppleFruit4, sizeof(AppleFruit4)/2, APPLE_RED);
  setLEDColors_P(AppleLeaf4, sizeof(AppleLeaf4)/2, LEAF_GREEN);
  FastLED.show(); delay(400);
}

