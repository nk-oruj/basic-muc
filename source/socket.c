#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"

#include "sys/socket.h"
#include "arpa/inet.h"

#include "command.h"
#include "socket.h"

int socket_set(command_arguments *arguments, int *server_socket_desc, struct sockaddr_in *server_socket_addr)
{
	if ((*server_socket_desc = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	{
		printf("> ERR: socket failure: code 1\n");
		return -1;
	}

	if (bind(*server_socket_desc, (struct sockaddr*)server_socket_addr, sizeof(*server_socket_addr)) < 0)
	{
		printf("> ERR: socket failure: code 2\n");
		return -1;
	}

	if (listen(*server_socket_desc, SOMAXCONN) < 0)
	{
		printf("> ERR: socket failure: code 3\n");
		return -1;
	}

	printf("> initiaton on port: %d\n", arguments->port);

	return 0;
}

int socket_get(command_arguments *arguments, int *server_socket_desc, int *client_socket_desc, struct sockaddr_in *client_socket_addr)
{
	int client_socket_size;

	client_socket_size = sizeof(*client_socket_addr);

	if((*client_socket_desc = accept(*server_socket_desc, (struct sockaddr*)client_socket_addr, &client_socket_size)) < 0)
	{
		printf("> ERR: accept failure");
		return -1;
	}

	printf("> connection: %d\n", *client_socket_desc);

	return 0;
}
