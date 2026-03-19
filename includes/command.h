#ifndef COMMAND_H
#define COMMAND_H

typedef struct
{
	short port;
}
command_arguments;

int command_parse_arguments(int argc, char **argv, command_arguments *arguments);

#endif