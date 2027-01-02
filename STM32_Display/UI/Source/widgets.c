/*
 * widgets.c
 *
 *  Created on: 4 Oct 2026
 *      Author: Condurache Gabriel
 */

#include "UI/Header/widgets.h"
#include "UI/Header/layout.h"
#include "Gfx/Header/gfx.h"
#include "Utils/Header/lcd.h"

// Se centreaza textul pe orizontala in zona data, la inaltimea y
void Widget_Draw_Text_Centered(const Rect_t *area, uint16_t y, const char *text, uint16_t color, uint8_t scale)
{
	uint16_t textWidth = GFX_Text_Width(text, scale) - scale;
	uint16_t x = area->x;

	if (textWidth < area->width)
	{
		x += (area->width - textWidth) / 2;
	}
	GFX_Draw_Text_Overlay(x, y, text, color, scale);
}

bool Widget_Contains(const Rect_t *area, uint16_t x, uint16_t y)
{
	return (x >= area->x && x < area->x + area->width && y >= area->y && y < area->y + area->height);
}
