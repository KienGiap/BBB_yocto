SUMMARY = "Message Queue IPC demo"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
FILESEXTRAPATHS:prepend := "${THISDIR}/messagequeue:"
#1.Add more files to SRC_URI if needed
SRC_URI = "file://consumer.c \
           file://producer.c \
           file://constant.h \
           file://consumer.service \
           file://producer.service \
"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = " consumer.service \
                        producer.service \
"
SYSTEMD_AUTO_ENABLE = "enable"

#2.Also modify this compile command
# C++ vs C source code example
do_compile() {
    ${CC} ${LDFLAGS}  ${CFLAGS} consumer.c -o demo_consumer
    ${CC} ${LDFLAGS}  ${CFLAGS} producer.c -o demo_producer

}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 demo_consumer ${D}${bindir}/demo_consumer
    install -m 0755 demo_producer ${D}${bindir}/demo_producer

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 consumer.service ${D}${systemd_system_unitdir}/consumer.service
    install -m 0644 producer.service ${D}${systemd_system_unitdir}/producer.service

}

FILES:${PN} += "${systemd_system_unitdir}/consumer.service \
                 ${systemd_system_unitdir}/producer.service \
"