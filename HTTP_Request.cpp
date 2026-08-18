#include "HTTP_Request.h"
#include <sstream>

HTTP_Request::HTTP_Request() 
{
    method_ = "GET";
    path_ = "/";
    version_ = "HTTP/1.1";
}

HTTP_Request::HTTP_Request(std::string host, std::string path) 
{
    method_ = "GET";
    path_ = path;
    version_ = "HTTP/1.1";
    add_header("Host", host);
}

HTTP_Request::HTTP_Request(std::string raw_request_string)
{
    std::vector<std::string> request_lines;
    split(request_lines, raw_request_string, '\n');

    if (request_lines.size() > 0)
    {
        std::istringstream start_line_stream(request_lines[0]);
        std::string method_part;
        std::string path_part;
        std::string version_part;

        if (start_line_stream >> method_part >> path_part >> version_part)
        {
            method_ = method_part;
            path_ = path_part;
            version_ = version_part;
        }
    }

    for (size_t i = 1; i < request_lines.size(); i++)
    {
        if (request_lines[i].empty())
        {
            break;
        }

        size_t colon_position = request_lines[i].find(':');
        if (colon_position != std::string::npos)
        {
            std::string key = request_lines[i].substr(0, colon_position);
            std::string value = request_lines[i].substr(colon_position + 1);

            if (!value.empty() && value[0] == ' ')
            {
                value.erase(0, 1);
            }

            add_header(key, value);
        }
    }
}

std::string HTTP_Request::to_string()
{
    std::string request_string = method_ + " " + path_ + " " + version_ + "\r\n";

    for (auto const& header : headers_)
    {
        request_string += header.first + ": " + header.second + "\r\n";
    }

    request_string += "\r\n";
    return request_string;
}