# BeagleBone Black USB networking

This explains the USB/SSH-related source changes line by line, then gives the
build, flash, and Mac connection steps. Unrelated packages already listed in
the image append are not covered here.

## 1. Which kernel recipe gets the change?

The build uses `MACHINE = "beaglebone-yocto"`. The
[machine config](poky/meta-yocto-bsp/conf/machine/beaglebone-yocto.conf) selects
the kernel provider and version:

```bitbake
PREFERRED_PROVIDER_virtual/kernel ?= "linux-yocto"
PREFERRED_VERSION_linux-yocto ?= "6.6%"
```

- `PREFERRED_PROVIDER_virtual/kernel` says to use the recipe that provides
  `virtual/kernel`; for this machine, that is `linux-yocto`.
- `PREFERRED_VERSION_linux-yocto` prefers a 6.6 version. The matching recipe
  is [linux-yocto_6.6.bb](poky/meta/recipes-kernel/linux/linux-yocto_6.6.bb).
- Therefore, [linux-yocto_%.bbappend](meta-append1/recipes-kernel/linux/linux-yocto_%25.bbappend)
  is the append filename. `%` matches the recipe's version (`6.6` here).
  An append for a different provider, such as `linux-ti-staging`, would not
  change this selected kernel.

## 2. Kernel append, line by line

Source: [linux-yocto_%.bbappend](meta-append1/recipes-kernel/linux/linux-yocto_%25.bbappend)

```bitbake
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"
SRC_URI += "file://usb-gadget.cfg"
```

- `FILESEXTRAPATHS:prepend` adds a directory to the start of BitBake's local
  file search path.
- `:=` expands the values immediately. `${THISDIR}` is the directory containing
  the append; `${PN}` is the recipe name, `linux-yocto`. Together they point
  BitBake to `recipes-kernel/linux/linux-yocto/`.
- The trailing `:` separates this path from other search paths.
- `SRC_URI +=` adds `usb-gadget.cfg` to the kernel recipe's input files.
  The kernel configuration task detects and applies the fragment. Adding it to
  an image recipe would not change the kernel config.

## 3. Kernel config fragment, line by line

Source: [usb-gadget.cfg](meta-append1/recipes-kernel/linux/linux-yocto/usb-gadget.cfg)

```config
CONFIG_USB_ETH=m
CONFIG_USB_ETH_RNDIS=y
```

- `CONFIG_USB_ETH=m` builds the legacy USB Ethernet gadget driver as the
  loadable module `g_ether.ko`. `m` means module; `y` would build it into the
  kernel instead.
- `CONFIG_USB_ETH_RNDIS=y` enables RNDIS support within that gadget driver.
  RNDIS is useful for Windows hosts; it is not the reason macOS gets its
  Ethernet connection.

The original proposed fragment had more settings:

| Setting | Meaning | Why it is not in this fragment |
| --- | --- | --- |
| `CONFIG_USB_SUPPORT=y` | USB subsystem support | Already enabled by the selected board kernel config. |
| `CONFIG_USB_GADGET=y` | Framework for Linux to act as a USB device | Already enabled. |
| `CONFIG_USB_MUSB_HDRC=y` | MUSB controller core used by the board | Already enabled. |
| `CONFIG_USB_MUSB_DSPS=y` | TI integration for the MUSB controller | Already enabled. |
| `CONFIG_USB_MUSB_DUAL_ROLE=y` | Allows MUSB host/device roles | Already enabled; the device tree selects the role for each port. |
| `CONFIG_NOP_USB_XCEIV=y` | Generic no-op USB transceiver helper | Already enabled. |
| `CONFIG_AM335X_PHY_USB=y` | AM335x USB PHY support | Already enabled. |

These settings are in the generated kernel config already, so repeating them
in the fragment is unnecessary. The generated `.config` is a build output, not
the file to edit:

```text
build-bbb/tmp-glibc/work/beaglebone_yocto-oe-linux-gnueabi/linux-yocto/6.6.160+git/linux-beaglebone_yocto-standard-build/.config
```

## 4. Image append: install the required modules

Source: [custom-image.bbappend](meta-append1/recipes-core/images/custom-image.bbappend)

```bitbake
IMAGE_INSTALL:append = " kernel-module-g-ether \
                         kernel-module-usb-f-ecm \
                         kernel-module-usb-f-ecm-subset \
"
```

