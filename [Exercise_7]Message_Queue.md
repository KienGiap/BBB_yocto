# Exercise 7: POSIX Message Queues

This exercise runs a producer and consumer on the BeagleBone Black. The
producer sends text messages to the POSIX message queue `/message_mq`; the
consumer receives and prints them.

## 1. POSIX message-queue API

- `mq_open()` opens a named queue, or creates it with `O_CREAT`. It returns a
  queue descriptor; on failure it returns `-1` and sets `errno`.
- `mq_send()` places a message in the queue. With `O_NONBLOCK`, sending to a
  full queue fails with `errno == EAGAIN`.
- `mq_receive()` removes a message and returns the number of bytes received.
  With `O_NONBLOCK`, an empty queue fails with `errno == EAGAIN`.
- `mq_close()` closes a process's descriptor; it does not remove the queue.
- `mq_unlink()` removes the queue's name. Queues can remain after a process
  exits if they are not unlinked. In this example, calls after an infinite
  loop are not reached.

The queue settings in
[`constant.h`](./meta-tempdemo/recipes-demoipc/example/messagequeue/constant.h)
and the two programs use `QUEUE_SIZE` 128 and a maximum message size of 128
bytes.

## 2. Configure message-queue limits with `99-user.conf`

Linux limits the number and size of messages that a queue may hold. Configure
limits at least as large as the values requested by the application. For this
example, `fs.mqueue.msg_max` must be at least 128, and `msgsize_max` must be at
least 128 bytes.

The config file is
[`meta-custom1/recipes-extended/procps/procps/99-user.conf`](./meta-custom1/recipes-extended/procps/procps/99-user.conf):

```conf
fs.mqueue.msg_max = 128
fs.mqueue.msgsize_max = 65536
fs.mqueue.queues_max = 1024
```

The
[`procps_%.bbappend`](./meta-custom1/recipes-extended/procps/procps_%.bbappend)
adds the file to the `procps` recipe and installs it under
`${sysconfdir}/sysctl.d`:

```bitbake
SRC_URI += "file://99-user.conf"

do_install:append() {
    install -d ${D}${sysconfdir}/sysctl.d
    install -m 0644 ${WORKDIR}/99-user.conf \
        ${D}${sysconfdir}/sysctl.d/99-user.conf
}
```

`${D}` is the recipe's staging root, while `${sysconfdir}` is `/etc` for this
target. The installed file therefore appears in the image at
`/etc/sysctl.d/99-user.conf`. At boot, `systemd-sysctl` reads sysctl
configuration there and applies the settings to the kernel's `/proc/sys`
values.

To include the config in the image, build and deploy the image as usual:

```sh
cd ~/Desktop/Yocto
source poky/oe-init-build-env build-bbb
bitbake custom-image
```

After booting the updated image, verify and apply the settings on the board:

```sh
cat /etc/sysctl.d/99-user.conf
sysctl --system
sysctl fs.mqueue.msg_max fs.mqueue.msgsize_max fs.mqueue.queues_max
```

`sysctl --system` applies the config immediately; `systemd-sysctl` applies it
automatically during boot.

## 3. Reload and restart the services

To view application output with `journalctl`, set these options in both
[`producer.service`](./meta-tempdemo/recipes-demoipc/example/messagequeue/producer.service)
and
[`consumer.service`](./meta-tempdemo/recipes-demoipc/example/messagequeue/consumer.service):

```ini
StandardOutput=journal
StandardError=journal
```

When output is sent to the journal, `TTYPath` is not used. If the services
instead use `StandardOutput=tty` and `TTYPath=/dev/ttyS0`, their application
output goes to that UART and will not appear in the journal.

On the board, reload systemd's unit definitions and restart the services:

```sh
systemctl daemon-reload
systemctl restart producer consumer
journalctl -f -u producer -u consumer
```

`daemon-reload` rereads service-unit files; it does not apply sysctl settings.
The restart runs the programs with the reloaded service configuration, and
`journalctl -f` follows new log entries from both services.