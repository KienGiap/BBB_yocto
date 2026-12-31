FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"
SRC_URI += "file://usb-gadget.cfg \
            file://001-uart1-dts-enable.patch \
            file://002-esp-hosted-spi0.patch \
            file://esp-hosted.cfg \
"
