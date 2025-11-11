typedef unsigned int  uint;
typedef unsigned long uint64;
typedef long int64;
struct stat;
struct rtcdate;
struct pstat; //hw3 getprocs

// system calls
int fork(void);
int exit(int) __attribute__((noreturn));
int wait(int*);
int pipe(int*);
int write(int, const void*, int);
int read(int, void*, int);
int close(int);
int kill(int);
int exec(char*, char**);
int open(const char*, int);
int mknod(const char*, short, short);
int unlink(const char*);
int fstat(int fd, struct stat*);
int link(const char*, const char*);
int mkdir(const char*);
int chdir(const char*);
int dup(int);
int getpid(void);

int sleep(int);
int uptime(void);
int getprocs(struct pstat*); //hw3 getprocs
int  getpriority(void); // hw3 getpriority
int  setpriority(int); // hw3 setpriority
uint64 freepmem(void); //hw4 freepmem

// ulib.c
int stat(const char*, struct stat*);
char* strcpy(char*, const char*);
void *memmove(void*, const void*, int);
char* strchr(const char*, char c);
int strcmp(const char*, const char*);
void fprintf(int, const char*, ...);
void printf(const char*, ...);
char* gets(char*, int max);
uint strlen(const char*);
void* memset(void*, int, uint);
char* sbrk(int64 n);
void* malloc(uint64 n);
void free(void*);
int atoi(const char*);
int memcmp(const void *, const void *, uint);
void *memcpy(void *, const void *, uint);
