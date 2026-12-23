#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

int main() {

    // getaddrinfo
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = AI_PASSIVE;
    struct addrinfo *bind_address;
    if (getaddrinfo(0, "8080", &hints, &bind_address) != 0) {
        fprintf(stderr, "getaddrinfo() failed. (%d)\n", errno);
        return -1;
    }

    // socket
    int s;
    s = socket(bind_address->ai_family, bind_address->ai_socktype, bind_address->ai_protocol);
    if (s < 0) {
        fprintf(stderr, "socket() failed. (%d)\n", errno);
        return -1;
    }

    // bind
    if (bind(s, bind_address->ai_addr, bind_address->ai_addrlen) != 0) {
        fprintf(stderr, "bind() failed, (%d)\n", errno);
        return -1;
    }

    // freeaddrinfo
    freeaddrinfo(bind_address);

    while (1) {
        
        // recvfrom from client
        struct sockaddr_storage peer_address;
        socklen_t peer_len = sizeof(peer_address);
        char buf[2000];
        int bytes_received = recvfrom(s, buf, sizeof(buf), 0,
                (struct sockaddr *) &peer_address, &peer_len);
        if (bytes_received < 0) {
            printf("Terminating connection...");
            break;
        }

        // getnameinfo from client
        char host[NI_MAXHOST], service[NI_MAXSERV];
        getnameinfo((struct sockaddr *) &peer_address,
            peer_len, host, NI_MAXHOST, service, NI_MAXSERV,
            NI_NUMERICHOST | NI_NUMERICSERV);
        printf("Received %d bytes from %s:%s\n", bytes_received, host, service);

        // logic: to_upper
        for (int i=0; i < bytes_received; ++i)
            buf[i] = toupper(buf[i]);

        // sendto to client
        if (sendto(s, buf, bytes_received, 0, (struct sockaddr *) &peer_address, peer_len) != bytes_received)
            fprintf(stderr, "Error sending response\n");
    }
    
    close(s);

    return 0;
}

    
