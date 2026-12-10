#ifndef LOGGERMAN_H
#define LOGGERMAN_H

/*A type storing metadata for the logger*/
typedef struct {
    char *name;
    char *path;
    FILE *_logfile;
} LOGGER;

int log_initializer(LOGGER logtype);

#endif