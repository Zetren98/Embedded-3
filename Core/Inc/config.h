#ifndef CONFIG_H
#define CONFIG_H
#include <stdint.h>
#include <stdlib.h>
/*RGB - red, green, blue, used for convert 16bit color to RGB format*/
#define RGB(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3))
#define SIZE_DISPLAY DISPLAY_WIDTH*DISPLAY_HEIGHT
#define DISPLAY_WIDTH 320
#define DISPLAY_HEIGHT 240
#define BACKGROUND_COLOR RGB(0, 0, 0)
#define SPEED_X_1 150
#define SPEED_Y_1 40
#define SPEED_X_2 80
#define SPEED_Y_2 40
#define SPEED_X_3 10
#define SPEED_Y_3 40
#define SPEED_SCALE 9
#define SPEED_COLOR RGB(255, 200, 0)
#define SPEED_FILL_RECT_X 10
#define SPEED_FILL_RECT_Y 40
#define SPEED_FILL_RECT_W 225
#define SPEED_FILL_RECT_H 95
#define GEAR_X 250
#define GEAR_Y 50
#define GEAR_SCALE 6
#define GEAR_FILL_RECT_X 250
#define GEAR_FILL_RECT_Y 50
#define GEAR_FILL_RECT_W 60
#define GEAR_FILL_RECT_H 65
#define GEAR_COLOR RGB(255, 0, 0)
#define RPM_X_1 170
#define RPM_Y_1 170
#define RPM_X_2 140
#define RPM_Y_2 170
#define RPM_X_3 110
#define RPM_Y_3 170
#define RPM_SCALE 4
#define RPM_FILL_RECT_X 110
#define RPM_FILL_RECT_Y 170
#define RPM_FILL_RECT_W 97
#define RPM_FILL_RECT_H 45
#define RPM_NORMAL_COLOR RGB(255, 255, 255)
#define RPM_HIGHT_COLOR RGB(0, 255, 0)
#define RPM_RED_ZONE_COLOR RGB(255, 0, 0)
extern volatile uint8_t vcp_buffer[64];
extern volatile uint8_t vcp_flag;
#endif
