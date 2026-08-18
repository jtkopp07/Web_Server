#ifndef HTTP_H
#define HTTP_H

#include "HTTP_Request.h"
#include "HTTP_Response.h"
#include <string>
#include <unordered_map>

class HTTP
{
public:
    static inline const std::unordered_map<std::string, std::string> CONTENT_TYPES = 
    {
        {"html", "text/html"},
        {"css", "text/css"},
        {"png", "image/png"},
        {"jpg", "image/jpeg"},
        {"jpeg", "image/jpeg"}
    };

    static inline const std::unordered_map<int, std::string> STATUS_MESSAGES = 
    {
        {200, "OK"},
        {301, "Moved Permanently"},
        {304, "Not Modified"},
        {400, "Bad Request"},
        {403, "Forbidden"},
        {404, "Not Found"},
        {405, "Method Not Allowed"},
        {500, "Internal Server Error"}
    };
};

#endif