/**
 * @file   CControlComp.cpp
 * @brief  Implementierung des Regelungs-Threads (Producer).
 *
 *  Stand A.5:
 *      - init():  Motor einschalten
 *      - run():   pro 20-ms-Zyklus
 *                   * Sensorrohwerte holen (ADC, IMU1, IMU2)
 *                   * (TODO A.6/A.7) kalibrieren + Zustand schaetzen
 *                   * Drehmoment setzen (vorerst 0)
 *                   * Container fuellen + signalReader()
 *      - Exit:    Motor abschalten, Container nochmal signalisieren
 *
 *  Wichtig: writeData() blockiert NICHT. signalReader() blockiert auch nicht.
 *  Der Regelthread laeuft also immer mit voller Geschwindigkeit weiter,
 *  unabhaengig davon was die CommComp gerade tut.
 */
#include "CControlComp.h"
#include "AppGlobal.h"
#include "CCycleTimer.h"
#include "CubeConstants.h"
#include "CStateVectorData.h"
#include "CErrorReporter.h"

#include <iostream>
#include <cstdlib>

namespace
{
    constexpr int64_t kPeriodNs = 20'000'000LL;   // 20 ms (T_A)
}

void CControlComp::init()
{
    std::cout << "[ControlComp] init (T_A = 20 ms)" << std::endl;
    if (!mHardware.enableMotor())
    {
        REPORT_ERROR("enableMotor() fehlgeschlagen!");
        AppGlobal::gRunVar.store(false);
        return;
    }
    std::cout << "[ControlComp] Motor enabled" << std::endl;
}

void CControlComp::run()
{
    std::cout << "[ControlComp] run started" << std::endl;

    CCycleTimer timer(kPeriodNs);
    timer.start();

    // Zustandsvektor (in A.7 echt befuellt - hier vorerst Dummy = alles 0).
    CStateVectorData stateData{};

    int64_t maxJitterUs  = 0;
    int     cycleCounter = 0;

    while (AppGlobal::gRunVar.load())
    {
        // --- Zeitstempel des Zyklus (geht mit in den Container) ---
        const int64_t tNowUs = timer.nowMicroseconds();

        // --- 1) Sensorik auslesen ---
        if (!mHardware.fetchValues(mAdcRaw, mSensor1Raw, mSensor2Raw))
        {
            REPORT_ERROR("fetchValues() fehlgeschlagen");
            mHardware.setTorque(0.0f);
            timer.waitForNextCycle();
            continue;
        }

        // TODO A.6: Rohwerte mit Kalibrierpolynom in SI-Einheiten umrechnen
        // TODO A.7: Zustandsschaetzung + Komplementaerfilter -> stateData

        // --- 2) Stellgroesse setzen (Platzhalter: noch keine Regelung) ---
        const float torque = 0.0f;
        if (!mHardware.setTorque(torque))
        {
            REPORT_ERROR("setTorque() fehlgeschlagen");
        }

        // --- 3) Daten an die CommComp uebergeben ---
        // writeData() ist nicht blockierend. signalReader() weckt den
        // Consumer-Thread (Binary-Semaphore - mehrfache gives = ein give).
        AppGlobal::gContainer.writeData(tNowUs, mAdcRaw, torque,
                                        mSensor1Raw, mSensor2Raw, stateData);
        AppGlobal::gContainer.signalReader();

        // --- 4) Auf naechsten Tick warten ---
        timer.waitForNextCycle();

        // --- Jitter-Diagnose (alle 2 s) ---
        const int64_t jitterUs = timer.lastJitterUs();
        if (std::abs(jitterUs) > std::abs(maxJitterUs))
        {
            maxJitterUs = jitterUs;
        }
        if (++cycleCounter >= 100)
        {
            std::cout << "[ControlComp] max jitter: " << maxJitterUs << " us"
                      << "  ADC=" << mAdcRaw
                      << "  IMU1.wz=" << mSensor1Raw.mDotPhi
                      << "  IMU1.ax=" << mSensor1Raw.mDDotX
                      << std::endl;
            maxJitterUs  = 0;
            cycleCounter = 0;
        }
    }

    // --- Sichere Abschaltung des Motors ---
    if (!mHardware.disableMotor())
    {
        REPORT_ERROR("disableMotor() fehlgeschlagen!");
    }
    else
    {
        std::cout << "[ControlComp] Motor disabled" << std::endl;
    }

    std::cout << "[ControlComp] run ended" << std::endl;
}
