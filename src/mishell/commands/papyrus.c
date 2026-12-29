#include <stdio.h>

int cmd_papyrus(int argc, char **argv) {
	char buffer[1024] = {0};

	if (argc < 2) {
		printf("Usage: edit <filename>\n");
		return 1;
	}

	FILE *f = fopen(argv[1], "r");

	if (f != NULL) {
		size_t bytes = fread(buffer, 1, sizeof(buffer) - 1, f);
		buffer[bytes] = '\0';
		fclose(f);
	}

	printf("%s\n", buffer);
	printf("\nEnter new text (single '.' to save):\n");

	f = fopen(argv[1], "w");

	if (f == NULL) {
		perror("fopen");
		return 1;
	}

	while (fgets(buffer, sizeof(buffer), stdin)) {
		if (buffer[0] == '.' && buffer[1] == '\n')
			break;

		fputs(buffer, f);
	}

	fclose(f);

	return 0;
}
