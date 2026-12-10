#include <stdio.h>
#include <stdlib.h>
#include "../src/loggerman.h"

int main(void){
    /*
        Welcome to the demo file for this logger manager!
        This file basically is used to showcase everything this library can do!
    */

    LOGGER log = {.name="app", .path="log/logfile.log", .format="[//level] log from [//name]: //msg"};

    printf("Logger name: %s\n", log.name);
    printf("Logger path: %s\n", log.path);

    printf("Begining the logging, from now on everything will be put inside it\n");

    // we initialize the logger
    if(log_initializer(&log)){
        perror("log initialization failed");
        return EXIT_FAILURE;
    }

    append_logger(log, "INFO", "A basic message sent to the logfile");

    for (size_t i = 0; i < 20; i++)
    {
        append_logger(log, "INFO", "The value of 'i' is %lu", i);
    }
    

    log_close(&log);
}
