#ifndef SOCKET_H
#define SOCKET_H

#include "sys/socket.h"
#include "command.h"

int socket_set(command_arguments *arguments, int *server_socket_desc, struct sockaddr_in *server_socket_addr);
int socket_get(command_arguments *arguments, int *server_socket_desc, int *client_socket_desc, struct sockaddr_in *client_socket_addr);

#endif