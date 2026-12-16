SUMMARY = "TEST C/C++ application with systemd service"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

#1.Add more files to SRC_URI if needed
SRC_URI = "file://main_test.cpp \
           file://driver_api.c \
           file://driver_api.h \
           file://test_c_cpp.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_PACKAGES = "${PN}"
SYSTEMD_SERVICE:${PN} = "test_c_cpp.service"
SYSTEMD_AUTO_ENABLE = "enable"

#2.Also modify this compile command
# C++ vs C source code example
do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} -c driver_api.c -o driver_api.o
    ${CXX} ${CPPFLAGS} ${CXXFLAGS} -c main_test.cpp -o main_test.o
    ${CXX} ${LDFLAGS} main_test.o driver_api.o -o demo_cpp
}
do_install() {
    install -d ${D}${bindir}
    install -m 0755 demo_cpp ${D}${bindir}/demo_cpp

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 test_c_cpp.service ${D}${systemd_system_unitdir}/test_c_cpp.service
}

FILES:${PN} += "${systemd_system_unitdir}/test_c_cpp.service"