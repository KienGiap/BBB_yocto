#ifndef SSD1306_DRIVER_H
#define SSD1306_DRIVER_H

#include <stddef.h>
#include <stdint.h>

int ssd1315_open(void);
void ssd1315_close(void);
void ssd1315_init(void);
void ssd1315_clear(void);
void ssd1315_write_text(const char *text, int page, int col);

#endif
