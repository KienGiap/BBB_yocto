### 1. Concept shared memory
- Shared memory creates a *USER SPACE* memory (Message queue/Socket buffer created *KERNEL SPACE*)
- It create a file in ```/dev/shm/``` folder
- User have to implement their own synchronization method to avoid **race condition**.

![sharemem](evidence/ex10_concept.png)
### 2. API() function 
- ```int shm_open(name, oflag, mode)```	Create or open a shared memory object, returns an fd
- ```int ftruncate(fd, size)```	Set the object's size (a new object is 0 bytes)
- ```void * mmap(addr, len, prot, flags, fd, off)```	Map it into the process, using MAP_SHARED
- ```int munmap(addr, len)```	Unmap it
- ```close(fd)```	Close the fd (the mapping stays valid)
- ```int shm_unlink(name)```	Remove the name; memory is freed once all users unmap and close
- ```int snprintf(char *str, size_t size, const char *format, ...)``` create custom string, ex: ```snprintf(shm->data, sizeof(shm->data), "hello from writer");```

### 3. Enable tmpfs in linux kernel
This two options is linux menuconfig, can be enabled by yocto config file

```ini
CONFIG_SHMEM=y
CONFIG_TMPFS=y
```

