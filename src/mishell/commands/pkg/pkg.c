#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <string.h>


char *repoFile = "/etc/pkg/pkg.repo";

int download(const char *url, const char *destination) {
	pid_t pid = fork();

	if (pid < 0) {
		perror("fork");
		return 1;
	}

	if (pid == 0) {
		execl(
				"/usr/bin/curl",
				"curl",
				"-fL",
				"--cacert", "/etc/ssl/certs/ca-certificates.crt",
				"--proto", "=https,http",
				"--proto-redir", "=https",
				"--connect-timeout", "10",
				"--max-time", "120",
				"-o", destination,
				url,
				(char *)NULL
				);

		perror("curl");
		_exit(127);
	}

	int status;

	if (waitpid(pid, &status, 0) == -1) {
		perror("waitpid");
		return 1;
	}

	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
		remove(destination);
		printf("Download failed\n");
		return 1;
	}

	printf("Downloaded to %s\n", destination);
	return 0;
}

int pkg_install(const char *package) {
	FILE *fp = fopen(repoFile, "r");
	if (!fp) {
		perror("Open pkg repo file");
		return 1;
	}

	char name[64];
	char url[512];
	char destination[64];

	while (fscanf(fp, "%63s %511s", name, url) == 2) {
		if (strcmp(name, package) == 0) {
			printf("Found package: %s\n", name);
			printf("Download URL: %s\n", url);
			snprintf(destination, sizeof(destination), "/usr/bin/%s", name);

			fclose(fp);

			if (download(url, destination) != 0)
				return 1;

			if (chmod(destination, 0755) != 0) {
				perror("chmod");
				return 1;
			}
			return 0;
		}
	}

	fclose(fp);
	printf("Package '%s' not found\n", package);
	return 1;
}

int cmd_pkg(int argc, char **argv) {
	if (argc < 2) {
		printf("Usage: pkg <command> [arguments]\n");
		return 1;
	}
	if (strcmp(argv[1], "install") == 0) {
		if (argc != 3) {
			printf("Usage: pkg install <package-name>\n");
			return 1;
		}
		return pkg_install(argv[2]);
	}

	printf("Unknown pkg command: %s\n", argv[1]);
	return 1;
}
