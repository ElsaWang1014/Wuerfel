/**
 * @file   main.cpp
 * @brief  Einstiegspunkt der BBB-Wuerfel-Anwendung.
 *
 *  Stand A.3 - Multithread-Geruest mit Timing:
 *      1. CommComp-Thread starten (Consumer)
 *      2. ControlComp-Thread starten (Producer, T_A = 20 ms)
 *      3. Auf Tastatureingabe (Enter) im Hauptthread warten
 *      4. Run-Flag auf false setzen
 *      5. Container-Semaphore einmal freigeben, damit CommComp nicht
 *         in getContent() haengen bleibt
 *      6. Beide Threads sauber joinen, dann Programm beenden
 */
#include <iostream>
#include <string>

#include "AppGlobal.h"
#include "CControlComp.h"
#include "CCommComp.h"
#include "CThread.h"

int main()
{
    std::cout << "===== BBB Cube Application =====" << std::endl;
    std::cout << "Druecke ENTER, um die Anwendung zu beenden." << std::endl;

    // Komponenten + Threads anlegen
    CCommComp     commComp;
    CControlComp  controlComp;

    // CommComp wird zuerst gestartet (siehe Architekturdiagramm Abb. 2.2):
    // Sie soll bereit sein, bevor der Producer Daten erzeugt.
    CThread commThread   (&commComp,    CThread::PRIORITY_NORM);
    CThread controlThread(&controlComp, CThread::PRIORITY_HIGH);

    commThread.start();
    controlThread.start();

    // Hauptthread blockiert hier, bis der Benutzer Enter drueckt.
    std::string dummy;
    std::getline(std::cin, dummy);

    // ---- Sauberes Beenden ----
    std::cout << "[main] Stop angefordert -> Threads beenden..." << std::endl;
    AppGlobal::gRunVar.store(false);

    // Falls die CommComp gerade in getContent() blockiert, muessen wir die
    // Semaphore einmal freigeben, sonst wartet sie ewig.
    AppGlobal::gContainer.signalReader();

    controlThread.join();
    commThread.join();

    std::cout << "[main] Beendet. Bye." << std::endl;
    return 0;
}
