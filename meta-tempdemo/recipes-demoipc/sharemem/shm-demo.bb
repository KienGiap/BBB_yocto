SUMMARY = "Shared memory IPC demo"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
#1.Add more files to SRC_URI if needed
SRC_URI = "file://shm_consumer.c \
           file://shm_producer.c \
"

S = "${WORKDIR}"

FILES:${PN} += "/home/root/shm_consumer.c /home/root/shm_producer.c"

do_install() {
    install -d ${D}/home/root
    install -m 0644 ${S}/shm_consumer.c ${D}/home/root/shm_consumer.c
    install -m 0644 ${S}/shm_producer.c ${D}/home/root/shm_producer.c
}