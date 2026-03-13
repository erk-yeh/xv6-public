/***
    Eric Yeh NUID: 001413993

    This program allows for testing of the ps system call in the shell 
    It will create two additional child processes to display as well. One will be runable or sleeping, the other wil be a zombie

    Will print out the list of processes in the process table with their PID, name, state, and parent PID. 
    
    ex. ps 
*/

#include "types.h" 
#include "user.h" 

int main(int argc, char *argv[])
{   
    int pid1, pid2; 

    // Create child process 1
    pid1 = fork(); 
    // Check if fork failed  
    if(pid1 < 0) {
        printf(1, "Fork failed\n");
        exit();
    } 
    // Cause child process 1 to sleep for a bit. Possible to be shown as sleep or runable 
    else if(pid1 == 0) {
        // Child process: sleep for a while and then exit
        sleep(20);
        exit();
    } 
    // Create child process 2
    pid2 = fork(); 
    // Check if fork failed  
    if(pid2 < 0) {
        printf(1, "Fork2 Failed\n"); 
        exit(); 
    }
    // Exit immediately, should show as zombie
    else if(pid2 == 0) {
        // Another child process, exit immediately 
        exit();
    } 

    // Parent process code 
    // Sleep for a bit to allow for child process 2 to exit and become a zombie 
    sleep(10); 
    ps(); 
    wait(); 
    exit();
}