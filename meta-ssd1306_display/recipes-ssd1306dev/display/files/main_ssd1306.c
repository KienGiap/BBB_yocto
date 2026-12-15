#include <stdlib.h>
#include <unistd.h>

#include "ssd1306_driver.h"

int main(void)
{
    if (ssd1315_open() < 0) {
        return EXIT_FAILURE;
    }

    ssd1315_init();
    ssd1315_clear();
    ssd1315_write_text("ledoH Hello Hello", 0, 0);

    while (1) {
        sleep(1);
    }
}
// scp /home/kien/Desktop/Yocto/build-bbb/tmp-glibc/work/cortexa8hf-neon-oe-linux-gnueabi/ssd1306display/1.0/image/usr/bin/main_ssd1306 root@192.168.7.1:/tmp/main_ssd1306

// ssh root@192.168.7.1 \
//  'sudo install -m 0755 /tmp/main_ssd1306 /usr/bin/main_ssd1306 &&
//  sudo systemctl restart display_oled.service'