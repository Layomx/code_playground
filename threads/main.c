#include <stdio.h>  
#include <stdlib.h>
#include <pthread.h> // On Linux, programs that use the Pthreads API should be compiled using cc -pthread.

void* foo(void* arg) {
    printf("Created a new thread");
    return NULL;
}

int main(void) 
{
    // thread identification
    pthread_t thread;

    // thread creation
    pthread_create(&thread, NULL, foo, NULL);
    return 0;
}
