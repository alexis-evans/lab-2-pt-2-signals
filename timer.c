/* timer.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h> 

// Global variables to track state
volatile int alarm_count = 0;
volatile sig_atomic_t signal_received = 0; // Flag to exit the main busy-wait loop
time_t start_time;

// Handler for SIGALRM (periodic actions and time tracking)
void alarm_handler(int signum)
{
  if (signum == SIGALRM) {
    printf("Hello World!\n"); // Added back from signal2.c
    
    alarm_count++; // Increment the second counter
    // printf("Time elapsed: %d seconds\n", alarm_count); // Removed the print here for cleaner output

    // RE-REGISTER AND RE-ARM: Essential for the loop to continue
    signal(SIGALRM, alarm_handler); 
    alarm(1);
    
    // Set the flag to allow main() to print the second message
    signal_received = 1;
  }
}

// Handler for SIGINT (Ctrl-C termination and reporting)
void termination_handler(int signum)
{
  if (signum == SIGINT) {
    // Calculate and report total execution time
    time_t end_time = time(NULL);
    double total_time = difftime(end_time, start_time);
    
    printf("\n--- Program Termination ---\n");
    printf("SIGINT (Ctrl-C) received.\n");
    printf("Total Alarms delivered: %d\n", alarm_count);
    printf("Total Execution Time: %.0f seconds\n", total_time); 
    printf("---------------------------\n");
    
    exit(0);
  }
}

int main(int argc, char * argv[])
{
  (void)argc; 
  (void)argv;

  // 1. Record the start time
  start_time = time(NULL);
  
  // 2. Register handlers
  // Handler for SIGALRM (periodic actions)
  signal(SIGALRM, alarm_handler);
  // Handler for SIGINT (Ctrl-C termination)
  signal(SIGINT, termination_handler); 
  
  // 3. Schedule the first SIGALRM for 1 second
  alarm(1); 

  printf("Timer started. Press CTRL-C to exit and view execution time.\n");
  
  // Indefinite loop: The core logic now mimics signal2.c
  while(1) {
    // Busy wait until the alarm_handler sets the flag
    while(!signal_received);
    
    // Reset the flag immediately to prepare for the next alarm
    signal_received = 0; 
    
    // Print the message from main()
    printf("Turing was right!\n"); 
  }
  
  return 0; // Never reached
}