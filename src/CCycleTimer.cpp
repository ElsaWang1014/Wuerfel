/**
 * @file   CCycleTimer.cpp
 * @brief  Implementierung des periodischen Timers.
 */
#include "CCycleTimer.h"

#include <errno.h>

namespace
{
    constexpr int64_t NS_PER_SEC = 1'000'000'000LL;

    // Hilfsfunktion: addiert Nanosekunden auf einen timespec.
    inline void addNs(timespec& ts, int64_t ns)
    {
        ts.tv_nsec += static_cast<long>(ns % NS_PER_SEC);
        ts.tv_sec  += static_cast<time_t>(ns / NS_PER_SEC);
        if (ts.tv_nsec >= NS_PER_SEC)
        {
            ts.tv_nsec -= NS_PER_SEC;
            ts.tv_sec  += 1;
        }
    }

    // Hilfsfunktion: Differenz (later - earlier) in Nanosekunden.
    inline int64_t diffNs(const timespec& later, const timespec& earlier)
    {
        return (static_cast<int64_t>(later.tv_sec)  - static_cast<int64_t>(earlier.tv_sec)) * NS_PER_SEC
             + (static_cast<int64_t>(later.tv_nsec) - static_cast<int64_t>(earlier.tv_nsec));
    }
}

CCycleTimer::CCycleTimer(int64_t periodNs)
    : mPeriodNs(periodNs)
    , mNextDeadline{0, 0}
    , mLastJitterNs(0)
{
}

void CCycleTimer::start()
{
    clock_gettime(CLOCK_MONOTONIC, &mNextDeadline);
    addNs(mNextDeadline, mPeriodNs);
}

void CCycleTimer::waitForNextCycle()
{
    // Schlaefen bis zur ABSOLUTEN Deadline.
    // Loop wegen moeglicher Signal-Unterbrechungen (EINTR).
    int rc;
    do
    {
        rc = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME,
                             &mNextDeadline, nullptr);
    } while (rc == EINTR);

    // Jitter messen: Wie spaet kamen wir gegenueber der Deadline an?
    timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    mLastJitterNs = diffNs(now, mNextDeadline);

    // Naechste Deadline = aktuelle Deadline + Periode.
    addNs(mNextDeadline, mPeriodNs);
}

int64_t CCycleTimer::nowMicroseconds() const
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<int64_t>(ts.tv_sec) * 1'000'000LL
         + static_cast<int64_t>(ts.tv_nsec) / 1000LL;
}
