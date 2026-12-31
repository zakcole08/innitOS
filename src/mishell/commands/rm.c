#include <stdio.h>

int cmd_rm(int argc, char **argv) {
  if (argc < 2) {
		printf("Usage: rm <file>\n");
	}
	
	FILE *fp = fopen(argv[1], "r+");

	if (!fp) {
		perror("rm");
		return 1;
	}

	if (remove(argv[1]) != 0) {
		perror("rm");
		return 1;
	}

	return 0;
}
