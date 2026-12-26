SUMMARY = "Socket IPC demo"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
FILESEXTRAPATHS:prepend := "${THISDIR}/socketipc:"
#1.Add more files to SRC_URI if needed
SRC_URI = "file://serverdemo.cpp \
           file://clientdemo.cpp \
"

S = "${WORKDIR}"

FILES:${PN} += "/home/root/serverdemo.cpp /home/root/clientdemo.cpp"

do_install() {
    install -d ${D}/home/root
    install -m 0644 ${S}/serverdemo.cpp ${D}/home/root/serverdemo.cpp
    install -m 0644 ${S}/clientdemo.cpp ${D}/home/root/clientdemo.cpp
}