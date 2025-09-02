#pragma once

#include <string>
#include <sstream>
#include<thread>
#include"Level.hpp"
#include "Util.hpp"

namespace fastlog
{
    class Message
    {
    public:
        Message(const std::string &loggername,LEVEL level, const std::string &filename, 
            size_t line, const std::string &content)
            : time_str_(Date().GetTimeStr()),
            pid_(std::this_thread::get_id()),
            level_(LevelToString(level)),
            loggername_(loggername),
            filename_(filename),
            line_(std::to_string(line)),
            content_(content)
        {
            format();
        }

        std::string getMessage()
        {
            return message_;
        }

        ~Message()
        {
        }

    private:
        void format()
        {
            // [time_str][pid][level][loggername][filename:line]content
            std::stringstream ss;
            ss<<"["<<time_str_<<"]"<<
                "["<<pid_<<"]"<<
                "["<<level_<<"]"<<
                "["<<loggername_<<"]"<<
                "["<<filename_<<":"<<line_<<"]"<<"  "
                <<content_;
            message_ =ss.str();
            message_+='\n';
        }
        
    private:
        std::string time_str_;
        std::thread::id pid_;
        std::string level_;
        std::string loggername_;
        std::string filename_;
        std::string line_;
        std::string content_;


        std::string message_;
    };
}