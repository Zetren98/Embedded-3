#include "config.h"
#include "main.h"
#include "display.h"
#include <stdint.h>
#include <stdlib.h>
/*WR - write, 0 - waiting all commands, 1 - writing received */
#define LCD_WR_0 GPIOB->BRR = (1 << 11)
#define LCD_WR_1 GPIOB->BSRR = (1 << 11)
/*CS - Chip select, 0 - pick display, 1 - let out display */
#define LCD_CS_0 GPIOB->BRR = (1 << 1)
#define LCD_CS_1 GPIOB->BSRR = (1 << 1)
/*RS - register select, C - command, D - data*/
#define LCD_RS_C GPIOB->BRR = (1 << 10)
#define LCD_RS_D GPIOB->BSRR = (1 << 10)
/*RST - reset, 0 - clean, 1 - standart position*/
#define LCD_RST_0 GPIOB->BRR = (1 << 0)
#define LCD_RST_1 GPIOB->BSRR = (1 << 0)
/*Const used for dividing a number into segments*/
static const uint8_t SEGMENT_MAP[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x77
};
/*Func use to place data on processor pins*/
void writing(uint8_t data){
	GPIOA->ODR = (GPIOA->ODR &0xFF00) | data;

	LCD_WR_0;
	LCD_WR_1;
}
/*Func used to send commands to display*/
void reg_select_command(uint8_t cmd){
	LCD_RS_C;
	LCD_CS_0;

	writing(cmd);

	LCD_CS_1;
}
/*Func used to send data to display*/
void reg_select_data(uint8_t data){
	LCD_RS_D;
	LCD_CS_0;

	writing(data);

	LCD_CS_1;
}
/*Func used to starting work and configuration display*/
void display_init(){
	LCD_RST_1;
	HAL_Delay(5);
    LCD_RST_0;
	HAL_Delay(20);
	LCD_RST_1;
	HAL_Delay(150);
	reg_select_command(0x01);
	HAL_Delay(500);

	reg_select_command(0xCB);
	reg_select_data(0x39);
	reg_select_data(0x2C);
	reg_select_data(0x00);
	reg_select_data(0x34);
	reg_select_data(0x02);

	reg_select_command(0xCF);
	reg_select_data(0x00);
	reg_select_data(0xC1);
	reg_select_data(0x30);

    reg_select_command(0xE8);
	reg_select_data(0x85);
	reg_select_data(0x00);
	reg_select_data(0x78);

	reg_select_command(0xEA);
    reg_select_data(0x00);
    reg_select_data(0x00);

	reg_select_command(0xED);
	reg_select_data(0x64);
	reg_select_data(0x03);
	reg_select_data(0x12);
	reg_select_data(0x81);

    reg_select_command(0xF7);
    reg_select_data(0x20);

	reg_select_command(0xC0);
	reg_select_data(0x23);

    reg_select_command(0xC1);
    reg_select_data(0x10);

    reg_select_command(0xC5);
    reg_select_data(0x3E);
    reg_select_data(0x28);

    reg_select_command(0xC7);
    reg_select_data(0x86);

    reg_select_command(0x3A);
    reg_select_data(0x55);

    reg_select_command(0x36);
    reg_select_data(0x28);

	reg_select_command(0x11);
	HAL_Delay(150);
	reg_select_command(0x29);
}
/*Func used for select the area to be painted*/
void set_window(uint16_t x1, uint16_t x_end, uint16_t y1, uint16_t y_end){
	reg_select_command(0x2A);
	reg_select_data(x1 >> 8);
	reg_select_data(x1 & 0xFF);
	reg_select_data(x_end >> 8);
	reg_select_data(x_end & 0xFF);

	reg_select_command(0x2B);
	reg_select_data(y1 >> 8);
	reg_select_data(y1 & 0xFF);
	reg_select_data(y_end >> 8);
	reg_select_data(y_end & 0xFF);

	reg_select_command(0x2C);
	}
/*Func used for painting shape*/
void painting(uint32_t count, uint16_t color) {
    LCD_RS_D;
    LCD_CS_0;

    uint8_t hi_byte = color >> 8;
    uint8_t lo_byte = color & 0xFF;
    uint32_t porta_mask = GPIOA->ODR & 0xFF00;
    uint32_t val_hi = porta_mask | hi_byte;
    uint32_t val_lo = porta_mask | lo_byte;
    uint32_t block_cnt = count / 8;
    uint32_t remainder = count % 8;

    while (block_cnt--) {
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
    }

    while (remainder--) {
        GPIOA->ODR = val_hi; LCD_WR_0; LCD_WR_1;
        GPIOA->ODR = val_lo; LCD_WR_0; LCD_WR_1;
    }

    LCD_CS_1;
}

