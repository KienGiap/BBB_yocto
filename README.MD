# Yocto BeagleBone Quick Start

## 1. Get Poky

Poky and the meta-layers belong side by side in `~/Desktop/Yocto/`.

If `poky/` does not exist:

```sh
cd ~/Desktop/Yocto
git clone --branch scarthgap --single-branch \
  https://git.yoctoproject.org/poky.git poky
```

If it already exists, update it (check `git status` first; save local changes):

```sh
cd ~/Desktop/Yocto/poky
git status --short --branch
git pull --ff-only origin scarthgap
```

## 2. Configure and build

Use the Scarthgap-compatible layers and the `beaglebone-yocto` target:

```sh
cd ~/Desktop/Yocto/poky
source oe-init-build-env ~/Desktop/Yocto/build-bbb
```

In the build directory, check `conf/local.conf` has:

```conf
MACHINE ??= "beaglebone-yocto"
```

Check `conf/bblayers.conf` includes these custom layers:

```text
~/Desktop/Yocto/meta-custom1
~/Desktop/Yocto/meta-append1
~/Desktop/Yocto/meta-append2
```

Check all enabled layers:

```sh
bitbake-layers show-layers
```

If a custom layer is missing, add it:

```sh
bitbake-layers add-layer ~/Desktop/Yocto/meta-custom1
bitbake-layers add-layer ~/Desktop/Yocto/meta-append1
bitbake-layers add-layer ~/Desktop/Yocto/meta-append2
```

Build the minimal image:

```sh
bitbake core-image-minimal
```

## 3. Find the image

Look in:

```text
~/Desktop/Yocto/build-bbb/tmp/deploy/images/beaglebone-yocto/
```

Choose the image format supported by your board/boot method. Writing an image
to an SD card erases the selected card. Verify the device before writing.

## Quick reminders

- Use a supported 64-bit Linux build host and install the
  [Scarthgap build-host packages](https://docs.yoctoproject.org/scarthgap/ref-manual/system-requirements.html).
- Keep Poky and all layers on compatible Scarthgap branches.
- Re-enter the build environment in each new terminal with the `source`
  command above.
- Keep `build-bbb/downloads/` and `build-bbb/sstate-cache/` to speed up rebuilds.
