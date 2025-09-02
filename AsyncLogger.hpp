#pragma once
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

#include "Level.hpp"
#include "Message.hpp"
#include "AsyncWorker.hpp"
#include "LogFlush.hpp"
#include "AsyncBuffer.hpp"

namespace fastlog
{
    // 提供接受信息的接口, 把信息转换成打印的字符串, 把字符串推送给worker
    class AsyncLogger
    {
    public:
        AsyncLogger(const std::string &name, size_t buffer_size, AsyncType asynctype, std::vector<std::shared_ptr<LogFlush>> &flushs_arr)
            : name_(name),
              flushs_arr_(flushs_arr),
              async_worker_(
                  std::bind(&AsyncLogger::WorkerFlush, this, std::placeholders::_1),
                  buffer_size, AsyncType::ASYNC_SAFE)
        {
        }
        ~AsyncLogger()
        {
            // async_worker_.~AsyncWorker();
            async_worker_.Release_sup();
            printf("~AsyncLogger\n");
            // exit(1);
        }

        void DEBUG(const std::string &filename, size_t line, const std::string &format, ...)
        {
            va_list ap;
            va_start(ap, format);
            char *content = nullptr;
            // 这里不太安全
            int ret = vasprintf(&content, format.c_str(), ap);
            if (ret == -1 || !ret)
            {
                printf("vasprintf error,line:%d,filename:%s", __LINE__, __FILE__);
                return;
            }
            Message mes(name_, LEVEL::DEBUG, filename, line, content);
            va_end(ap);
            free(content);
            serialize(mes.getMessage());
        }
        // 推送给worker
        // push to backup server ... todo
        void serialize(const std::string &logcontent)
        {
            async_worker_.Push(logcontent);
        }
        // 告诉worker,如何刷新
        void WorkerFlush(AsyncBuffer &asyncbuffer)
        {
            for (auto &e : flushs_arr_)
            {
                e->Flush(asyncbuffer.Begin(), asyncbuffer.readAblesize());
            }
        }

    private:
        AsyncWorker async_worker_;
        std::string name_;
        std::vector<std::shared_ptr<LogFlush>> flushs_arr_;
    };

    class AsyncLoggerBuilder
    {
    public:
        AsyncLoggerBuilder()
            : name_(std::string("logger")),
              buffer_size_(1024),
              asynctype_(ASYNC_SAFE)
        {
        }
        void BuidLoggerName(const std::string &name)
        {
            name_ = name;
        }
        template <class FlushType, class... Args>
        void BuidLoggerFlush(Args &&...args)
        {
            flushs_arr_.push_back(
                LogFlashFactory::CreatFlush<FlushType>(std::forward<Args>(args)...));
        }

        void BuidLoggerBuffer(size_t buffer_size)
        {
            if (buffer_size <= 0)
                return;
            buffer_size_ = buffer_size;
        }
        void BuildLoggerType(AsyncType asynctype)
        {
            asynctype = asynctype_;
        }
        std::shared_ptr<AsyncLogger> Buid()
        {
            if (buffer_size_ == 0)
                return nullptr;

            if (flushs_arr_.empty())
                BuidLoggerFlush<StdoutFlush>();
            return std::make_shared<AsyncLogger>(name_, buffer_size_, asynctype_, flushs_arr_);
        }
        ~AsyncLoggerBuilder()
        {
            printf("~AsyncLoggerBuilder\n");
        }

    private:
        std::string name_;
        std::vector<std::shared_ptr<LogFlush>> flushs_arr_;
        size_t buffer_size_;
        AsyncType asynctype_;
    };

} // namespace fastlog
