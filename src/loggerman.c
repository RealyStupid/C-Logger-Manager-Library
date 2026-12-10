/*
    A somewhat complex logging library!
    made by RealyStupid
    
    what is can do:
        a custom struct that holds data for the logger:
            a name
            a path
            some kind of format specified for custom displayment
            
            some optional perams too:
                some rotation type
                the time it should rotate
                backlogging count too

                finally a bool to ask if the user wants the logging manager to number each line

        a custom logging file initializer that sets up everything for it
        a log appender
        a hidden function that runs on every log appender that checks the time 
        and handles rotations, backlogging, and many others
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

typedef struct
{
    char *name;
    char *path;
    FILE *_logfile;
} LOGGER;

/*Initializer for the logging file and validate that all variables are true and set _logfile to the new file*/
int _validator(LOGGER logtype){
    if(!logtype.name || !logtype.path)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}

int log_initializer(LOGGER *logtype){
    if (_validator(*logtype) == EXIT_FAILURE)
    {
        perror("A validation error fault");
        return EXIT_FAILURE;
    }
    
    logtype->_logfile = fopen(logtype->path, "a");

    return EXIT_SUCCESS;
}

/*Adds a new log entry into the logfile*/
int append_logger(LOGGER logtype, char *msg, ...){
    if (!&logtype || !msg)
    {
        fprintf(stderr, "required fields not filled\n");
        return EXIT_FAILURE;
    }
    va_list args;

    va_start(args, msg);

    int written = vfprintf(logtype._logfile, msg, args);

    va_end(args);

    if (written < 0) {
        return EXIT_FAILURE;
    }

    if (fputc('\n', logtype._logfile) == EOF) {
        return EXIT_FAILURE;
    }

    if (fflush(logtype._logfile) != 0) {
        return EXIT_FAILURE;
    }

    return written + 1; // Includes the trailing newline
}


int log_close(LOGGER *logtype){

}