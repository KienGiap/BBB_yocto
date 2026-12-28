
#include "shm_struct.h"
#ifdef __APPLE__
#include <sys/stat.h>
#endif

T_ShareMem *shm_ptr = NULL;

int main()
{
    printf("This is a producer program\n");
    // Open and create shared memory object
    int fd = shm_open(SHM_FILE, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("shm_open producer failed");
        return 1;
    }


#ifdef __APPLE__
    struct stat shm_status;
    if (fstat(fd, &shm_status) == -1) {
        perror("fstat producer failed");
        close(fd);
        return 1;
    }

    // macOS reports shared-memory sizes rounded up to a page.
    if (shm_status.st_size < (off_t)sizeof(T_ShareMem) &&
        ftruncate(fd, (off_t)sizeof(T_ShareMem)) == -1) {
        perror("ftruncate producer failed");
        close(fd);
        return 1;
    }
#else
    if (ftruncate(fd, (off_t)sizeof(T_ShareMem)) == -1) {
        perror("ftruncate producer failed");
        close(fd);
        return 1;
    }
#endif

    T_ShareMem *shm_ptr = mmap(NULL, sizeof(T_ShareMem), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    // MAP_SHARED: Share this mapping with all other processes that map this object.
    if (shm_ptr == MAP_FAILED) {
        close(fd);
        perror("mmap producer failed");
        return 1;
    }

    // dummy data
    shm_ptr->type = 0xAC;
    shm_ptr->length = 0x10;
    shm_ptr->value[0] = 0x02;
    shm_ptr->value[1] = 0x03;
    shm_ptr->value[2] = 0x04;
    shm_ptr->value[3] = 0x05;
    shm_ptr->value[4] = 0x06;
    shm_ptr->value[5] = 0x07;
    shm_ptr->value[6] = 0x08;
    shm_ptr->value[7] = 0x01;
    shm_ptr->value[8] = 0x09;

    return 0;
}