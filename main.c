#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define INITIAL_SHELL_CAPACITY 4

typedef struct Shell {
    char *input;
    int inputSize;
    char **argArray;
    int arrSize;
    int argCount;
    int running;
} Shell;

int shell_init(Shell *s) {
    s->inputSize = 1024;
    s->arrSize = INITIAL_SHELL_CAPACITY + 1;
    s->input = malloc(sizeof(char) * s->inputSize);
    if (!s->input) {
        return -1;
    }
    s->argArray = malloc(sizeof(char *) * s->arrSize);
    if (!s->argArray) {
        free(s->input);
        return -1;
    }
    s->argCount = 0;
    s->running = 1;
    return 0;
}

void shell_free(Shell *s) {
    free(s->argArray);
    free(s->input);
    free(s);
}

int main() {
    Shell *s = malloc(sizeof(Shell));
    shell_init(s);

    while(s->running) {
        s->argCount = 0; // with every loop we must reset argCount for the filling of the argArray
        printf("my_shell> ");
        fflush(stdout);
        fgets(s->input, s->inputSize, stdin);

        if (strlen(s->input) == 0) continue;

        s->input[strcspn(s->input, "\n")] = '\0';

        char *token = strtok(s->input, " ");

        while (token != NULL) {
            if (s->argCount >= s->arrSize - 1) { // - 1 to not include NULL pointer at end

                int newSize = s->arrSize * 2;
                char **tmp = realloc(s->argArray, sizeof(char *) * newSize);
                if (!tmp) {
                    perror("realloc failed - shell out of memory");
                    // we keep the old s->argArray so we can free it later
                    break; 
                }

                s->arrSize = newSize;
                s->argArray = tmp;
            }

            s->argArray[s->argCount] = token;
            token = strtok(NULL, " ");
            s->argCount++;
        }
        
        if (s->argCount == 0) continue;
        s->argArray[s->argCount] = NULL;
        
        if (strcmp(s->argArray[0], "exit") == 0) {
            s->running = 0;
            shell_free(s);
            s = NULL;
            exit(0);
        }
        if (strcmp(s->argArray[0], "cd") == 0) {
            if (s->argCount > 1) {
                chdir(s->argArray[1]);
            }
            else {
                fprintf(stderr, "cd: missing argument\n");
            }
            continue;
        }
        
        pid_t pid = fork();

        if (pid == 0) {
            execvp(s->argArray[0], s->argArray);
            perror("exevp() error");
            exit(1);
        }

        else if (pid > 0) {
            wait(NULL);
        }

        else {
            perror("Failed to fork()");
            exit(1);
        }
    }
}
    