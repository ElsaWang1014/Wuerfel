/**
 * @file   CCommComp.h
 * @brief  Kommunikations-Thread (Consumer).
 *
 *  Stand A.5:
 *      - haelt eine eigene CServer-Instanz (TCP-Server auf Cube::TCP_PORT)
 *      - in init():  Server initialisieren
 *      - in run():   auf GUI-Verbindung warten, dann Container lesen
 *                    und ueber TCP an die Python-GUI schicken
 */
#ifndef CCOMM_COMP_H
#define CCOMM_COMP_H

#include "IRunnable.h"
#include "CServer.h"

class CCommComp : public IRunnable
{
public:
    CCommComp() = default;
    ~CCommComp() override = default;

    // IRunnable
    void init() override;
    void run()  override;

private:
    CServer mServer;
};

#endif // CCOMM_COMP_H
