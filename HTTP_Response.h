#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>
#include <vector>
#include "Message.h"

class HTTP_Response : public Message 
{
private:
    std::string status_code_;
    std::string status_message_;

public:
    HTTP_Response();
    HTTP_Response(const std::vector<unsigned char>& total_response_buffer);

    void set_status(int code, std::string message) 
    { 
        status_code_ = std::to_string(code); 
        status_message_ = message; 
    }

    std::string to_string() override;
    
    uint64_t get_size() override 
    { 
        return to_string().length() + data_.size(); 
    }
};

#endif