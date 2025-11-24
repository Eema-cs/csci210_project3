#include <stdio.h>
#include <stdlib.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define N 12

extern char **environ;

char *allowed[N] = {"cp","touch","mkdir","ls","pwd","cat","grep","chmod","diff","cd","exit","help"};

int isAllowed(const char*cmd) {
	// TODO
	// return 1 if cmd is one of the allowed commands
	// return 0 otherwise
	for (int i = 0; i < N; i++) {
		if (strcmp(cmd, allowed[i]) == 0) return 1;
	}
	return 0;
}

int main() {

    // TODO
    // Add variables as needed

    char line[256];

    while (1) {

	fprintf(stderr,"rsh>");

	if (fgets(line,256,stdin)==NULL) continue;

	if (strcmp(line,"\n")==0) continue;

	line[strlen(line)-1]='\0';
	size_t L = strlen(line);
	if (L > 0 && line[L-1] == '\r') line[L-1] = '\0';

	// TODO
	// Add code to spawn processes for the first 9 commands
	// And add code to execute cd, exit, help commands
	// Use the example provided in myspawn.c

	char *argv[21];
	int argc = 0;
	// include '\r' as a delimiter so tokens never end with it
	char *tok = strtok(line, " \t\r");
	if (!tok) continue;
	while (tok && argc < 20) {
		argv[argc++] = tok;
		tok = strtok(NULL, " \t\r");
	}
	argv[argc] = NULL;

	int idx = -1;
	for (int i = 0; i < N; i++) {
		if (strcmp(argv[0], allowed[i]) == 0) { idx = i; break; }
	}

	if (idx == -1) {
		printf("NOT ALLOWED!\n");
		continue;
	}

	if (idx == 9) {
		if (argc > 2) {
			printf("-rsh: cd: too many arguments\n");
			continue;
		}
		if (argc == 2) {
			// final safety trim for cd path
			char pathbuf[256];
			strncpy(pathbuf, argv[1], sizeof(pathbuf)-1);
			pathbuf[sizeof(pathbuf)-1] = '\0';
			size_t tlen = strlen(pathbuf);
			while (tlen > 0 && (pathbuf[tlen-1] == '\r' || pathbuf[tlen-1] == '\n' || pathbuf[tlen-1] == ' ' || pathbuf[tlen-1] == '\t')) {
				pathbuf[--tlen] = '\0';
			}
			chdir(pathbuf);
		}
		continue;
	}
	if (idx == 10) {
		return 0;
	}
	if (idx == 11) {
		printf("The allowed commands are:\n");
		for (int i = 0; i < N; i++) {
			printf("%d: %s\n", i+1, allowed[i]);
		}
		continue;
	}

	pid_t pid;
	int status;
	posix_spawnattr_t attr;
	posix_spawnattr_init(&attr);

	if (posix_spawnp(&pid, argv[0], NULL, &attr, argv, environ) != 0) {
		posix_spawnattr_destroy(&attr);
		continue;
	}

	waitpid(pid, &status, 0);
	posix_spawnattr_destroy(&attr);
    }
    return 0;
}
