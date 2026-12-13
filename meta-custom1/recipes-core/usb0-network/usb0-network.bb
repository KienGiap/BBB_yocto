SUMMARY = "Configure the USB Ethernet gadget interface"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://usb0-network.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_SERVICE:${PN} = "usb0-network.service"
SYSTEMD_AUTO_ENABLE = "enable"
RDEPENDS:${PN} = "iproute2"

do_install() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/usb0-network.service ${D}${systemd_system_unitdir}/usb0-network.service
}

FILES:${PN} += "${systemd_system_unitdir}/usb0-network.service"
