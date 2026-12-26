#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    int status;
    int s_fd;
    int accepted_fd;
    struct sockaddr_storage their_addr;
    socklen_t addr_size;

    struct addrinfo hint;
    struct addrinfo *servinfo;
    
    char *msg = "HI I AM HERE LISTENING HOW ARE YOU!";
    int len, bytes_sent;

    
    
    // Looks up Address struct
    memset(&hint, 0, sizeof hint);
    hint.ai_family = AF_INET;
    hint.ai_socktype = SOCK_STREAM;
    hint.ai_flags = AI_PASSIVE;
    
    if((status = getaddrinfo(NULL, "8080", &hint, &servinfo)) !=0 )
    {
        fprintf(stderr, "gai error: %s\n", gai_strerror(status));
        exit(1);
    }
    
    // Make a socket
    if((s_fd = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol)) == -1)
    {
        perror("socket");
        exit(1);
    }
    
    // bind it to the port
    if(bind(s_fd, servinfo->ai_addr, servinfo->ai_addrlen) == -1)
    {
        perror("bind");
        exit(1);
    }
    
    // listen to port
    if(listen(s_fd, 5) == -1)
    {
        perror("listen");
        exit(1);
    }
    while(1)
    {    
        // accept connection
        addr_size = sizeof their_addr;
        if((accepted_fd = accept(s_fd, (struct sockaddr *)&their_addr, &addr_size)) == -1)
        {
            perror("accept");
            continue;
        }
        
        char request[4096];
        ssize_t n = recv(accepted_fd, request, sizeof(request) - 1, 0);
        if (n <= 0) {
            if (n == -1) perror("recv");
            close(accepted_fd);
            continue;
        }
        request[n] = '\0';
        printf("--- request ---\n%s\n", request);
            
        len = strlen(msg);
        // Send
        if((bytes_sent = send(accepted_fd, msg, len, 0)) == -1)
        {
            perror("send");
        }
        
        close(accepted_fd);
        
    }
    
    freeaddrinfo(servinfo);
    return 0;
}