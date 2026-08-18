#include <cstdlib>
#include <iostream>
#include <sys/stat.h>
#include <vector>
#include <fstream>
#include <ctime>
#include "socket.h"
#include "HTTP.h"

int main() 
{
    const uint16_t server_port = 8081; 
    const std::string root_directory = "html"; 

    Socket server_socket(socket(AF_INET, SOCK_STREAM, 0));
    if (!server_socket.bind(server_port))
    { 
        return EXIT_FAILURE;
    }
    server_socket.listen();

    std::cout << "Server listening on port " << server_port << std::endl;

    while (true) 
    {
        int client_fd = server_socket.accept(nullptr, nullptr); 
        if (client_fd < 0)
        { 
            continue;
        }
        
        Socket client(client_fd); 
        std::vector<unsigned char> buffer(2048);
        ssize_t bytes_read = client.recv(buffer);
        if (bytes_read <= 0) 
        { 
            client.close(); continue; 
        }

        std::string raw_request(buffer.begin(), buffer.begin() + bytes_read);
        HTTP_Request req(raw_request); 
        HTTP_Response res; 

        std::string req_path = req.get_path();
        if (req_path == "/" || req_path.empty())
        { 
            req_path = "/index.html";
        }
        if (req_path[0] == '/')
        { 
            req_path.erase(0, 1);
        }

        std::string absolute_path = root_directory + "/" + req_path;
        struct stat file_status;

        if (req.get_method() != "GET") 
        {
            res.set_status(405, "Method Not Allowed");
        }
        else if (stat(absolute_path.c_str(), &file_status) != 0) 
        {
            res.set_status(404, "Not Found");
        }
        else 
        {
            char time_buf[100];
            struct tm *tm_info = gmtime(&file_status.st_mtime);
            strftime(time_buf, sizeof(time_buf), "%a, %d %b %Y %H:%M:%S GMT", tm_info);
            std::string last_mod_str = std::string(time_buf);

            std::string if_mod = req.get_header("If-Modified-Since");
            
            if (!if_mod.empty() && if_mod == last_mod_str) 
            {
                res.set_status(304, "Not Modified");
            } 
            else 
            {
                std::ifstream file_stream(absolute_path, std::ios::in | std::ios::binary);
                if (file_stream) 
                {
                    std::vector<unsigned char> content(file_status.st_size);
                    file_stream.read(reinterpret_cast<char*>(content.data()), (std::streamsize)file_status.st_size);
                    
                    res.set_data(content);
                    res.set_status(200, "OK");
                    res.add_header("Content-Length", std::to_string(file_status.st_size));
                    res.add_header("Last-Modified", last_mod_str);

                    size_t dot_pos = absolute_path.find_last_of(".");
                    if (dot_pos != std::string::npos) 
                    {
                        std::string ext = absolute_path.substr(dot_pos + 1);
                        if (HTTP::CONTENT_TYPES.count(ext)) 
                        {
                            res.add_header("Content-type", HTTP::CONTENT_TYPES.at(ext));
                        }
                    }
                }
            }
        }

        std::vector<unsigned char> response_bytes;
        res.to_message(response_bytes); 
        client.send(response_bytes);   
        client.close();
    }
    return 0;
}