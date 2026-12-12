#include <stdio.h>
#include <unistd.h>
#include <sys/utsname.h>

int main(void)
{
    struct utsname u;
    uname(&u);
    printf("HELLO FROM QNX: hello-world is running\n");
    printf("HELLO FROM QNX: sysname=%s release=%s version=%s machine=%s pid=%d\n",
           u.sysname, u.release, u.version, u.machine, getpid());
    fflush(stdout);
    return 0;
}
