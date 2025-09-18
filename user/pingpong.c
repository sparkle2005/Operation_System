#include "kernel/types.h"
#include "user/user.h"

int main() {
    int c2f[2];
    int f2c[2];
    
    pipe(c2f);
    pipe(f2c);
    
    int parent_pid = getpid();  // 保存父进程ID
    
    int pid = fork();
    
    if (pid == 0) {
        // 子进程
        close(f2c[1]);
        close(c2f[0]);
        
        char buf[1];
        read(f2c[0], buf, 1);
        close(f2c[0]);
        
        int child_pid = getpid();
        printf("%d: received ping from pid %d\n", child_pid, parent_pid);
        
        write(c2f[1], buf, 1);
        close(c2f[1]);
        
        exit(0);
    } else {
        // 父进程
        close(f2c[0]);
        close(c2f[1]);
        
        char buf[1] = {'a'};
        write(f2c[1], buf, 1);
        close(f2c[1]);
        
        read(c2f[0], buf, 1);
        close(c2f[0]);
        
        printf("%d: received pong from pid %d\n", parent_pid, pid);
        
        exit(0);
    }
}