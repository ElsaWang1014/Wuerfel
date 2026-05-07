/**
 * @file   CCommComp.cpp
 * @brief  Implementierung des Kommunikations-Threads (Consumer).
 *
 *  Ablauf:
 *      1. init():  TCP-Server initialisieren (Port = Cube::TCP_PORT).
 *      2. run() :
 *           a) Auf GUI-Verbindung warten (waitForClient mit kurzem Timeout
 *              in der Schleife, damit gRunVar regelmaessig geprueft wird).
 *           b) Konsum-Schleife: getContent() blockiert auf der Container-
 *              Semaphore. Sobald die ControlComp signalReader() ruft,
 *              wird der aktuelle Container-Snapshot kopiert und per TCP
 *              an die GUI verschickt.
 *
 *  Anmerkungen:
 *      - getContent() kann auch beim sauberen Shutdown wiederkehren
 *        (Main ruft signalReader()), darum nach jedem Wakeup gRunVar
 *        nochmal pruefen.
 *      - Bricht die Verbindung zur GUI weg (transmitMessage == false),
 *        beenden wir den Thread sauber.
 */
#include "CCommComp.h"
#include "AppGlobal.h"
#include "CContent.h"
#include "CubeConstants.h"
#include "CErrorReporter.h"

#include <iostream>

namespace
{
    constexpr size_t kClientWaitTimeoutSec = 2;   // Polling-Intervall fuer Client-Wait
}

void CCommComp::init()
{
    std::cout << "[CommComp] init" << std::endl;
    if (!mServer.init())
    {
        REPORT_ERROR("CServer::init() fehlgeschlagen!");
        AppGlobal::gRunVar.store(false);
        return;
    }
    std::cout << "[CommComp] Server bereit auf TCP-Port "
              << Cube::TCP_PORT << std::endl;
}

void CCommComp::run()
{
    std::cout << "[CommComp] run started" << std::endl;
    std::cout << "[CommComp] Warte auf Verbindung der Python-GUI..." << std::endl;

    // ---- 1) Auf GUI-Verbindung warten ----
    // Wir nehmen einen kurzen Timeout, damit ein vorzeitiges Beenden
    // (gRunVar = false) nicht blockiert.
    bool connected = false;
    while (AppGlobal::gRunVar.load() && !connected)
    {
        if (mServer.waitForClient(kClientWaitTimeoutSec))
        {
            connected = true;
            std::cout << "[CommComp] GUI verbunden" << std::endl;
        }
    }

    if (!AppGlobal::gRunVar.load())
    {
        std::cout << "[CommComp] Abbruch vor Client-Verbindung" << std::endl;
        return;
    }

    // ---- 2) Konsum-Schleife ----
    while (AppGlobal::gRunVar.load())
    {
        CContent content;

        // Blockiert auf der internen Container-Semaphore.
        // Wird signalReader() von ControlComp oder Main aufgerufen,
        // kommen wir hier raus.
        if (!AppGlobal::gContainer.getContent(true, content))
        {
            continue;  // Spurious wakeup
        }

        // Nach dem Aufwachen erneut pruefen, ob wir noch laufen sollen
        // (Main weckt uns beim Shutdown bewusst auf).
        if (!AppGlobal::gRunVar.load())
        {
            break;
        }

        // ---- 3) Daten an die GUI versenden ----
        if (!mServer.transmitMessage(content))
        {
            REPORT_ERROR("transmitMessage() fehlgeschlagen -> Verbindung verloren");
            break;  // GUI hat sich getrennt -> Thread beenden
        }
    }

    std::cout << "[CommComp] run ended" << std::endl;
}
