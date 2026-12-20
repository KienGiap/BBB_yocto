
#include "constant.h"
#include <fcntl.h>           /* For O_* constants */
#include <sys/stat.h> 

mqd_t mqueue;

static uint8_t q_buff[128];

int main ()
{
	struct mq_attr attr;
	attr.mq_flags = 0;
	attr.mq_maxmsg = QUEUE_SIZE;
	attr.mq_msgsize = 128;
	attr.mq_curmsgs = 0; //current number of messages in the queue
	
	mqueue = mq_open(MQ_NAME, O_RDONLY | O_CREAT | O_NONBLOCK , 0644, &attr);
	if (mqueue  == -1)  {
		perror("mq_open");
		return -1;
	}

	while(1) {
		int q_size = mq_receive(mqueue, (char*)q_buff, sizeof(q_buff), NULL);
		if ( q_size > 0 ) {
			printf("Received message: %s\n", q_buff);
			fflush(stdout);
		} else if ( q_size == -1 ) {
			if (errno == EAGAIN) {
				printf("No message available in the queue\n");
			} else {
				perror("mq_received failed");
				return -1;
			}
		}

		usleep(1000000);
	}

	mq_close(mqueue);
	mq_unlink(MQ_NAME);
	return 0;
}