/*Func used for control func of print and select area*/
void display_control(uint16_t x1, uint16_t y1, uint16_t color, uint16_t w){
	uint16_t x_end = x1 + w -1;

	set_window(x1, x_end, y1, y1);
	painting(w, color);
}
/*Func used for painting background and another squarts*/
void display_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color){
	uint16_t x_end = x + w -1;
	uint16_t y_end = y + h -1;
	uint32_t size = h*w;

	set_window(x, x_end, y, y_end);
	painting (size, color);
}

static void fill_convex_polygon(Point_t* points, uint8_t count, uint16_t color) {
    if (count < 3) return;

    int16_t min_y = points[0].y;
    int16_t max_y = points[0].y;

    for (uint8_t i = 1; i < count; i++) {
        if (points[i].y < min_y) min_y = points[i].y;
        if (points[i].y > max_y) max_y = points[i].y;
    }

    for (int16_t y = min_y; y <= max_y; y++) {
        int16_t node_x[10];
        uint8_t nodes = 0;
        int16_t j = count - 1;

        for (int16_t i = 0; i < count; i++) {
            int16_t yi = points[i].y;
            int16_t yj = points[j].y;
            int16_t xi = points[i].x;
            int16_t xj = points[j].x;

            if ((yi < y && yj >= y) || (yj < y && yi >= y)) {
                node_x[nodes++] = xi + (int32_t)(y - yi) * (xj - xi) / (yj - yi);
            }
            j = i;
        }

        if (nodes >= 2) {

            for (uint8_t k = 0; k < nodes - 1; k++) {

                for (uint8_t m = k + 1; m < nodes; m++) {

                    if (node_x[k] > node_x[m]) {
                        int16_t t = node_x[k]; node_x[k] = node_x[m]; node_x[m] = t;
                    }
                }
            }

            for (uint8_t k = 0; k < nodes; k += 2) {

                if (node_x[k+1] >= node_x[k]) {
                    display_control(node_x[k], y, color, (node_x[k+1] - node_x[k]) + 1);
                }
            }
        }
    }
}

static void transform_and_draw(Point_t* pts, uint8_t count, int16_t offset_x, int16_t offset_y, int slant, int16_t total_height, uint16_t color) {
    for (uint8_t i = 0; i < count; i++) {
        int16_t local_y = pts[i].y;
        int16_t inverted_y = total_height - local_y;
        int16_t shear = (int16_t)(inverted_y * slant / 100);
        pts[i].x += shear + offset_x;
        pts[i].y += offset_y;
    }

    fill_convex_polygon(pts, count, color);
}

void draw_digit(int16_t x, int16_t y, uint8_t scale, uint16_t color, uint8_t num) {
    if (num > 10) return;
    uint8_t code = SEGMENT_MAP[num];
    int16_t W = 6 * scale;
    int16_t H_half = 5 * scale;
    int16_t H_total = H_half * 2;
    int16_t TH = (int16_t)(((14 * scale)/10));
    if (TH % 2 != 0) TH++;
    int16_t GAP = 2;
    int slant_factor = 35;
    Point_t poly[6];

    if (code & 0x01) {
        poly[0] = (Point_t){0 + GAP, 0};
        poly[1] = (Point_t){W - GAP, 0};
        poly[2] = (Point_t){W - TH - GAP, TH};
        poly[3] = (Point_t){TH + GAP, TH};

        transform_and_draw(poly, 4, x, y, slant_factor, H_total, color);
    }

    if (code & 0x40) {
        int16_t mid = H_half;
        int16_t half_th = TH / 2;

        poly[0] = (Point_t){GAP + half_th, mid};
        poly[1] = (Point_t){GAP + TH, mid - half_th};
        poly[2] = (Point_t){W - GAP - TH, mid - half_th};
        poly[3] = (Point_t){W - GAP - half_th, mid};
        poly[4] = (Point_t){W - GAP - TH, mid + half_th};
        poly[5] = (Point_t){GAP + TH, mid + half_th};

        transform_and_draw(poly, 6, x, y, slant_factor, H_total, color);
    }

    if (code & 0x08) {
        int16_t bot = H_total;
        poly[0] = (Point_t){TH + GAP, bot - TH};
        poly[1] = (Point_t){W - TH - GAP, bot - TH};
        poly[2] = (Point_t){W - GAP, bot};
        poly[3] = (Point_t){0 + GAP, bot};

        transform_and_draw(poly, 4, x, y, slant_factor, H_total, color);
    }

    if (code & 0x20) {
        int16_t mid = H_half;
        int16_t half_th = TH / 2;

        poly[0] = (Point_t){0, 0 + GAP};
        poly[1] = (Point_t){TH, TH + GAP};
        poly[2] = (Point_t){TH, mid - half_th - GAP};
        poly[3] = (Point_t){TH/2, mid - GAP};
        poly[4] = (Point_t){0, mid - GAP};

        transform_and_draw(poly, 5, x, y, slant_factor, H_total, color);
    }

    if (code & 0x02) {
        int16_t mid = H_half;
        int16_t half_th = TH / 2;

        poly[0] = (Point_t){W - TH, TH + GAP};
        poly[1] = (Point_t){W, 0 + GAP};
        poly[2] = (Point_t){W, mid - GAP};
        poly[3] = (Point_t){W - TH/2, mid - GAP};
        poly[4] = (Point_t){W - TH, mid - half_th - GAP};

        transform_and_draw(poly, 5, x, y, slant_factor, H_total, color);
    }

    if (code & 0x10) {
        int16_t mid = H_half;
        int16_t bot = H_total;
        int16_t half_th = TH / 2;

        poly[0] = (Point_t){0, mid + GAP};
        poly[1] = (Point_t){TH/2, mid + GAP};
        poly[2] = (Point_t){TH, mid + half_th + GAP};
        poly[3] = (Point_t){TH, bot - TH - GAP};
        poly[4] = (Point_t){0, bot - GAP};

        transform_and_draw(poly, 5, x, y, slant_factor, H_total, color);
    }

    if (code & 0x04) {
        int16_t mid = H_half;
        int16_t bot = H_total;
        int16_t half_th = TH / 2;

        poly[0] = (Point_t){W - TH, mid + half_th + GAP};
        poly[1] = (Point_t){W - TH/2, mid + GAP};
        poly[2] = (Point_t){W, mid + GAP};
        poly[3] = (Point_t){W, bot - GAP};
        poly[4] = (Point_t){W - TH, bot - TH - GAP};

        transform_and_draw(poly, 5, x, y, slant_factor, H_total, color);
    }
}

