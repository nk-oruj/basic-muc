#include "stdio.h"
#include "stdlib.h"

#include "command.h"

int command_parse_arguments(int argc, char **argv, command_arguments *arguments)
{
	if (argc != 2)
	{
		printf("> ERR: argv failure: invalid arguments\n");
		return -1;
	}

	if ((arguments->port = atoi(argv[1])) < 1024)
	{
		printf("> ERR: argv failure: invalid port\n");
		return -1;
	}

	return 0;
}
