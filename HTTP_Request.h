#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <string>
#include <vector>
#include <unordered_map> 
#include "Message.h"

class HTTP_Request : public Message
{ 
private:
    std::string method_;
    std::string path_;

public:
    HTTP_Request();
    HTTP_Request(std::string host, std::string path);
    HTTP_Request(std::string raw_request_string);

    std::string get_method() const 
    { 
        return method_; 
    }

    void set_method(std::string method) 
    { 
        method_ = method; 
    }
    
    std::string get_path() const 
    { 
        return path_; 
    }

    void set_path(std::string path) 
    { 
        path_ = path; 
    }

    uint64_t get_size() override 
    { 
        return to_string().length(); 
    }

    std::string to_string() override;
};

using Request = HTTP_Request;

#endif