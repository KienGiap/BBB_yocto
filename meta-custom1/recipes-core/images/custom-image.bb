SUMMARY = "My custom linux image"
IMAGE_INSTALL = "packagegroup-core-boot ${CORE_IMAGE_EXTRA_INSTALL}"

IMAGE_LINGUAS = " "

LICENSE = "MIT"

inherit core-image
inherit extrausers


IMAGE_ROOTFS_SIZE ?= "200"
IMAGE_ROOTFS_EXTRA_SPACE:append = "${@bb.utils.contains("DISTRO_FEATURES", "systemd", " + 4096", "", d)}"

VARIABLE = "Layer base (custom1)"
# EXTRA_USERS_PARAMS = "\
#     useradd -P 'password' user_name; \
# "