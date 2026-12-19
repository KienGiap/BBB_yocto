FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"
SRC_URI += "file://usb-gadget.cfg \ 
            file://001-uart1-dts-enable.patch \
"
