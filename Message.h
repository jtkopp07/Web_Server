#ifndef MESSAGE_H
#define MESSAGE_H

#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <cstdint>

class Message
{
    protected:
        std::string version_;
        std::unordered_map<std::string, std::string> headers_;
        std::vector<unsigned char> data_;

    public:
        Message() 
        { 
            version_ = "HTTP/1.1"; 
        }

        ~Message() = default;

        std::string get_version() const 
        { 
            return version_; 
        }

        void set_version(std::string version) 
        {
            version_ = version; 
        }

        void add_header(std::string header_key, std::string header_value)
        {
            headers_[header_key] = header_value;
        }

        std::string get_header(std::string header_key)
        {
            return headers_[header_key];
        }

        /**
         * @brief get the total size of the marshaled message
         *
         * @return uint64_t size in bytes
         */
        virtual uint64_t get_size() = 0;

        /**
         * @brief return the HTTP message header with no data
        *
         * @return std::string the HTTP message header
         */
        virtual std::string to_string() = 0;

        /**
         * @brief Marshal the HTTP message including the header and
         * data into a vector payload to send using our Socket
         *
         * @param std::vector the vector to hold the payload
         */
        void to_message(std::vector<unsigned char>& message_buffer)
        {
            // return to_string + data
            std::string header_string = to_string();
            
            // copy the request into the buffer to send on the Socket
            std::copy(header_string.begin(), header_string.end(), std::back_inserter(message_buffer));

            std::copy(data_.begin(), data_.end(), std::back_inserter(message_buffer));
        }

        void set_data(const std::vector<unsigned char>& binary_data) 
        { 
            data_ = binary_data; 
        }

        static void split(std::vector<std::string>& result_vector, std::string source_string, char delimiter)
        {
            std::istringstream string_stream(source_string);
            std::string segment;

            while (std::getline(string_stream, segment, delimiter))
            {
                segment.erase(std::remove(segment.begin(), segment.end(),'\r'), segment.end());
                
                result_vector.push_back(segment);
            }
        }
};

#endif