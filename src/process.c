#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <stdlib.h>

int main(void)
{
    DIR *proc = opendir("/proc");

    if (proc == NULL) {
        perror("Failed to open /proc");
        return 1;
    }

    struct dirent *entry;

    printf("PID\tPROCESS\n");
    printf("-------------------------\n");

    while ((entry = readdir(proc)) != NULL) {
        const char *name = entry->d_name;
        int is_pid = 1;

        for (int i = 0; name[i] != '\0'; i++) {
            if (!isdigit((unsigned char)name[i])) {
                is_pid = 0;
                break;
            }
        }

        if (is_pid && name[0] != '\0') {
            printf("%s\tProcess\n", name);
        }
    }

    closedir(proc);
    return 0;
}
