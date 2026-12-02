#ifndef PROJECTSKYLAKE_CLOCK_H
#define PROJECTSKYLAKE_CLOCK_H

#include <chrono>

// Provides injectable wall-clock and monotonic time sources.
class IClock {
public:
    // Allows destruction through the base interface.
    virtual ~IClock() = default;
    // Returns wall-clock time at second precision.
    virtual std::chrono::sys_seconds wall_now() const = 0;
    // Returns a monotonic timestamp for measuring elapsed time.
    virtual std::chrono::steady_clock::time_point steady_now() const = 0;
};

#endif //PROJECTSKYLAKE_CLOCK_H
