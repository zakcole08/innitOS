/*
Zak Cole, innitOS
Copyright (C) 2026 Zak Cole

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef COMMAND_H
#define COMMAND_H

typedef int (*command_func)(int argc, char **argv);

typedef struct {
  char *name;
  command_func func;
  char *help_text;
} Command;

int cmd_help(int argc, char **argv);
int cmd_pwd(int argc, char **argv);
int cmd_echo(int argc, char **argv);
int cmd_compile(int argc, char **argv);
int cmd_ls(int argc, char **argv);
int cmd_cat(int argc, char **argv);
int cmd_cd(int argc, char **argv);
int cmd_papyrus(int argc, char ** argv);
int cmd_exec(int argc, char **argv);
int cmd_ip(int argc, char **argv);
int cmd_ping(int argc, char **argv);
int cmd_rm(int argc, char **argv);
int cmd_pkg(int argc, char **argv);

#endif
