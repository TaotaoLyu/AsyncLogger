

#include <memory>
#include "AsyncLogger.hpp"

using namespace fastlog;

int main()
{
    // AsyncLogger logger("logger",1024,AsyncType::ASYNC_SAFE);

    std::unique_ptr<AsyncLoggerBuilder> loggerbuilder(new AsyncLoggerBuilder);
    loggerbuilder->BuidLoggerFlush<FileFlush>("1.log");

    loggerbuilder->BuidLoggerFlush<RollFileFLush>("RollLog",5);


    std::shared_ptr<AsyncLogger> logger(loggerbuilder->Buid());

    logger->DEBUG(__FILE__, __LINE__, "HELLO %d", 999);
    logger->DEBUG(__FILE__, __LINE__, "HELLO %s", "12");
    logger->DEBUG(__FILE__, __LINE__, "HELLO");
    // sleep(2);



    return 0;
}