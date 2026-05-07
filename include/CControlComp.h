/**
 * @file   CControlComp.h
 * @brief  Regelungs-Thread (Producer).
 *
 *  Stand A.4 - Hardware-Ansteuerung:
 *      - haelt eine eigene CBBBHardware-Instanz (Sensoren + Motor)
 *      - in init():  enableMotor()
 *      - in run():   fetchValues() pro Zyklus + setTorque(0) (Platzhalter)
 *      - bei Exit:   disableMotor() fuer sichere Abschaltung
 */
#ifndef CCONTROL_COMP_H
#define CCONTROL_COMP_H

#include <cstdint>

#include "IRunnable.h"
#include "CBBBHardware.h"
#include "CIMUData.h"

class CControlComp : public IRunnable
{
public:
    CControlComp() = default;
    ~CControlComp() override = default;

    // IRunnable
    void init() override;
    void run()  override;

private:
    CBBBHardware mHardware;

    // Sensor-Rohwerte des aktuellen Zyklus (werden in run() gefuellt).
    uint16_t  mAdcRaw      = 0;
    CIMUData  mSensor1Raw  {};
    CIMUData  mSensor2Raw  {};
};

#endif // CCONTROL_COMP_H
