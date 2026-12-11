#ifndef LOGGERMAN_H
#define LOGGERMAN_H

/*A type storing metadata for the logger*/
typedef struct {
    char *name;
    char *path;
    char *format;
    FILE *_logfile;
} LOGGER;

/*Simple ENUM to allow easy log level decloration*/
enum LogLevel {INFO, DEBUG, WARNING, ERROR, PERROR};

/*Initializer for the logging file and validate that all variables are true and set _logfile to the new file*/
int log_initializer(LOGGER *logtype);

/*Adds a new log entry into the logfile*/
int append_logger(LOGGER logtype,const enum LogLevel log_level, const char *msg, ...);

/*Close the file and remove the _logfile value by turning it to NULL*/
int log_close(LOGGER *logtype);
#endif