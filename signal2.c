/* signal2.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Global flag to indicate the signal has been received
volatile sig_atomic_t signal_received = 0;

void handler(int signum)
{
  // Signal handler for SIGALRM
  if (signum == SIGALRM) {
    printf("Hello World!\n");
    // Re-arm the alarm for the next cycle
    alarm(5); 
    // Set the flag to allow main() to proceed
    signal_received = 1; 
  }
}

int main(int argc, char * argv[])
{
  // Register handler to handle SIGALRM
  signal(SIGALRM, handler); 
  
  // Schedule the first SIGALRM for 5 seconds
  alarm(5); 

  printf("Starting infinite signal loop...\n");
  
  // Loop indefinitely
  while(1) {
    // Busy wait until the signal is delivered (signal_received = 1)
    while(!signal_received); 
    
    // Reset the flag immediately to prepare for the next alarm
    signal_received = 0; 
    
    // Print the message from main()
    printf("Turing was right!\n"); 
  }
  
  return 0; // Never reached
}