# Exercise 6: Enable and test UART1

UART1 on the BeagleBone Black uses P9_24 (TX) and P9_26 (RX). DTS enables the
controller and pin mux; Linux configures baud rate and framing at runtime.

## 1. Add UART1 to the kernel DTS

The kernel source is unpacked under `build-bbb/tmp-glibc/work`. Find its board
file:

```sh
cd ~/Desktop/Yocto
find build-bbb/tmp-glibc/work -path '*/linux-yocto/*/arch/arm/boot/dts/ti/omap/am335x-boneblack.dts'
```

In `am335x-boneblack.dts`, add this near the end:

```dts
&am33xx_pinmux {
	uart1_pins: uart1-pins {
		pinctrl-single,pins = <
			AM33XX_PADCONF(AM335X_PIN_UART1_RXD, PIN_INPUT_PULLUP, MUX_MODE0)
			AM33XX_PADCONF(AM335X_PIN_UART1_TXD, PIN_OUTPUT_PULLDOWN, MUX_MODE0)
		>;
	};
};

&uart1 {
	pinctrl-names = "default";
	pinctrl-0 = <&uart1_pins>;
	status = "okay";
};
```

Keep clean and modified copies, then generate the patch with paths matching
the kernel source tree:

```sh
cp <kernel-path>/am335x-boneblack.dts /tmp/am335x-boneblack.dts.orig
cp <kernel-path>/am335x-boneblack.dts /tmp/am335x-boneblack.dts.uart1
# Edit /tmp/am335x-boneblack.dts.uart1 and add the DTS above.

patch=meta-append1/recipes-kernel/linux/linux-yocto/001-uart1-dts-enable.patch
printf 'Upstream-Status: Inappropriate [configuration]\n\n' > "$patch"
git diff --no-index \
  --label=a/arch/arm/boot/dts/ti/omap/am335x-boneblack.dts \
  --label=b/arch/arm/boot/dts/ti/omap/am335x-boneblack.dts \
  /tmp/am335x-boneblack.dts.orig /tmp/am335x-boneblack.dts.uart1 >> "$patch"
```

`git diff --no-index` returns status 1 when it finds differences; that is
expected here. The output includes `diff --git`, `--- a/...`, and `+++ b/...`.
The kernel append already applies this patch:
`meta-append1/recipes-kernel/linux/linux-yocto_%.bbappend`.

## 2. Configure UART1 at boot with systemd

UART settings are runtime TTY settings, not DTS properties. The one-shot unit
is in `meta-custom1/recipes-core/uart1-setup/uart1-setup/uart1-setup.service`;
its recipe installs and enables it. The image includes `uart1-setup`, and
`test_c_cpp.service` waits for it.

The unit runs:

```sh
stty -F /dev/ttyS1 115200 cs8 -cstopb -parenb raw -echo
```

This means 115200 baud, 8 data bits, no parity, 1 stop bit (8N1), raw mode,
and no local echo.

## 3. Build and flash

```sh
cd ~/Desktop/Yocto
source poky/oe-init-build-env build-bbb
bitbake custom-image
```

Flash the resulting image to the board, then reboot.

## 4. Check the service and application output

On the board:

```sh
systemctl status uart1-setup.service
systemctl show test_c_cpp.service -p StandardOutput -p StandardError -p TTYPath
```

For `test_c_cpp.service`, expect `StandardOutput=tty` and
`TTYPath=/dev/ttyS1`. Do **not** set `StandardOutput=ttyS1`; systemd expects
`StandardOutput=tty` plus `TTYPath`.

## 5. Send a UART test character

Stop the application so it releases the UART. Connect P9_24 (BBB TX) to the
USB-TTL adapter's RX, and connect GND to GND. Use a 3.3 V TTL adapter; do not
connect its VCC. Set the PC serial terminal to 115200 8N1.

```sh
systemctl stop test_c_cpp.service
stty -F /dev/ttyS1 115200 cs8 -cstopb -parenb raw -echo
printf 'UART1 test\r\n' > /dev/ttyS1
```

The text should appear in the PC terminal. `printf` writes the bytes to the
UART; `stty` configures the board end of the serial link.