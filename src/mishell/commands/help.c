/*
Zak Cole, innitOS
Copyright (C) 2026 Zak Cole

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include "command.h"

int cmd_help(int argc, char **argv) {
	printf("innitOS v0.1\n");
  printf("help\t\t- Show this menu\n");
  printf("pwd\t\t- Show current directory\n");
	printf("echo\t\t- Print a string\n");
	printf("ls\t\t- List files and directories\n");
	printf("cat\t\t- Concatenate file / show file contents\n");
	printf("papyrus\t\t- Text editor\n");
	printf("rm\t\t- Remove a file\n");
	printf("exec\t\t- Execute a binary\n");
	printf("ip\t\t- Show network interfaces\n");
	printf("pkg\t\t- Manage packages\n");
	return 0;
}