void display_speed_drawing(int current_speed){
	display_fill_rect(SPEED_FILL_RECT_X, SPEED_FILL_RECT_Y, SPEED_FILL_RECT_W, SPEED_FILL_RECT_H, BACKGROUND_COLOR);

    if (current_speed < 10) {
    	draw_digit(SPEED_X_1, SPEED_Y_1, SPEED_SCALE, SPEED_COLOR, current_speed);
    }

    else if (current_speed < 100) {
    	draw_digit(SPEED_X_2, SPEED_Y_2, SPEED_SCALE, SPEED_COLOR, current_speed / 10);
    	draw_digit(SPEED_X_1, SPEED_Y_1, SPEED_SCALE, SPEED_COLOR, current_speed % 10);
    }

    else {
    	draw_digit(SPEED_X_3, SPEED_Y_3, SPEED_SCALE, SPEED_COLOR, current_speed / 100);
    	draw_digit(SPEED_X_2, SPEED_Y_2, SPEED_SCALE, SPEED_COLOR, (current_speed / 10) % 10);
    	draw_digit(SPEED_X_1, SPEED_Y_1, SPEED_SCALE, SPEED_COLOR, current_speed % 10);
    }
}

void display_gear_drawing (int current_gear){
	display_fill_rect(GEAR_FILL_RECT_X, GEAR_FILL_RECT_Y, GEAR_FILL_RECT_W, GEAR_FILL_RECT_H, BACKGROUND_COLOR);
        draw_digit(GEAR_X, GEAR_Y, GEAR_SCALE, GEAR_COLOR, current_gear);
}

void display_rpm_drawing(int current_rpm, int max_rpm, int red_zone_rpm){
	uint16_t rpm_color;
	if (red_zone_rpm  > current_rpm){
		rpm_color = RPM_NORMAL_COLOR;
	}
	else if(red_zone_rpm <= current_rpm && max_rpm*0.95 > current_rpm){
		rpm_color = RPM_HIGHT_COLOR;
	}
	else {
		rpm_color = RPM_RED_ZONE_COLOR;
	}
	display_fill_rect(RPM_FILL_RECT_X, RPM_FILL_RECT_Y, RPM_FILL_RECT_W, RPM_FILL_RECT_H, BACKGROUND_COLOR);
    if (current_rpm < 10){
    	draw_digit(RPM_X_1, RPM_Y_1, RPM_SCALE, rpm_color, current_rpm);
    }
    else if(current_rpm < 100) {
    	draw_digit(RPM_X_2, RPM_Y_2, RPM_SCALE, rpm_color, current_rpm / 10);
    	draw_digit(RPM_X_1, RPM_Y_1, RPM_SCALE, rpm_color, current_rpm % 10);
    }

    else {
    	draw_digit(RPM_X_3, RPM_Y_3, RPM_SCALE, rpm_color, current_rpm / 100);
    	draw_digit(RPM_X_2, RPM_Y_2, RPM_SCALE, rpm_color, (current_rpm / 10) % 10);
    	draw_digit(RPM_X_1, RPM_Y_1, RPM_SCALE, rpm_color, current_rpm % 10);
    }
}

