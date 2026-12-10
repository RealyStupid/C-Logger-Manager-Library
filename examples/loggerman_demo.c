#include <stdio.h>
#include "../src/loggerman.h"

int main(void){
    /*
        Welcome to the demo file for this logger manager!
        This file basically is used to showcase everything this library can do!
    */

    LOGGER log = {.name="app", .path="log/logfile.log"};

    printf("Logger name: %s\n", log.name);
    printf("Logger path: %s\n", log.path);
}