- `IMAGE_INSTALL:append` adds packages to the image's root filesystem.
- The space after the opening quote separates the new package names from the
  existing `IMAGE_INSTALL` list.
- `kernel-module-g-ether` contains `g_ether.ko`, which creates the USB Ethernet
  gadget.
- `kernel-module-usb-f-ecm` contains the ECM Ethernet gadget function.
- `kernel-module-usb-f-ecm-subset` contains the CDC Ethernet subset function.
- The `\` characters continue the quoted value onto the next line. The final
  quote ends the appended package list.

The function modules are separate from `g_ether`. `g_ether` can request them
dynamically when it starts; if they are missing, binding can fail with
`-2` (`ENOENT`). They were explicitly installed because they were absent from
the earlier image.

The image append also enables SSH and development settings:

```bitbake
IMAGE_FEATURES:append = " ssh-server-dropbear \
                          debug-tweaks \
"
```

- `IMAGE_FEATURES:append` adds image features without replacing existing ones.
- `ssh-server-dropbear` installs the Dropbear SSH server.
- `debug-tweaks` enables development conveniences, including easier root
  access. Remove it and configure secure credentials for a production image.
- The backslashes continue the value; the final quote ends it.

`kernel-modules` is an aggregate package for modules the kernel has already
built. It does not enable kernel options or create a missing `.ko`. The earlier
kernel config had USB Ethernet disabled, so there was no `g_ether.ko` package
for `kernel-modules` to include.

## 5. Load `g_ether` at boot

Source: [bbbdistro.conf](meta-custom1/conf/distro/bbbdistro.conf)

```bitbake
KERNEL_MODULE_AUTOLOAD += "g_ether"
```

`KERNEL_MODULE_AUTOLOAD` tells Yocto to load the named module at boot. `+=`
adds `g_ether` to the variable rather than replacing any existing entries.
The installed module package and the autoload setting are both needed.

## 6. Install the board's `usb0` network configuration

Append source:
[init-ifupdown_%.bbappend](meta-custom1/recipes-core/init-ifupdown/init-ifupdown_%25.bbappend)

```bitbake
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
```

This adds this append's `files/` directory to BitBake's file search path.
The original `init-ifupdown` recipe already requests `file://interfaces`, so
BitBake uses this layer's `interfaces` file instead of the default one.

Replacement file:
[interfaces](meta-custom1/recipes-core/init-ifupdown/files/interfaces)

```text
auto lo
iface lo inet loopback

auto usb0
iface usb0 inet static
    address 192.168.7.2
    netmask 255.255.255.0
```

- `auto lo` asks ifupdown to bring up the local loopback interface at boot.
- `iface lo inet loopback` defines that interface as the standard loopback.
- The blank line separates interface stanzas.
- `auto usb0` asks ifupdown to bring up `usb0` at boot.
- `iface usb0 inet static` declares `usb0` as an interface with a static IPv4
  configuration.
- `address` assigns the board `192.168.7.2`.
- `netmask` sets a `/24` network (`255.255.255.0`).

This file configures the address after `g_ether` creates `usb0`; it cannot
create the USB gadget interface by itself.

## 7. Build and connect

Build the image:

```sh
cd ~/Desktop/Yocto/poky
source oe-init-build-env ~/Desktop/Yocto/build-bbb
bitbake custom-image
```

Flash this WIC image to the SD card. Flash the whole image so the matching
kernel, device tree, and root filesystem are installed:

```text
~/Desktop/Yocto/build-bbb/tmp-glibc/deploy/images/beaglebone-yocto/custom-image-beaglebone-yocto.rootfs.wic
```

Connect the 2021 MacBook Pro with M1 Pro to the BeagleBone's **mini-USB device
port** using a data-capable USB-C-to-mini-USB cable or adapter. Do not use the
BeagleBone's full-size USB host port.

On macOS, open **System Settings → Network**, select the USB Ethernet service,
then **Details → TCP/IP**. Set **Configure IPv4** to **Manually**:

- IP address: `192.168.7.1`
- Subnet mask: `255.255.255.0`
- Router and DNS: blank

Test and connect from Mac Terminal:

```sh
ping -c 4 192.168.7.2
ssh root@192.168.7.2
```

On the board, `ip -4 addr show usb0` should show `192.168.7.2/24`.
