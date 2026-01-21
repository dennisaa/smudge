#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
  
#define PORT    8080
#define MAXLINE 1024


void
init()
{
  fprintf(stderr, "Test init\n");
}


void
run()
{
  int sockfd, n;
  char buf[MAXLINE];
  struct sockaddr_in servaddr, cliaddr;
  char *msg = "Hello";

  fprintf(stderr, "Running test\n");

  if((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
    
  memset(&servaddr, 0, sizeof(servaddr));
  memset(&cliaddr, 0, sizeof(cliaddr));
    
  servaddr.sin_family      = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  servaddr.sin_port        = htons(PORT);

  cliaddr.sin_family       = AF_INET;
  cliaddr.sin_addr.s_addr  = htonl(INADDR_LOOPBACK);
  cliaddr.sin_port         = htons(PORT);

  if(bind(sockfd, (const struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  sendto(sockfd, (const char*)msg, strlen(msg), 
         0, (const struct sockaddr*)&cliaddr, sizeof(cliaddr));

  fprintf(stderr, "Message sent\n");

  n = sizeof(cliaddr);
  n = recvfrom(sockfd, (char*)buf, MAXLINE-1, 
               MSG_WAITALL, (struct sockaddr*)&cliaddr, &n);
  buf[n] = '\0';

  printf("Message received (buffer@%p): %s\n", buf, buf);
}


void
fini()
{
  fprintf(stderr, "Test fini\n");
}


int
main(int argc, char *argv[])
{
  init();
  run();
  fini();

  return 0;
}

