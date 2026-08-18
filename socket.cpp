#include "socket.h"

Socket::Socket(uint16_t port, const std::string& host, int socket_type) 
    : socket_type(socket_type) 
{
    socket_ = socket(AF_INET, socket_type, 0);
    
    if (socket_ < 0) 
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct hostent* host_entry = gethostbyname(host.c_str());
    if (host_entry == nullptr) 
    {
        herror("gethostbyname");
        exit(EXIT_FAILURE);
    }

    memset(&peer_addr, 0, sizeof(peer_addr));
    peer_addr.sin_family = AF_INET;
    peer_addr.sin_port = htons(port);
    memcpy(&peer_addr.sin_addr, host_entry->h_addr_list[0], host_entry->h_length);
}

Socket::Socket(int socket_descriptor) 
    : socket_(socket_descriptor), socket_type(SOCK_STREAM) 
{
}

Socket::~Socket() 
{ 
    close(); 
}

void Socket::connect() 
{
    int connection_result = ::connect(socket_, (struct sockaddr*)&peer_addr,sizeof(peer_addr));
                                     
    if (connection_result < 0) 
    {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }
}

ssize_t Socket::send(const std::vector<unsigned char>& payload) 
{
    return ::send(socket_, payload.data(), payload.size(), 0);
}

ssize_t Socket::recv(std::vector<unsigned char>& buffer) 
{
    return ::recv(socket_, buffer.data(), buffer.size(), 0);
}

void Socket::close() 
{
    if (socket_ >= 0) 
    {
        ::close(socket_);
        socket_ = -1;
    }
}

bool Socket::bind(uint16_t port_number) 
{ 
    struct sockaddr_in address_config;
    memset(&address_config, 0, sizeof(address_config));
    
    address_config.sin_family = AF_INET;
    address_config.sin_addr.s_addr = INADDR_ANY;
    address_config.sin_port = htons(port_number);

    int reuse_option = 1;
    setsockopt(socket_, SOL_SOCKET, SO_REUSEADDR, &reuse_option, sizeof(reuse_option));

    if (::bind(socket_, (struct sockaddr*)&address_config, sizeof(address_config)) < 0) 
    {
        perror("bind failed");
        return false;
    }
    
    return true; 
}

void Socket::listen() 
{
    if (::listen(socket_, 10) < 0) 
    {
        perror("listen failed");
    }
}

int Socket::accept(struct sockaddr_in* address, socklen_t* address_len) 
{ 
    return ::accept(socket_, (struct sockaddr*)address, address_len); 
}