#include <cstring>
#include <fastdds/config.hpp>
#include <fastdds/dds/log/Log.hpp>

int main() {
    if (std::strcmp(FASTDDS_VERSION_STR, "3.4.2") != 0) {
        return 1;
    }
    using eprosima::fastdds::dds::Log;
    Log::SetVerbosity(Log::Warning);
    if (Log::GetVerbosity() != Log::Warning) {
        return 2;
    }
    Log::KillThread();
    return 0;
}
