/**
 * @file   CCycleTimer.h
 * @brief  Periodischer Timer fuer harte Echtzeit-Schleifen.
 *
 *  Verwendet CLOCK_MONOTONIC und clock_nanosleep() mit TIMER_ABSTIME.
 *  Vorteil gegenueber "sleep_for(period)": die Deadline wird absolut
 *  fortgeschrieben -> keine Drift, auch wenn ein Schleifendurchlauf mal
 *  laenger gedauert hat.
 *
 *  Verwendung:
 *      CCycleTimer timer(20'000'000); // 20 ms in Nanosekunden
 *      timer.start();
 *      while (run) {
 *          // ... Arbeit (Sensor lesen, regeln, Motor stellen) ...
 *          timer.waitForNextCycle();
 *      }
 */
#ifndef CCYCLE_TIMER_H
#define CCYCLE_TIMER_H

#include <cstdint>
#include <time.h>

class CCycleTimer
{
public:
    explicit CCycleTimer(int64_t periodNs);

    // Setzt den ersten Deadline-Zeitpunkt = jetzt + periode.
    void start();

    // Schlaeft bis zur naechsten Deadline und schreibt sie weiter.
    // Berechnet ausserdem den Jitter (wie spaet kamen wir an?).
    void waitForNextCycle();

    // Aktuelle CLOCK_MONOTONIC-Zeit in Mikrosekunden.
    // Diesen Zeitstempel schicken wir spaeter mit den Daten an die GUI.
    int64_t nowMicroseconds() const;

    // Letzter Jitter in Mikrosekunden (positiv = wir waren zu spaet dran).
    int64_t lastJitterUs() const { return mLastJitterNs / 1000; }

    // Konfigurierte Periode in Nanosekunden.
    int64_t periodNs() const { return mPeriodNs; }

private:
    int64_t  mPeriodNs;
    timespec mNextDeadline;
    int64_t  mLastJitterNs;
};

#endif // CCYCLE_TIMER_H
