/*
 * layout.h
 *
 *  Created on: 4 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_LAYOUT_H_
#define HEADER_LAYOUT_H_

#include "Utils/Header/lcd.h"

// Poze card memorie
#define IMAGE_LOGO "LOGO.BMP"
#define IMAGE_PROJECT "PROJECT.BMP"
#define IMAGE_START "START.BMP"
#define IMAGE_RESULTS "RESULTS.BMP"
#define IMAGE_MENU "MENU.BMP"
#define IMAGE_MEASURE "MEASURE.BMP"

/*
 * Posibil temporar
 * 1 = se deseneaza peste poze zonele de touch
 * 0 = functionalitate oprita
 */
#define UI_DEBUG_ZONE 1

// Culori de layout
#define UI_COLOR_BACKGROUND CULOARE_NEGRU
#define UI_COLOR_TEXT CULOARE_ALB
#define UI_COLOR_VALUE CULOARE_VERDE
#define UI_COLOR_OVERLAY CULOARE_ALB
#define UI_COLOR_FIELD CULOARE_BLEU
#define UI_COLOR_BAR_EMPTY CULOARE_GRI
#define UI_COLOR_YELLOW CULOARE_GALBEN

// Zone de atingere {x, y, latime, inaltime}
#define LAYOUT_ZONE_START {44, 181, 232, 118}
#define LAYOUT_ZONE_BACK {35, 380, 250, 64}
#define LAYOUT_ZONE_RESTART {18, 190, 284, 80}
#define LAYOUT_ZONE_VIEW {18, 296, 284, 80}
#define LAYOUT_ZONE_STOP {32, 376, 256, 64}

// Zona de umplere a inimii
#define LAYOUT_PRESSURE_FIELD {130, 270, 105, 50} // valoarea ADC
// Animatia cu imaginea
#define LAYOUT_HEART_CENTER_X 160
#define LAYOUT_HEART_TOP_Y 68
#define LAYOUT_HEART_BOTTOM_Y 236
#define LAYOUT_HEART_HALF_W 106

// Poza cu rezultate
#define LAYOUT_RESULT_SYS_X 214
#define LAYOUT_RESULT_SYS_X100 202
#define LAYOUT_RESULT_SYS_Y 104
#define LAYOUT_RESULT_DIA_X 214
#define LAYOUT_RESULT_DIA_X100 202
#define LAYOUT_RESULT_DIA_Y 197
#define LAYOUT_RESULT_BPM_X 214
#define LAYOUT_RESULT_BPM_X100 202
#define LAYOUT_RESULT_BPM_Y 291
#define LAYOUT_RESULT_SCALE 4

#endif /* HEADER_LAYOUT_H_ */
