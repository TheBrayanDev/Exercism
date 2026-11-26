#include "gigasecond.h"

namespace gigasecond {

// TODO: add your solution here

boost::posix_time::ptime advance(const boost::posix_time::ptime &t)
{
    return t + boost::posix_time::seconds(1000000000);
}

} // namespace gigasecond
