SUMMARY = "ESP-Hosted Linux SPI driver"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://../LICENSE;md5=e6a75371ba4d16749254a51215d13f97"

SRC_URI = "git://github.com/espressif/esp-hosted-linux.git;protocol=https;branch=master"
SRCREV = "fd841e0ee7f7f80d3c5dfcb33a83acaf5acf4e76"
S = "${WORKDIR}/git/host"

inherit module

EXTRA_OEMAKE = "target=spi KERNEL=${STAGING_KERNEL_BUILDDIR}"

# The driver Makefile has no modules_install target
do_install() {
    install -d ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra
    install -m 0644 ${S}/esp32_spi.ko ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/
}

KERNEL_MODULE_AUTOLOAD += "esp32_spi"