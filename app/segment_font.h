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

/**
 * Draw text on the bbox overlay using 14-segment-style characters.
 *
 * The bbox API has no text primitive, so characters are rendered as line
 * segments. Coordinates should be normalized to the video frame (0.0–1.0).
 */

#pragma once

#include <bbox.h>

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
                                         float y2);
