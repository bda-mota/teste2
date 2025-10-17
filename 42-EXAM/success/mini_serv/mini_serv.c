#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <stdio.h>
#include <stdlib.h>

#define WRONG_ARGS "Wrong number of arguments"
#define FATAL "Fatal error"

fd_set all_fds, read_fds, write_fds;
int max_fd = 0, count_id = 0;
char *messages_buffer[65536];
int ids_fds[65536];
char buf_write[1001], buf_read[1001];
const int BUF_SIZE = 1000;


void notify_all(char *msg, int fd_author) {
	for (int fd = 0; fd <= max_fd; fd++){
		if (FD_ISSET(fd, &write_fds) && fd != fd_author){
			send(fd, msg, strlen(msg), 0);
		}
	}
}

void error_msg(char *msg) {
	write(2, msg, strlen(msg));
	write(2, "\n", strlen("\n"));
	exit(1);
}

void accept_client(int fd) {
	max_fd = fd > max_fd ? fd : max_fd;
	ids_fds[fd] = count_id++;
	messages_buffer[fd] = NULL;
	FD_SET(fd, &all_fds);
	sprintf(buf_write, "server: client %d just arrived\n", ids_fds[fd]);
	notify_all(buf_write, fd);
}

void remove_client(int fd) {
	sprintf(buf_write, "server: client %d just left\n", ids_fds[fd]);
	notify_all(buf_write, fd);
	free(messages_buffer[fd]);
	FD_CLR(fd, &all_fds);
	close(fd);
}

int extract_message(char **buf, char **msg)
{
	char	*newbuf;
	int	i;

	*msg = 0;
	if (*buf == 0)
	return (0);
	i = 0;
	while ((*buf)[i])
	{
		if ((*buf)[i] == '\n')
		{
			newbuf = calloc(1, sizeof(*newbuf) * (strlen(*buf + i + 1) + 1));
			if (newbuf == 0)
				return (-1);
			strcpy(newbuf, *buf + i + 1);
			*msg = *buf;
			(*msg)[i + 1] = 0;
			*buf = newbuf;
			return (1);
		}
		i++;
	}
	return (0);
}

void send_msg(int fd) {
	char *msg;

	while (extract_message(&(messages_buffer[fd]), &msg)) {
		sprintf(buf_write, "client %d: ", ids_fds[fd]);
		notify_all(buf_write, fd);
		notify_all(msg, fd);
		free(msg);
	}
}

char *str_join(char *buf, char *add)
{
	char	*newbuf;
	int		len;

	if (buf == 0)
		len = 0;
	else
		len = strlen(buf);
	newbuf = malloc(sizeof(*newbuf) * (len + strlen(add) + 1));
	if (newbuf == 0)
		return (0);
	newbuf[0] = 0;
	if (buf != 0)
		strcat(newbuf, buf);
	free(buf);
	strcat(newbuf, add);
	return (newbuf);
}


int main(int argc, char **argv) {
	if (argc != 2) {
		error_msg(WRONG_ARGS);
	}

	//mudar para erros 
	// if, for , if if 
	int sockfd, connfd;
	struct sockaddr_in servaddr, cli; 

	FD_ZERO(&all_fds);
	// socket create and verification 
	sockfd = socket(AF_INET, SOCK_STREAM, 0); 
	if (sockfd == -1) { 
		error_msg(FATAL);
	} 
	
	bzero(&servaddr, sizeof(servaddr)); 

	// assign IP, PORT 
	servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(2130706433); //127.0.0.1
	servaddr.sin_port = htons(atoi(argv[1])); 
  
	// Binding newly created socket to given IP and verification 
	if ((bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr))) != 0) { 
		error_msg(FATAL);
	} 

	if (listen(sockfd, SOMAXCONN) != 0) {
		error_msg(FATAL);
	}

	max_fd = sockfd;
	FD_SET(sockfd, &all_fds);
	while (1) {
		read_fds = write_fds = all_fds;
		if (select(max_fd + 1, &read_fds, &write_fds, 0, 0) < 0) {
			error_msg(FATAL);
		}
		for (int fd = 0; fd <= max_fd; fd++){
			if (!FD_ISSET(fd, &read_fds)) {
				continue;
			}
			if (sockfd == fd){
				socklen_t len = sizeof(cli);
				connfd = accept(sockfd, (struct sockaddr *)&cli, &len);
				if (connfd > 0) { 
					accept_client(connfd); 
					break;
				}
			} else {
					int bytes_read = recv(fd, buf_read, BUF_SIZE, 0);
					if (bytes_read <= 0) {
						remove_client(fd);
						break; 
					}
					buf_read[bytes_read] = '\0';
					messages_buffer[fd] = str_join(messages_buffer[fd], buf_read);
					send_msg(fd);
				}
		}
	}

}                                     