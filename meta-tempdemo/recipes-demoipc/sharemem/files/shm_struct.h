#ifndef DRIVER_API_H
#define DRIVER_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>

// #define SHARE_MEM_SIZE sizeof(T_ShareMem)
#define SHM_FILE "/shm_demo"

typedef struct {
    uint8_t type;
    uint16_t length;
    uint8_t value[1024];
} T_ShareMem;


#ifdef __cplusplus
}
#endif

#endif /* DRIVER_API_H */
