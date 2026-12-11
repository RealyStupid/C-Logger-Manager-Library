#include <stdio.h>
#include <stdlib.h>
#include "../include/loggerman.h"

int main(void){
    /*
        Welcome to the demo file for this logger manager!
        This file basically is used to showcase everything this library can do!
    */

    // this is how you would initialize the logger
    // the `format=...` is a string a custom way to setup each message in your logs
    // Available format options:
    //      `//level` To display the log level
    //      `//name`  To display the name variable
    //      `//msg`   To display the actual message you want sent to the logfile (after formating)
    LOGGER log = {.name="app", .path="log/logfile.log", .format="[//level] log from [//name]: //msg"};

    printf("Logger name: %s\n", log.name);
    printf("Logger path: %s\n", log.path);

    printf("Begining the logging, from now on everything will be put inside the logfile: %s\n", log.path);

    // we initialize the logger
    if(log_initializer(&log)){
        perror("log initialization failed");
        return EXIT_FAILURE;
    }

    // this is how we append to the logger, note that `INFO` is an ENUM
    append_logger(log, INFO, "A basic message sent to the logfile");

    append_logger(log, INFO, "----------------------------------------------------------------------");
    for (size_t i = 0; i < 10; i++)
    {
        append_logger(log, INFO, "The value of 'i' is %lu", i);
    }
    append_logger(log, INFO, "----------------------------------------------------------------------");

    append_logger(log, INFO, "Of course we can do more then just a basic 'info' log");
    append_logger(log, WARNING, "   Im warning you man don't try to debug nothing");
    append_logger(log, DEBUG, "     Man no mater what i try i just cant get this debuged");
    append_logger(log, ERROR, "     Atempting to debug aint working :<");

    append_logger(log, INFO, "----------------------------------------------------------------------");

    append_logger(log, INFO, "BUT WAIT!! we can also catch `errno` too!");

    FILE *f = fopen("file_that_does_not_exist.txt", "r");
    if (!f)
    {
        append_logger(log, PERROR, "Could not open %s", "file_that_does_not_exist.txt");
    } else {
        fclose(f);
    }
    

    log_close(&log);
}
