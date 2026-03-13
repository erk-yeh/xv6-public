/***
    Eric Yeh NUID: 001413993

    This program allows for testing the date system call in the shell 
    It will print out the current date and time in EST (UTC-5). It will perform the necessary conversion 
    For the sake of simplicity, the conversion only occurs to the month and day, assuming it is not the 1st of the month. 
    
    ex. input: a b | c | d
*/

#include "types.h" 
#include "user.h"
#include "date.h"


int main(int argc, char *argv[])
{   
     
    //Create the struct for storing the date and time
    struct rtcdate d;
    // Call the date system call to fill the struct 
    date(&d);

    // Convert date/time from UTC to EST (UTC-5) 
    // I only convert the hour and day as it is not the 1st of the month for now. 
    if(d.hour < 5) {
        // Rolls back to the previous day if the hour is less than 5 (i.e. 12am-4am UTC) 
        d.hour += (24 - 5 + 1); 
        d.day -= 1;
    } else {
        // Simply subtracts 5 hours if hour is greater than or equal to 5 (i.e. 5am-11pm UTC)
        d.hour -= 5;
    }

    // Print out date and time to terminal (file descriptor 1) 
    printf(1, "%d/%d/%d %d:%d:%d\n", d.year, d.month, d.day, d.hour, d.minute, d.second);
    exit();

}
