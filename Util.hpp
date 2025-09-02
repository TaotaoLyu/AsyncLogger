#pragma once
#include<string>
#include<time.h>
#include"Message.hpp"


namespace fastlog
{
    class Date
    {
        // [20250902 10:57:10]
        public:
        Date()
        {
            timestamp_=time(nullptr);
            if(timestamp_==-1)
            {
                time_str_="error";
                return;
            }
            struct tm* time_info=localtime(&timestamp_);
            year_=time_info->tm_year+1900;
            month_=time_info->tm_mon+1;
            day_=time_info->tm_mday;
            hour_=time_info->tm_hour;
            min_=time_info->tm_min;
            sec_=time_info->tm_sec;
            char buffer[1024];
            snprintf(buffer,sizeof(buffer)-1,"%d-%02d-%02d %2d:%2d:%02d",
                year_,month_,day_,hour_,min_,sec_);

            time_str_=buffer;
        }
        std::string GetTimeStr()
        {
            return time_str_;
        }
        ~Date()
        {

        }

        std::string time_str_;
        time_t timestamp_;
        int year_;
        int month_;
        int day_;
        int hour_;
        int min_;
        int sec_;
    };
    





}