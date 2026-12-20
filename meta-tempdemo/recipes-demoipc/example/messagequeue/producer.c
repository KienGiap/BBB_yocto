
#include "constant.h"


int main() {

	mqd_t mqueue;
	struct mq_attr attr;
	attr.mq_flags = 0;
	attr.mq_maxmsg = QUEUE_SIZE;
	attr.mq_msgsize = 128;
	attr.mq_curmsgs = 0; //current number of messages in the queue

	if ((mqueue = mq_open(MQ_NAME, O_WRONLY | O_CREAT | O_NONBLOCK , 0644, &attr)) == -1)  {
		perror("mq_open");
		return -1;
	}

	uint8_t message_count[100];
	uint8_t cnt = 0;
	while(1) {
		snprintf((char*)message_count, sizeof(message_count), "Message %d", cnt);
		if (mq_send(mqueue, (const char*)&message_count, sizeof(message_count), 0) == -1) {
			perror("mq_send failed");
			return -1;
		}
		printf("Sent message: %s\n", message_count);
		cnt++;
		fflush(stdout);
		usleep(1000000); // Sleep for 1000 milliseconds
	}

	mq_close(mqueue);
	mq_unlink(MQ_NAME);
	return 0;
}
