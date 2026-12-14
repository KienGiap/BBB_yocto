SUMMARY = "SSD1306 I2C-2 init"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://main_ssd1306.c \
           file://display_oled.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "display_oled.service"
SYSTEMD_AUTO_ENABLE = "enable"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} main_ssd1306.c -o main_ssd1306
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 main_ssd1306 ${D}${bindir}/main_ssd1306

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 display_oled.service ${D}${systemd_system_unitdir}/display_oled.service
}

FILES:${PN} += "${systemd_system_unitdir}/display_oled.service"