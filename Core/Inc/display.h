#ifndef DISPLAY_H
#define DISPLAY_H
#include<stdint.h>
typedef struct {
    int16_t x;
    int16_t y;
} Point_t;
void display_init(void);
void display_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void draw_digit(int16_t x, int16_t y, uint8_t scale, uint16_t color, uint8_t num);
void display_control(uint16_t x1, uint16_t y1, uint16_t color, uint16_t w);
void display_speed_drawing(int current_speed);
void display_gear_drawing(int current_gear);
void display_rpm_drawing(int current_rpm, int max_rpm, int red_zone_rpm);
#endif
