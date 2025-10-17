#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <signal.h>
#include <time.h>

struct timespec start;

void timer_handler(int signum)
{
     struct timespec current_time;
     clock_gettime(CLOCK_MONOTONIC, &current_time);

     double elapsed = (current_time.tv_sec - start.tv_sec) + (current_time.tv_nsec - start.tv_nsec) / 1e9;
     printf("\n[%.3f s] Timer triggered! Doing task: print first 20 natural numbers...\n", elapsed);
     for (int i = 1; i <= 20; i++)
     {
          printf("%d ", i);
     }
     printf("\n");
}
int main()
{
     struct sigaction sa;

     sa.sa_handler = timer_handler;
     sa.sa_flags = 0;
     sigemptyset(&sa.sa_mask);

     sigaction(SIGALRM, &sa, NULL);

     struct itimerval timer;
     timer.it_value.tv_sec = 2;
     timer.it_value.tv_usec = 0;
     timer.it_interval.tv_sec = 3;
     timer.it_interval.tv_usec = 0;

     
     clock_gettime(CLOCK_MONOTONIC, &start);
     
     setitimer(ITIMER_REAL, &timer, NULL);

     printf("Scheduler started. First task in 2 seconds, then every 3 seconds.\n");

     while (1)
     {
          pause();
     }

     return 0;
}