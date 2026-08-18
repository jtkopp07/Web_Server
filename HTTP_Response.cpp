#include "HTTP_Response.h"
#include <sstream>

HTTP_Response::HTTP_Response()
{
    version_ = "HTTP/1.1";
    status_code_ = "200";
    status_message_ = "OK";
}

HTTP_Response::HTTP_Response(const std::vector<unsigned char>& total_response_buffer) 
{
    std::string raw_content(total_response_buffer.begin(), total_response_buffer.end());
    std::istringstream response_stream(raw_content);
    std::string current_line;

    if (std::getline(response_stream, current_line)) 
    {
        std::istringstream line_parser(current_line);
        line_parser >> version_ >> status_code_;
        
        std::getline(line_parser, status_message_);
        if (!status_message_.empty() && status_message_[0] == ' ')
        { 
            status_message_.erase(0, 1);
        }
    }

    while (std::getline(response_stream, current_line) && current_line != "\r" && !current_line.empty()) 
    {
        size_t colon_index = current_line.find(':');
        if (colon_index != std::string::npos) 
        {
            std::string header_name = current_line.substr(0, colon_index);
            std::string header_val = current_line.substr(colon_index + 1);

            if (!header_val.empty() && header_val[0] == ' ')
            { 
                header_val.erase(0, 1);
            }
            if (!header_val.empty() && header_val.back() == '\r')
            { 
                header_val.pop_back();
            }
            headers_[header_name] = header_val;
        }
    }
}

std::string HTTP_Response::to_string() 
{
    std::string response_header = version_ + " " + status_code_ + " " + status_message_ + "\r\n";

    for (auto const& header : headers_) 
    {
        response_header += header.first + ": " + header.second + "\r\n";
    }

    response_header += "\r\n";
    return response_header;
}