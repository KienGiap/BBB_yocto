SUMMARY = "Configure UART1 serial settings"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://uart1-setup.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_SERVICE:${PN} = "uart1-setup.service"
SYSTEMD_AUTO_ENABLE = "enable"

RDEPENDS:${PN} = "coreutils"

do_install() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/uart1-setup.service ${D}${systemd_system_unitdir}/uart1-setup.service
}

FILES:${PN} += "${systemd_system_unitdir}/uart1-setup.service"
