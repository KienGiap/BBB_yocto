SUMMARY = "Append custom-image"

VARIABLE ?= "layer append 1"

# modify rootfs size for custom-image recipe
IMAGE_OVERHEAD_FACTOR ?= "1.0"
IMAGE_ROOTFS_SIZE ?= "204800"
IMAGE_ROOTFS_MAXSIZE = "1048576"

#add packages to custom-image recipe
IMAGE_INSTALL:append = " iproute2 \
						iputils \
						vim \
						bash \
						tar \
						xz \
						procps \
						coreutils \
						curl \
						libgcc \
						libstdc++ \
						libatomic \
						tree \
"
# SSH USB packages
IMAGE_INSTALL:append = " python3 "

# I2C packages
IMAGE_INSTALL:append = " i2c-tools \
						nano \
						packagegroup-core-buildessential \
"
#
IMAGE_FEATURES:append = " ssh-server-dropbear \
						debug-tweaks \
						"
IMAGE_INSTALL:append = " kernel-module-g-ether \
                         kernel-module-usb-f-ecm \
                         kernel-module-usb-f-ecm-subset \
"
IMAGE_INSTALL:append = " uart1-setup usb0-network "
