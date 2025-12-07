#include "types.h"
#include "stat.h"
#include "user.h"

void spin(int pid) {
    int i;
    volatile int x = 0;
    for (i = 0; i < 1000000000; i++) {
        x = x + 1;
    } 
    exit();
}

int main(int argc, char *argv[]) {
    int i;
    int pid;
    int n_procs = 10;

    printf(1, "--- Starting Load Balancer Test ---\n");
    printf(1, "Creating %d CPU-bound processes on E-Core (default)...\n", n_procs);

    for(i = 0; i < n_procs; i++){
        pid = fork();
        if(pid == 0){

            spin(getpid());
        }
    }

    for(i = 0; i < n_procs; i++){
        wait();
    }

    printf(1, "--- Load Balancer Test Finished ---\n");
    exit();
}