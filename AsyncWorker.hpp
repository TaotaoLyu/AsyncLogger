#pragma once

#include <string>
#include <unistd.h>
#include <condition_variable>
#include <functional>
#include <semaphore.h>
#include <thread>
#include "AsyncBuffer.hpp"

namespace fastlog
{
    enum AsyncType
    {
        ASYNC_SAFE,
        ASYNC_UNSAFE
    };

    using func_t = std::function<void(AsyncBuffer &)>;
    class AsyncWorker
    {
    public:
        AsyncWorker(func_t callback, size_t buffer_capacity, AsyncType async_type)
            : callback_(callback),
              producer_buffer_(buffer_capacity),
              consumer_buffer_(buffer_capacity),
              async_type_(async_type),
              stop_(false),
              thread_(std::bind(&AsyncWorker::ThreadEntry, this))
        {
        }
        bool Push(const std::string &logcontent)
        {
            if (stop_)
                return false;

            // 检测长度
            //  如果最大长度都装不下一条日志，必须扩容
            std::unique_lock<std::mutex> lockguard(pmutex_);
            if (producer_buffer_.getCapacity() < logcontent.size())
            {
                producer_buffer_.toBeenough(logcontent.size());
            }
            // buffer容量不够且是安全模式必须等待
            if (producer_buffer_.writeAblesize() < logcontent.size() &&
                async_type_ == AsyncType::ASYNC_SAFE)
            {
                producer_cond_.wait(lockguard);
            }
            // buffer容量不够但不是安全模式,主动扩容
            if (producer_buffer_.writeAblesize() < logcontent.size() &&
                async_type_ != AsyncType::ASYNC_SAFE)
            {
                producer_buffer_.toBeenough(logcontent.size());
            }

            // 满足条件写入
            producer_buffer_.write(logcontent);
            consumer_cond_.notify_one();

            return true;
        }
        void ThreadEntry()
        {
            // thread_.detach();

            while (true)
            {

                {
                    std::unique_lock<std::mutex> lockguard(pmutex_);
                    if (producer_buffer_.isEmpty())
                    {
                        if (stop_)
                            break;
                        consumer_cond_.wait(lockguard);
                    }
                    producer_buffer_.swap(consumer_buffer_);
                    producer_cond_.notify_one();
                }
                // 写入文件
                //  printf()
                // 把这个抽离出来
                // write(1, consumer_buffer_.Begin(), consumer_buffer_.readAblesize());
                callback_(consumer_buffer_);

                consumer_buffer_.reset();
            }
        }
        void CloseThread()
        {
            if (!stop_)
            {
                std::unique_lock<std::mutex> lockguard(pmutex_);
                stop_ = true;
                consumer_cond_.notify_one();
            }
        }
        void Release_sup()
        {
            CloseThread();
            thread_.join();
            printf("thread join success\n");
        }

    private:
    private:
        func_t callback_;
        AsyncBuffer producer_buffer_;
        AsyncBuffer consumer_buffer_;
        AsyncType async_type_;
        std::condition_variable producer_cond_;
        std::condition_variable consumer_cond_;
        std::mutex pmutex_;
        std::thread thread_;
        bool stop_;
    };

} // namespace fastlog