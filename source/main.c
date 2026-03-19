#include "stdlib.h"
#include "stdio.h"
#include "stddef.h"
#include "string.h"
#include "unistd.h"

#include "arpa/inet.h"
#include "sys/socket.h"
#include "pthread.h"

#include "command.h"
#include "socket.h"

#define CLIENT_POOL_MAX 128

typedef struct sockaddr sockaddr;
typedef struct sockaddr_in sockaddr_in;

struct client_pool;

typedef struct
{
	int id;
	int on;
	int desc;
	sockaddr_in addr;
	struct client_pool *pool;
}
client;

typedef struct client_pool
{
	client clients[CLIENT_POOL_MAX];
	int	size;
}
client_pool;

void* client_handler (void* params)
{
	client *this_client;

	char buffer[4096];
	short buffer_length;

	char client_addr[32];
	char client_host[64];

	this_client = (client*)params;

	this_client->on = 1;

	inet_ntop(AF_INET, &this_client->addr.sin_addr, client_addr, sizeof(client_addr));
	sprintf(client_host, "%s:%hu", client_addr, ntohs(this_client->addr.sin_port));

	char banner[] = 
		"\033[90m\n\n"
		"\033[38;2;225;190;115m    :::       ::: :::    :::     ::: ::::::::::: ::: ::::::::         :::    ::: :::::::::   :::::::::      \n"
		"\033[38;2;224;169;103m    :+:       :+: :+:    :+:   :+: :+:   :+:     :+ :+:    :+:        :+:    :+: :+:    :+: :+:     :+:     \n"
		"\033[38;2;223;144;88m    +:+       +:+ +:+    +:+  +:+   +:+  +:+        +:+               +:+    +:+ +:+    +:+        +:+      \n"
		"\033[38;2;223;115;73m    +#+  +:+  +#+ +#++:++#++ +#++:++#++: +#+        +#++:++#++        +#+    +:+ +#++:++#+        +#+       \n"
		"\033[38;2;223;81;58m    +#+ +#+#+ +#+ +#+    +#+ +#+     +#+ +#+               +#+        +#+    +#+ +#+            +#+         \n"
        "\033[38;2;223;45;42m     #+#+# #+#+#  #+#    #+# #+#     #+# #+#        #+#    #+#        #+#    #+# #+#                        \n"
        "\033[38;2;220;30;49m      ###   ###   ###    ### ###     ### ###         ########          ########  ###            ###         \n"
		"\n\n\033[0m";

	write(this_client->desc, banner, sizeof(banner) - 1);
	
	for (int i = 0; i < this_client->pool->size; i++)
	{
		if (this_client->id == i) continue;
		if (this_client->pool->clients[i].on == 0) continue;

		write(this_client->pool->clients[i].desc, "\033[32m", 5);
		write(this_client->pool->clients[i].desc, client_host, strlen(client_host));	
		write(this_client->pool->clients[i].desc, "\033[0m ", 5);
		write(this_client->pool->clients[i].desc, "\033[90m[joined]\033[0m\n", 18);
	}
	
	while((buffer_length = read(this_client->desc, buffer, sizeof(buffer))) > 0)
	{
		for (int i = 0; i < this_client->pool->size; i++)
		{
			if (this_client->id == i) continue;
			if (this_client->pool->clients[i].on == 0) continue;

			write(this_client->pool->clients[i].desc, "\033[32m", 5);
			write(this_client->pool->clients[i].desc, client_host, strlen(client_host));
			write(this_client->pool->clients[i].desc, "\033[0m ", 5);
			write(this_client->pool->clients[i].desc, buffer, buffer_length);
		}
	}
	
	for (int i = 0; i < this_client->pool->size; i++)
	{
		if (this_client->id == i) continue;
		if (this_client->pool->clients[i].on == 0) continue;

		write(this_client->pool->clients[i].desc, "\033[32m", 5);
		write(this_client->pool->clients[i].desc, client_host, strlen(client_host));
		write(this_client->pool->clients[i].desc, "\033[0m ", 5);
		write(this_client->pool->clients[i].desc, "\033[90m[left]\033[0m\n", 16);
	}
	
	this_client->on = 0;
	close(this_client->desc);

	printf("> connection finalized: %d\n", this_client->desc);

	return NULL;
}

int main(int argc, char **argv)
{
	command_arguments arguments;

	int	server_socket_port;
	int server_socket_desc;
	sockaddr_in server_socket_addr;

	int	client_socket_size;
	int	client_socket_desc;
	sockaddr_in	client_socket_addr;

	pthread_t thread_id;

	client_pool	main_client_pool;
	client *current_client;

	if (command_parse_arguments(argc, argv, &arguments) < 0)
	{
		return 0;
	}
	
	main_client_pool.size = 0;

	server_socket_addr.sin_family = AF_INET;
	server_socket_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	server_socket_addr.sin_port = htons(arguments.port);

	if (socket_set(&arguments, &server_socket_desc, &server_socket_addr) < 0)
	{	
		return 0;
	}

	while(1)
	{
		if(socket_get(&arguments, &server_socket_desc, &client_socket_desc, &client_socket_addr) < 0)
		{
			continue;
		}

		current_client = &main_client_pool.clients[main_client_pool.size];

		current_client->id = main_client_pool.size;
		current_client->desc = client_socket_desc;
		current_client->addr = client_socket_addr;
		current_client->pool = &main_client_pool;

		main_client_pool.size++;
		
		if (pthread_create(&thread_id, NULL, client_handler, (void *)current_client) < 0)
		{
			printf("> ERR: thread failure: %d\n", client_socket_desc);
			close(client_socket_desc);
			continue;
		}
	}

	return 0;
}
