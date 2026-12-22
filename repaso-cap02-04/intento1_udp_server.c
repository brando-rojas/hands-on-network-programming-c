#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main () {

    // getaddrinfo
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM; // UDP
    hints.ai_flags = AI_PASSIVE;
    struct addrinfo *bind_address;
    getaddrinfo(0, "8080", &hints, &bind_address);

    // socket
    int sfd = socket(bind_address->ai_family,
            bind_address->ai_socktype,
            bind_address->ai_protocol);

    // bind
    bind(sfd, bind_address->ai_addr,
            bind_address->ai_addrlen);

    // freeaddrinfo
    freeaddrinfo(bind_address);

    while(1) {

        struct sockaddr_storage peer_addr;
        socklen_t peer_addrlen = sizeof(peer_addr);

        char buf[500];
        int nread = recvfrom(sfd, buf, 500, 0,
                (struct sockaddr *) &peer_addr,
                &peer_addrlen);

        if (nread == -1)
            continue;

        getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen, 0, 0, 0, 0, NI_NUMERICSERV);

        printf("Received %d bytes\n", nread);

        sendto(sfd, buf, nread, 0, 
                (struct sockaddr *) &peer_addr, peer_addrlen);

    }

    return 0;
}

