# Add the ESP32-Hosted driver source to the BeagleBone Black Yocto build

This exercise downloads the ESP-Hosted Linux SPI driver source from GitHub,
builds `esp32_spi.ko` for the board kernel, and installs the module into the
Yocto image.

The board is a BeagleBone Black running `beaglebone-yocto`. The ESP32 is
connected over SPI0.

## 1. Add a Git source recipe

Create the ESP-Hosted recipe:

```text
meta-append1/recipes-kernel/esp-hosted/esp-hosted_git.bb
```

The recipe fetches the upstream repository and selects a fixed commit:

```bitbake
SUMMARY = "ESP-Hosted Linux SPI driver"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://../LICENSE;md5=e6a75371ba4d16749254a51215d13f97"

SRC_URI = "git://github.com/espressif/esp-hosted-linux.git;protocol=https;branch=master"
SRCREV = "fd841e0ee7f7f80d3c5dfcb33a83acaf5acf4e76"
S = "${WORKDIR}/git/host"

inherit module

EXTRA_OEMAKE = "target=spi KERNEL=${STAGING_KERNEL_BUILDDIR}"
```

Source: [esp-hosted_git.bb](meta-append1/recipes-kernel/esp-hosted/esp-hosted_git.bb)

- `SRC_URI` tells BitBake to clone the ESP-Hosted repository.
- `protocol=https` uses GitHub over HTTPS.
- `branch=master` selects the source branch.
- `SRCREV` pins the build to one exact commit.
- `S` points at the `host/` directory, where the SPI driver Makefile is located.
- `inherit module` provides the standard Yocto kernel-module tasks.
- `EXTRA_OEMAKE` selects the SPI target and board kernel build directory.

Pinning `SRCREV` is preferable to an unqualified branch for reproducible builds.

## 2. Install and autoload the driver module

The upstream Makefile does not provide a usable `modules_install` target, so
the recipe installs the compiled module explicitly:

```bitbake
do_install() {
    install -d ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra
    install -m 0644 ${S}/esp32_spi.ko \
        ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/
}

KERNEL_MODULE_AUTOLOAD += "esp32_spi"
```

`do_install()` copies `esp32_spi.ko` into the board root filesystem.
`KERNEL_MODULE_AUTOLOAD` asks Yocto to load the module during boot.

## 3. Enable the required kernel options

Create the kernel configuration fragment:

```text
meta-append1/recipes-kernel/linux/linux-yocto/esp-hosted.cfg
```

```config
CONFIG_WIRELESS=y
CONFIG_CFG80211=m
CONFIG_SPI=y
CONFIG_SPI_OMAP24XX=y
```

Source: [esp-hosted.cfg](meta-append1/recipes-kernel/linux/linux-yocto/esp-hosted.cfg)

- `CONFIG_WIRELESS` provides the Linux wireless subsystem.
- `CONFIG_CFG80211` provides the cfg80211 configuration API.
- `CONFIG_SPI` enables the SPI subsystem.
- `CONFIG_SPI_OMAP24XX` enables the BeagleBone AM335x SPI controller.

Add this fragment and the device-tree patch to the Linux recipe:

```text
meta-append1/recipes-kernel/linux/linux-yocto_%.bbappend
```

```bitbake
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI += "file://usb-gadget.cfg \
            file://001-uart1-dts-enable.patch \
            file://002-esp-hosted-spi0.patch \
            file://esp-hosted.cfg \
"
```

Source:
[linux-yocto_%.bbappend](meta-append1/recipes-kernel/linux/linux-yocto_%25.bbappend)

## 4. Configure SPI0 and the ESP32 pins

The patch adds an SPI0 node and pin multiplexing to the BeagleBone Black
device tree:

```text
meta-append1/recipes-kernel/linux/linux-yocto/002-esp-hosted-spi0.patch
```

It configures these board connections:

| ESP32 signal | BeagleBone pin | AM335x mode |
| --- | --- | --- |
| SCLK | P9_22 | SPI0 SCLK |
| MISO | P9_21 | SPI0 MISO |
| MOSI | P9_18 | SPI0 MOSI |
| CS | P9_17 | SPI0 CS |
| Handshake | P9_15 | GPIO1_16 |
| Data ready | P9_23 | GPIO1_17 |
| Reset/Enable | P9_12 | GPIO1_28 |

The device-tree node declares the ESP32 and the reset, handshake, and
data-ready GPIO signals:

```dts
esp32@0 {
    compatible = "espressif,esp32-spi";
    reg = <0>;
    spi-max-frequency = <10000000>;
    spi-cpol;
    handshake-gpios = <&gpio1 16 GPIO_ACTIVE_HIGH>;
    data-ready-gpios = <&gpio1 17 GPIO_ACTIVE_HIGH>;
    reset-gpios = <&gpio1 28 GPIO_ACTIVE_LOW>;
};
```

Source:
[002-esp-hosted-spi0.patch](meta-append1/recipes-kernel/linux/linux-yocto/002-esp-hosted-spi0.patch)

## 5. Install the package in the image

Add the ESP-Hosted package and module autoload setting to
`build-bbb/conf/local.conf`:

```conf
IMAGE_INSTALL:append = " esp-hosted iw wpa-supplicant"
KERNEL_MODULE_AUTOLOAD += "esp32_spi"
```

Source: [local.conf](build-bbb/conf/local.conf)

The image packages provide:

- `esp-hosted`: the `esp32_spi.ko` kernel module
- `iw`: inspect wireless interfaces
- `wpa-supplicant`: configure WPA/WPA2 wireless networks

The recipe's `KERNEL_MODULE_AUTOLOAD` setting and the `local.conf` setting are
both repeated here for consistency. One setting can be sufficient where
package construction already provides the module autoload entry.

## 6. Fetch and build

Enter the build environment and fetch the ESP-Hosted source:

```sh
cd ~/Desktop/Yocto/poky
source oe-init-build-env ~/Desktop/Yocto/build-bbb

bitbake esp-hosted -c fetch
```

The downloaded repository is cached under:

```text
build-bbb/downloads/git2/
```

Cleanly build the recipe and kernel:

```sh
bitbake esp-hosted
bitbake custom-image
```

If a kernel source or device-tree patch has changed, force BitBake to rebuild
the kernel and image:

```sh
bitbake linux-yocto -c cleansstate
bitbake linux-yocto -c compile
bitbake esp-hosted -c clean
bitbake esp-hosted
bitbake custom-image
```

## 7. Flash and verify on the board

Flash the newly built image to the BeagleBone Black SD card:

```text
build-bbb/tmp-glibc/deploy/images/beaglebone-yocto/custom-image-beaglebone-yocto.rootfs.wic
```

After booting, verify that SPI0 is enabled:

```sh
ls /sys/class/spi_master
ls /sys/bus/spi/devices
```

The ESP-Hosted driver should produce a module and device entry:

```sh
lsmod | grep esp32
modinfo esp32_spi
dmesg | grep -i esp
```

If the module did not load automatically:

```sh
modprobe esp32_spi
dmesg | tail -n 50
```

If module loading fails, check the kernel log for missing firmware, GPIO,
SPI-controller, or device-node errors. Also verify that the ESP32 firmware is
compatible with the ESP-Hosted Linux host driver.
