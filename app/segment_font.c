/**
 * Copyright (C) 2026, FixedIT Consulting AB, Lund, Sweden
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "segment_font.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/*
We use the following layout for the 14-segment characters:
              a
  ┌───────────┬───────────┐
  │\          │          /│
  │ \         │         / │
  │  \        │        /  │
  │   \       │       /   │
  │    \      │      /    │
 f│     h     j     k     │b
  │      \    │    /      │
  │       \   │   /       │
  │        \  │  /        │
  │         \ │ /         │
  │          \│/          │
  ├────g1─────┼─────g2────┤
  │          /│\          │
  │         / │ \         │
  │        /  │  \        │
  │       /   │   \       │
 e│      l    m    n      │c
  │     /     │     \     │
  │    /      │      \    │
  │   /       │       \   │
  │  /        │        \  │
  │ /         │         \ │
  │/          │          \│
  └───────────┴───────────┘
              d

If we create a bitmask for each segment, then we can combine those to build
character masks. This makes drawing characters a bit easier.
*/

#define SEG_A  (1u << 0)
#define SEG_B  (1u << 1)
#define SEG_C  (1u << 2)
#define SEG_D  (1u << 3)
#define SEG_E  (1u << 4)
#define SEG_F  (1u << 5)
#define SEG_G1 (1u << 6)
#define SEG_G2 (1u << 7)
#define SEG_H  (1u << 8)
#define SEG_J  (1u << 9)
#define SEG_K  (1u << 10)
#define SEG_L  (1u << 11)
#define SEG_M  (1u << 12)
#define SEG_N  (1u << 13)

// Layout and spacing.
#define CHAR_WIDTH_RATIO      0.58f  // cell width / character height
#define CHAR_GAP_RATIO        0.10f  // gap between cells / character height
#define CHAR_CENTER_RATIO     0.5f   // center offset within a cell (unitless)
#define BOX_CHAR_HEIGHT_RATIO 0.5f   // character height / shorter rectangle side
#define MAX_FRAME_CHAR_HEIGHT 0.1f   // character height cap (normalized frame coords)

static const uint16_t DIGIT_MASKS[10] = {
    // 0
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_K | SEG_L,
    // 1
    SEG_B | SEG_C | SEG_K,
    // 2
    SEG_A | SEG_B | SEG_D | SEG_E | SEG_G1 | SEG_G2,
    // 3
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_G2,
    // 4
    SEG_B | SEG_C | SEG_F | SEG_G1 | SEG_G2,
    // 5
    SEG_A | SEG_D | SEG_F | SEG_G1 | SEG_N,
    // 6
    SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G1 | SEG_G2,
    // 7
    SEG_A | SEG_B | SEG_C,
    // 8
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G1 | SEG_G2,
    // 9
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G1 | SEG_G2,
};

static const uint16_t LETTER_MASKS[26] = {
    // A
    SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G1 | SEG_G2,
    // B
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_G2 | SEG_J | SEG_M,
    // C
    SEG_A | SEG_D | SEG_E | SEG_F,
    // D
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_J | SEG_M,
    // E
    SEG_A | SEG_D | SEG_E | SEG_F | SEG_G1,
    // F
    SEG_A | SEG_E | SEG_F | SEG_G1,
    // G
    SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G2,
    // H
    SEG_B | SEG_C | SEG_E | SEG_F | SEG_G1 | SEG_G2,
    // I
    SEG_A | SEG_D | SEG_J | SEG_M,
    // J
    SEG_B | SEG_C | SEG_D | SEG_E,
    // K
    SEG_E | SEG_F | SEG_G1 | SEG_K | SEG_N,
    // L
    SEG_D | SEG_E | SEG_F,
    // M
    SEG_B | SEG_C | SEG_E | SEG_F | SEG_H | SEG_K,
    // N
    SEG_B | SEG_C | SEG_E | SEG_F | SEG_H | SEG_N,
    // O
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,
    // P
    SEG_A | SEG_B | SEG_E | SEG_F | SEG_G1 | SEG_G2,
    // Q
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_N,
    // R
    SEG_A | SEG_B | SEG_E | SEG_F | SEG_G1 | SEG_G2 | SEG_N,
    // S
    SEG_A | SEG_C | SEG_D | SEG_F | SEG_G1 | SEG_G2,
    // T
    SEG_A | SEG_J | SEG_M,
    // U
    SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,
    // V
    SEG_E | SEG_F | SEG_K | SEG_L,
    // W
    SEG_B | SEG_C | SEG_E | SEG_F | SEG_L | SEG_N,
    // X
    SEG_H | SEG_K | SEG_L | SEG_N,
    // Y
    SEG_B | SEG_C | SEG_D | SEG_F | SEG_G1 | SEG_G2,
    // Z
    SEG_A | SEG_D | SEG_K | SEG_L,
};

/**
 * Look up the 14-segment bitmask for a single character.
 *
 * Supports digits, A–Z (a–z are treated as uppercase), space, '-' and '_'.
 * Unsupported characters are drawn as '-'.
 */
