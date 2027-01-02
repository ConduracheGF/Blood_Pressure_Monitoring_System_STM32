/*
 * widgets.h
 *
 *  Created on: 4 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_WIDGETS_H_
#define HEADER_WIDGETS_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint16_t x;
	uint16_t y;
	uint16_t width;
	uint16_t height;
} Rect_t;

void Widget_Draw_Text_Centered(const Rect_t *area, uint16_t y, const char *text, uint16_t color, uint8_t scale);
bool Widget_Contains(const Rect_t *area, uint16_t x, uint16_t y);

#endif /* HEADER_WIDGETS_H_ */
