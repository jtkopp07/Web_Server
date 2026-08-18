#ifndef SOCKET_H
#define SOCKET_H

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string>
#include <vector>
#include <iostream>
#include <cstdint>
#include <cstring>

#define BUF_SIZE 500

class Socket
{
public:

    // Create a Socket
    Socket(int socket);

     // Copy constructor
    Socket(uint16_t port, const std::string& host, int socket_type);

    // Close the socket, destructor
    ~Socket();

    //connect to a host 
    void connect();

    // Bind socket to a port 
    bool bind(uint16_t port);

    // Listen for connections
    void listen();

    // Accept a new connection
    int accept();

    // Accept with address
    int accept(struct sockaddr_in* addr, socklen_t* addr_len);

    // Send 
    ssize_t send(const std::vector<unsigned char>& payload);

    // Receive 
    ssize_t recv(std::vector<unsigned char>& buffer);

    // Send with an address
    ssize_t sendto(const std::vector<unsigned char>& payload,const struct sockaddr_in& addr);

    // Receive from an address
    ssize_t recvfrom(std::vector<unsigned char>& buffer,struct sockaddr_in& addr);

    // Close socket
    void close();

private:
    int socket_;                          // socket file descriptor
    struct addrinfo hints;               // type of socket
    struct addrinfo* result;             // getaddrinfo result
    struct sockaddr_in peer_addr;        // one address
    socklen_t addr_len;                 // Address length
    int socket_type;               
};

#endif
