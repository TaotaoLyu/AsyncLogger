#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <memory>
#include <sys/stat.h>
#include <sys/types.h>

namespace fastlog
{
    class LogFlush
    {
    public:
        LogFlush() = default;
        virtual void Flush(const char *data, size_t len) = 0;
        virtual ~LogFlush()
        {
            printf("~logflush\n");
        }
    };
    class StdoutFlush : public LogFlush
    {
    public:
        // 把数据写入标准输出
        virtual void Flush(const char *data, size_t len) override
        {
            printf("access stdoutflush\n");
            printf("len %d\n", len);

            std::cout.write(data, len);
            std::cout.flush();

            // 按照刷新的级别进行刷新
        }
    };

    class FileFlush : public LogFlush
    {
    public:
        FileFlush(const std::string &filename)
            : filename_(filename),
              fs_(filename_, std::ios_base::out | std::ios_base::app)
        {
        }
        void Flush(const char *data, size_t len) override
        {
            if (fs_.is_open())
            {
                fs_.write(data, len);
                if (!fs_.good())
                {
                    std::cerr << "write log file error" << std::endl;
                }

                fs_.flush();
            }

            // 按照刷新的级别进行刷新
        }
        ~FileFlush() override
        {
            if (fs_.is_open())
            {
                fs_.close();
            }
        }

    private:
        std::string filename_;
        std::fstream fs_;
    };
    class RollFileFLush : public LogFlush
    {
    public:
        RollFileFLush(const std::string &base_name, size_t max_size) // configure
            : base_name_(base_name),
              cur_size_(0),
              max_size_(max_size)
        {
            mkdir(base_name.c_str(),0755);
        }
        void Flush(const char *data, size_t len) override
        {
            InitLogFile();
            if (fs_.is_open())
            {
                fs_.write(data, len);
                if (!fs_.good())
                {
                    perror("write");
                }
                cur_size_+=len;
                fs_.flush();
            }
        }
        ~RollFileFLush()
        {
            fs_.close();
        }

    private:
        void InitLogFile()
        {
            if (!fs_.is_open() || cur_size_ >= max_size_)
            {
                if (fs_.is_open())
                    fs_.close();
                std::string filename = base_name_;
                filename += "/";
                Date d;
                filename += std::to_string(d.year_);
                filename += std::to_string(d.month_);
                filename += std::to_string(d.day_);
                filename += std::to_string(d.hour_);
                filename += std::to_string(d.min_);
                filename += std::to_string(d.sec_);
                filename += ".log";
                fs_.open(filename, std::ios_base::out | std::ios_base::app);

                cur_size_=0;
            }
        }

    private:
        std::string base_name_;
        size_t cur_size_;
        size_t max_size_;
        std::fstream fs_;
    };

    // 工厂模式
    class LogFlashFactory
    {
    public:
        template <class FlushType, class... Args>
        static std::shared_ptr<LogFlush> CreatFlush(Args &&...args)
        {
            return std::make_shared<FlushType>(std::forward<Args>(args)...);
        }
    };

} // namespace fastlog
