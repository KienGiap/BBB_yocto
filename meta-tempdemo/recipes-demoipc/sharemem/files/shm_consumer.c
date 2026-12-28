
#include "shm_struct.h"
#include <sys/stat.h>

int main()
{
    printf("This is a consumer program\n");
    int fd = shm_open(SHM_FILE, O_RDONLY, 0);
    if (fd == -1) {
        perror("shm_open consumer failed");
        return 1;
    }

    struct stat shm_status;
    if (fstat(fd, &shm_status) == -1) {
        perror("fstat consumer failed");
        close(fd);
        return 1;
    }

    if (shm_status.st_size < (off_t)sizeof(T_ShareMem)) {
        fprintf(stderr, "shared memory object is smaller than T_ShareMem; run the producer first\n");
        close(fd);
        return 1;
    }

    T_ShareMem *shm_ptr = mmap(NULL, sizeof(T_ShareMem), PROT_READ, MAP_SHARED, fd, 0);
    if (shm_ptr == MAP_FAILED) {
        close(fd);
        perror("mmap consumer failed");
        return 1;
    }

    if (shm_ptr->length > sizeof(shm_ptr->value)) {
        fprintf(stderr, "shared memory payload length exceeds its buffer\n");
        munmap(shm_ptr, sizeof(T_ShareMem));
        close(fd);
        return 1;
    }

    printf("type: 0x%02x\nlength: %u\nvalues:", (unsigned)shm_ptr->type,
           (unsigned)shm_ptr->length);
    for (size_t i = 0; i < shm_ptr->length; i++) {
        printf(" %02x", (unsigned)shm_ptr->value[i]);
    }
    putchar('\n');

    munmap(shm_ptr, sizeof(T_ShareMem));
    close(fd);
    return 0;
}