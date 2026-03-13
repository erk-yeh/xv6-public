/***
    Eric Yeh NUID: 001413993

    This program allows for testing the new priority scheduling policy in the shell. 
    scheduler() in proc.c has been modified to prioritize running processes with odd PID's over even PID's. It will
    only run even PID's once there are no odd's in the process table. 

    The program first forks 6 children processes, each which will run a loop to simulate work. Odd PID children will sleep for a bit to 
    ensure even PID's are scheduled to run first, but not finish before the odd PID's start running. 
    
    The parent process will then wait for all of the child processes to finish before printing out the order in which they finished. 
    
    ex. testscheduler 
*/

#include "types.h" 
#include "user.h" 

#define NUM_CHILDS 6

// Long loop to simulate work being done by the processes. 
void loop(void) {
    for(volatile int i = 0; i < 500000000; i++){} 
}

int main(int argc, char *argv[])
{   
    int pid; 

    // Create 10 child processes
    for(int i = 0; i < NUM_CHILDS; i++) {

        // Fork 
        pid = fork();
        // Check for failed fork  
        if(pid < 0) {
            printf(1, "Fork failed\n");
            exit();
        } 
        // Child process 
        else if(pid == 0) {
            // Check if PID is odd. If odd, sleep for a bit to allow even PID's to run first 
            int child_id = getpid(); 
            if(child_id % 2 == 1){
                sleep(10); 
            }
            // Print out child # and PID # before beginning loop 
            printf(1, "Child %d created with PID %d\n", i, child_id); 
            loop();
            // Print out finished statement before exiting 
            printf(1, "Child %d with PID %d exiting\n", i, child_id);
            exit();
        } 

    } 

    // Parent Process, wait for all child processes to finish 
    // Store finished PID's in array when they finish  
    int finished_PID[NUM_CHILDS]; 
    for(int i = 0; i < NUM_CHILDS; i++) {
       finished_PID[i] = wait(); 
    } 
    // Print out PID's in order of completion. 
    for(int i = 0; i < NUM_CHILDS; i++){    
            printf(1,"PID %d finished: %s\n", finished_PID[i], (finished_PID[i] % 2 == 1) ? "Odd" : "Even");
    }
    exit();
}