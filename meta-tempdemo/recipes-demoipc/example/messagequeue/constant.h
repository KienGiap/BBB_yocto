#ifndef DRIVER_API_H
#define DRIVER_API_H

#ifdef __cplusplus
extern "C" {
#endif



#include <string.h>
#include <stdio.h>
#include <mqueue.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>


#define QUEUE_SIZE 128
#define MQ_NAME "/message_mq"



#ifdef __cplusplus
}
#endif

#endif /* DRIVER_API_H */
