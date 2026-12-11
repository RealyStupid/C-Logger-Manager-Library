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
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/stat.h>

typedef struct
{
    char *name;
    char *path;
    char *format;
    FILE *_logfile;
} LOGGER;

enum LogLevel {INFO, DEBUG, WARNING, ERROR, PERROR};

/*Initializer for the logging file and validate that all variables are true and set _logfile to the new file*/
int _validator(LOGGER logtype){
    if(!logtype.name || !logtype.path)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}

static int _ensure_parent_dirs(const char *filepath) {
    if (!filepath || filepath[0] == '\0') {
        return -1;
    }

    char *copy = strdup(filepath);
    if (!copy) {
        return -1;
    }

    /* Walk from index 1 so a leading '/' isn't treated as an empty dir name */
    for (char *p = copy + 1; *p != '\0'; ++p) {
        if (*p == '/') {
            *p = '\0';

            if (mkdir(copy, 0755) != 0) {
                if (errno != EEXIST) {
                    free(copy);
                    return -1;
                }
                /* Exists: make sure it's actually a directory, not a regular file */
                struct stat st;
                if (stat(copy, &st) != 0 || !S_ISDIR(st.st_mode)) {
                    free(copy);
                    return -1;
                }
            }

            *p = '/';
        }
    }

    free(copy);
    return 0;
}

int log_initializer(LOGGER *logtype) {
    if (!logtype || _validator(*logtype) == EXIT_FAILURE) {
        fprintf(stderr, "A validation error fault\n");
        return EXIT_FAILURE;
    }

    if (_ensure_parent_dirs(logtype->path) != 0) {
        perror("Failed to create log directory");
        return EXIT_FAILURE;
    }

    logtype->_logfile = fopen(logtype->path, "a");
    if (!logtype->_logfile) {
        perror("Failed to open log file");
        return EXIT_FAILURE;
    }

    if (!logtype->format)
        logtype->format = "[//level] [//name]: //msg";

    return EXIT_SUCCESS;
}

static char *_format_user_msg(const char *msg, va_list args) {
    va_list copy;
    va_copy(copy, args);
    int needed = vsnprintf(NULL, 0, msg, copy);
    va_end(copy);

    if (needed < 0) {
        return NULL;
    }

    char *buf = malloc((size_t)needed + 1);
    if (!buf) {
        return NULL;
    }

    vsnprintf(buf, (size_t)needed + 1, msg, args);
    return buf;
}

static char *_apply_log_format(const char *fmt, const char *name, const char *user_msg, const char *log_level) {
    const char *safe_name = name ? name : "";
    const char *safe_msg  = user_msg ? user_msg : "";
    const char *safe_level = log_level ? log_level : "INFO";

    size_t cap = strlen(fmt) + strlen(safe_name) + strlen(safe_msg) + strlen(safe_level) + 1;
    
    char *out = malloc(cap);
    if (!out) {
        return NULL;
    }

    size_t pos = 0;
    const char *p = fmt;

    // main loop to apply the custom formatting
    while (*p != '\0') {
        if (strncmp(p, "//name", 6) == 0) {
            size_t len = strlen(safe_name);
            memcpy(out + pos, safe_name, len);
            pos += len;
            p += 6;
        } 
        else if (strncmp(p, "//msg", 5) == 0) {
            size_t len = strlen(safe_msg);
            memcpy(out + pos, safe_msg, len);
            pos += len;
            p += 5;
        } 
        else if (strncmp(p, "//level", 7) == 0) {
            size_t len = strlen(safe_level);
            memcpy(out + pos, safe_level, len);
            pos += len;
            p += 7;
        }
        
        else {
            out[pos++] = *p++;
        }
    }

    out[pos] = '\0';
    return out;
}

char *_solve_log_level(enum LogLevel log_level){
    switch (log_level)
    {
        case INFO:    return "INFO";
        case DEBUG:   return "DEBUG";
        case WARNING: return "WARNING";
        case ERROR:   return "ERROR";
        case PERROR:  return "ERROR";
        default:      return "UNKNOWN";
    }
}

// perror handling
static char *_attach_errno_msg(const char *user_msg, int err_num){
    const char *err_str = strerror(err_num);

    if (!err_str)
    {
        err_str = "Unknown error";
    }

    int needed = snprintf(NULL, 0, "%s: %s", user_msg, err_str);
    if(needed < 0) return NULL;

    char *combined = malloc((size_t)needed + 1);
    if(!combined) return NULL;

    snprintf(combined, (size_t)needed + 1, "%s: %s", user_msg, err_str);
    return combined;
}

/*Adds a new log entry into the logfile*/
int append_logger(LOGGER logtype,const enum LogLevel log_level, const char *msg, ...) {
    int saved_errno = errno;
    
    if (!msg) {
        fprintf(stderr, "required fields not filled\n");
        return EXIT_FAILURE;
    }
    if (!logtype._logfile) {
        fprintf(stderr, "logger has not been initialized yet\n");
        return EXIT_FAILURE;
    }

    char *_log_level = _solve_log_level(log_level);

    const char *fmt = logtype.format ? logtype.format : "[//level] [//name]: //msg";

    va_list args;
    va_start(args, msg);
    char *user_msg = _format_user_msg(msg, args);
    va_end(args);

    if (!user_msg) {
        return EXIT_FAILURE;
    }

    if (log_level == PERROR) {
        char *with_err = _attach_errno_msg(user_msg, saved_errno);
        free(user_msg);
        if (!with_err) {
            return EXIT_FAILURE;
        }
        user_msg = with_err;
    }

    char *final_line = _apply_log_format(fmt, logtype.name, user_msg, _log_level);
    free(user_msg);

    if (!final_line) {
        return EXIT_FAILURE;
    }

    int status = EXIT_SUCCESS;
    if (fputs(final_line, logtype._logfile) == EOF ||
        fputc('\n', logtype._logfile) == EOF ||
        fflush(logtype._logfile) != 0) {
        status = EXIT_FAILURE;
    }

    free(final_line);
    return status;
}

/*Close the file and remove the _logfile value*/
int log_close(LOGGER *logtype){
    if (!logtype)
    {
        fprintf(stderr, "required fields not filled\n");
        return EXIT_FAILURE;
    }
    
    if (logtype->_logfile) {
        fclose(logtype->_logfile);
        logtype->_logfile = NULL;
    }

    return EXIT_SUCCESS;
}