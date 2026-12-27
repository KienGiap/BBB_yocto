### 1. Set up guide
 There is an example from ```PATH/poky/meta-skeleton/recipes-kernel``` see *hello-mod* folder

1. Copy that folder to ```meta-custom/recipes-kernel/```
```
meta-custom1/
└── recipes-kernel/
    └── hello-mod/
        ├── hello-kernel.bb
        └── files/
            ├── Makefile
            ├── hello.c
            └── COPYING
```
- Makefile: how source files are built
- SRC files: kernel code

2. Add Kernel module to local.conf by: ```IMAGE_INSTALL:append += "hello-kernel"```

3. Auto load kernel module at boot： ```KERNEL_MODULE_AUTOLOAD += " hello"```

### 2. Debug

- ```dmesg``` : printk() function

### 3. References

