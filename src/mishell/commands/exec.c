#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int cmd_exec(int argc, char **argv) {
	if (argc < 2) {
		printf("Usage: exec <program> [arguments]\n");
		return 1;
	}

	pid_t pid = fork();

	if (pid < 0) {
		perror("fork");
		return 1;
	}

	if (pid == 0) {
		execvp(argv[1], &argv[1]);
		perror("exec");
		_exit(127);
	}

	int status;

	if (waitpid(pid, &status, 0) == -1) {
		perror("waitpid");
		return 1;
	}

	if (WIFEXITED(status))
		return WEXITSTATUS(status);

	return 1;
}