static uint16_t segment_mask_for_char(char c) {
    if (c >= 'a' && c <= 'z') {
        c = (char)(c - 'a' + 'A');
    }
    if (c >= '0' && c <= '9') {
        return DIGIT_MASKS[c - '0'];
    }
    if (c >= 'A' && c <= 'Z') {
        return LETTER_MASKS[c - 'A'];
    }
    if (c == ' ') {
        return 0;
    }
    if (c == '-') {
        return SEG_G1 | SEG_G2;
    }
    if (c == '_') {
        return SEG_D;
    }
    return SEG_G1 | SEG_G2;
}

/**
 * Draw one character inside a single cell.
 *
 * The top-left corner of the cell is (x, y) and the cell height is height.
 * Only the segments set in the character mask are drawn as bbox lines.
 */
static void draw_character(bbox_t* bbox, char c, float x, float y, float height) {
    const uint16_t mask = segment_mask_for_char(c);

    const float width  = height * CHAR_WIDTH_RATIO;
    const float right  = x + width;
    const float bottom = y + height;
    const float mid_y  = y + height * CHAR_CENTER_RATIO;
    const float mid_x  = x + width * CHAR_CENTER_RATIO;

    if (mask & SEG_A) {
        bbox_line(bbox, x, y, right, y);
    }
    if (mask & SEG_B) {
        bbox_line(bbox, right, y, right, mid_y);
    }
    if (mask & SEG_C) {
        bbox_line(bbox, right, mid_y, right, bottom);
    }
    if (mask & SEG_D) {
        bbox_line(bbox, x, bottom, right, bottom);
    }
    if (mask & SEG_E) {
        bbox_line(bbox, x, mid_y, x, bottom);
    }
    if (mask & SEG_F) {
        bbox_line(bbox, x, y, x, mid_y);
    }
    if (mask & SEG_G1) {
        bbox_line(bbox, x, mid_y, mid_x, mid_y);
    }
    if (mask & SEG_G2) {
        bbox_line(bbox, mid_x, mid_y, right, mid_y);
    }
    if (mask & SEG_H) {
        bbox_line(bbox, x, y, mid_x, mid_y);
    }
    if (mask & SEG_K) {
        bbox_line(bbox, right, y, mid_x, mid_y);
    }
    if (mask & SEG_L) {
        bbox_line(bbox, x, bottom, mid_x, mid_y);
    }
    if (mask & SEG_N) {
        bbox_line(bbox, right, bottom, mid_x, mid_y);
    }
    if (mask & SEG_J) {
        bbox_line(bbox, mid_x, y, mid_x, mid_y);
    }
    if (mask & SEG_M) {
        bbox_line(bbox, mid_x, mid_y, mid_x, bottom);
    }
}

/**
 * Calculate the height of the characters based on the rectangle size.
 *
 * The size is set so that the height of the characters is at most half the
 * shorter side of the rectangle, and at most 10% of the frame height.
 */
static float character_height_for_rectangle(float x1, float y1, float x2, float y2) {
    const float box_w = x2 - x1;
    const float box_h = y2 - y1;
    return fminf(fminf(box_w, box_h) * BOX_CHAR_HEIGHT_RATIO, MAX_FRAME_CHAR_HEIGHT);
}

/**
 * Draw a null-terminated string centered at (cx, cy).
 *
 * Places character cells side by side and advances by cell width plus gap.
 * draw_character renders the segments inside each cell. Line thickness is
 * temporarily increased for readability.
 */
static void draw_text(bbox_t* bbox, const char* text, float cx, float cy, float height) {
    if (text == NULL || text[0] == '\0') {
        return;
    }

    bbox_thickness_medium(bbox);

    const size_t count      = strlen(text);
    const float char_width  = height * CHAR_WIDTH_RATIO;
    const float gap         = height * CHAR_GAP_RATIO;
    const float total_width = (float)count * char_width + (float)(count - 1) * gap;
    float x                 = cx - total_width * CHAR_CENTER_RATIO;
    const float y           = cy - height * CHAR_CENTER_RATIO;

    for (size_t i = 0; i < count; i++) {
        draw_character(bbox, text[i], x, y, height);
        x += char_width + gap;
    }

    bbox_thickness_thin(bbox);
}

/**
 * Draw a null-terminated string centered inside a normalized rectangle.
 *
 * Uses a 14-segment (starburst) font for readable alphanumeric text.
 * Supports digits, A–Z (a–z rendered as uppercase), space, '-' and '_'.
 * Unsupported characters are drawn as '-'.
 * Character height is at most half the shorter rectangle side, capped at 10%
 * of the frame height.
 */
void segment_font_draw_text_in_rectangle(bbox_t* bbox,
                                         const char* text,
                                         float x1,
                                         float y1,
                                         float x2,
                                         float y2) {
    const float cx          = (x1 + x2) * 0.5f;
    const float cy          = (y1 + y2) * 0.5f;
    const float char_height = character_height_for_rectangle(x1, y1, x2, y2);

    draw_text(bbox, text, cx, cy, char_height);
}
