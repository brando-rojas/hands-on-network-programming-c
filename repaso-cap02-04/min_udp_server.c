#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <ctypes.h>
#include <string.h>

int main() {

    // getaddrinfo
    struct addrinfo hints;
    memset(&hints, sizeof(hints), 0);
    hints.ai_family = AI_INET;
    hints.ai_socktype = SOCK_DGRAM;

    
