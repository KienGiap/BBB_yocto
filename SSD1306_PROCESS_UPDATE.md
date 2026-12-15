# Replace the SSD1306 process

These steps build the recipe and copy only the executable to the BeagleBone.
They do not rebuild or flash the full image.

## Sequence

```text
+----------------------------+       +---------------------------+
| Linux host                 |       | VM (separate network)     |
| Set interface IP: .2       |       | Set interface IP: .1      |
+-------------+--------------+       +---------------------------+
              |
              v
     bitbake ssd1306display
              |
              v
     $WORKDIR/image/usr/bin/
           main_ssd1306
              |
          scp to BBB
              v
       BBB: /tmp/main_ssd1306
              |
          ssh + install
              v
       BBB: /usr/bin/main_ssd1306
              |
      systemctl restart
              v
        New process running
```

## 1. Configure the network

On the Linux host:
- enxdea05cf2e65c is the device name, token by ```ip link```

```sh
sudo ip link set enxdea05cf2e65c up
sudo ip addr add 192.168.7.2/24 dev enxdea05cf2e65c
```

In the BBB:

```sh
sudo ip link set usb0 up
sudo ip addr add 192.168.7.1/24 dev usb0
```


The host uses `192.168.7.2` to reach the BeagleBone at `192.168.7.1`.
The BBB's `192.168.7.1` address is on its separate network.

## 2. Build the recipe

From the Yocto project directory:

```sh
cd ~/Desktop/Yocto/poky
source oe-init-build-env ~/Desktop/Yocto/build-bbb
bitbake ssd1306display
```

`bitbake ssd1306display` builds the display recipe. It reuses existing build
outputs where possible; it does not flash the board.

## 3. Get the recipe work directory

Run this in the same build environment:

```sh
WORKDIR="$(bitbake -e ssd1306display | sed -n 's/^WORKDIR="\([^"]*\)"/\1/p')"
echo "$WORKDIR"
```

`WORKDIR` is BitBake's directory for this recipe. The installed executable is
at `$WORKDIR/image/usr/bin/main_ssd1306`.

## 4. Copy the executable and restart the service

Run these commands from the Linux host. `scp` copies the binary to the board;
`install` replaces the installed executable with executable permissions.
Restarting the service makes it run the new binary.

```sh
scp "$WORKDIR/image/usr/bin/main_ssd1306" root@192.168.7.1:/tmp/main_ssd1306
ssh root@192.168.7.1 \
  'install -m 0755 /tmp/main_ssd1306 /usr/bin/main_ssd1306 &&
   systemctl restart display_oled.service'
```
***Note: 

same action: 
```
ps -aux | grep main_ssd1306

kill <pid>

./usr/bin/main_ssd1306
```
