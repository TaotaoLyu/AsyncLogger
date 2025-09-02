#pragma once

#include <vector>
#include <string>

namespace fastlog
{

    const int g_size = 1024;
    class AsyncBuffer
    {
    public:
        AsyncBuffer(size_t capacity)
            : capacity_(capacity), pos_(0)
        {
            buffer_.resize(capacity);
        }
        void write(const std::string &logcontent)
        {
            for (auto ch : logcontent)
                buffer_[pos_++] = ch;
        }
        size_t writeAblesize()
        {
            return capacity_ - pos_;
        }
        size_t readAblesize()
        {
            return pos_;
        }
        void swap(AsyncBuffer &buf)
        {
            buffer_.swap(buf.buffer_);
            std::swap(pos_, buf.pos_);
            std::swap(capacity_, buf.capacity_);
        }
        void toBeenough(size_t sz) // 可以进行优化 todo
        {
            buffer_.resize(sz);
            capacity_ = sz;
        }
        size_t getCapacity()
        {
            return capacity_;
        }
        bool isEmpty()
        {
            return pos_ == 0;
        }
        char *Begin()
        {
            return buffer_.data(); // 转换成类似字符指针的形式
        }
        void reset()
        {
            pos_ = 0;
        }

    private:
        std::vector<char> buffer_;
        size_t pos_;
        size_t capacity_;
    };

} // namespace fastlog