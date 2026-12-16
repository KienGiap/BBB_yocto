#include <stdlib.h>
#include <unistd.h>

#include "ssd1306_driver.h"

int main(void)
{
    if (ssd1306_open() < 0) {
        return EXIT_FAILURE;
    }

    ssd1306_init();
    ssd1306_clear();
    // max 128 columns, 8 pages (0-7)
    ssd1306_write_text("Xinchao 0123456789", 1, 0);
    ssd1306_write_text("Toi la 0123456789", 2, 0);
    ssd1306_write_text("May tinh 0123456789", 3, 0);
    ssd1306_write_text("ChAn MaN 0123456789", 4, 0);
    ssd1306_write_text("SaChVo 0123456789", 5, 0);
    ssd1306_write_text("ChAn MaN 0123456789", 6, 0);
    ssd1306_write_text("SaChVo 0123456789", 7, 0);

    while (1) {
        // keep this process alive
        sleep(1);
    }
}
