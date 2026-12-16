#ifndef SSD1306_DRIVER_H
#define SSD1306_DRIVER_H

#include <stddef.h>
#include <stdint.h>

int ssd1306_open(void);
void ssd1306_close(void);
void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_write_text(const char *text, int page, int col);

#endif
