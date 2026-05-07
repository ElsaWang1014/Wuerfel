/**
 * @file   AppGlobal.h
 * @brief  Globale Objekte und Steuer-Flags der Wuerfel-Anwendung.
 *         Hier werden der gemeinsame Container (Producer/Consumer) und die
 *         Run-Flag deklariert, die von Main, ControlComp und CommComp
 *         gemeinsam benutzt werden.
 */
#ifndef APP_GLOBAL_H
#define APP_GLOBAL_H

#include <atomic>
#include "CContainer.h"

namespace AppGlobal
{
    // Globaler Container fuer Producer (ControlComp) -> Consumer (CommComp).
    // Die Semaphore steckt bereits im Container drin (siehe CContainer.cpp).
    extern CContainer gContainer;

    // Run-Flag. true  = Threads laufen weiter
    //           false = Threads sollen sich beim naechsten Tick beenden.
    extern std::atomic<bool> gRunVar;
}

#endif // APP_GLOBAL_H
