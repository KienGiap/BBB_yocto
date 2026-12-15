SUMMARY = "SSD1306 I2C-2 init"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

#1.Add more files to SRC_URI if needed
SRC_URI = "file://main_ssd1306.c \
           file://ssd1306_driver.c \
           file://ssd1306_driver.h \
           file://display_oled.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "display_oled.service"
SYSTEMD_AUTO_ENABLE = "enable"

#2.Also modify this compile command
do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} main_ssd1306.c ssd1306_driver.c -o main_ssd1306
}
# C++ vs C source code example
# do_compile() {
#     ${CC} ${CPPFLAGS} ${CFLAGS} -c driver.c -o driver.o
#     ${CXX} ${CPPFLAGS} ${CXXFLAGS} -c application.cpp -o application.o
#     ${CXX} ${LDFLAGS} driver.o application.o -o my_app
# }
do_install() {
    install -d ${D}${bindir}
    install -m 0755 main_ssd1306 ${D}${bindir}/main_ssd1306

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 display_oled.service ${D}${systemd_system_unitdir}/display_oled.service
}

FILES:${PN} += "${systemd_system_unitdir}/display_oled.service"