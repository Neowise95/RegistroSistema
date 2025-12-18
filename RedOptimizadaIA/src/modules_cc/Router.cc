// RedOptimizadaIA/src/modules_cc/Router.cc
//
// Implementación de la lógica para el módulo Router.
//

#include "Router.h"
#include "../messages/Packet_m.h"

// Registrar el módulo en OMNeT++
Define_Module(Router);

void Router::initialize()
{
    EV << "Router: inicializado.\n";
}

void Router::handleMessage(cMessage *msg)
{
    // Convertir el mensaje genérico a nuestro tipo de paquete.
    Packet *pkt = check_and_cast<Packet *>(msg);

    // Obtener el índice del puerto de llegada.
    int inputGateId = pkt->getArrivalGate()->getIndex();

    EV << "Router: paquete recibido en el puerto " << inputGateId << ".\n";

    // Incrementar el contador de saltos del paquete.
    pkt->setHopCount(pkt->getHopCount() + 1);

    // Determinar el puerto de salida basándose en el puerto de entrada.
    int outputGateId = -1;
    if (inputGateId == 0) {
        // Paquete llegó desde el switch (LAN), reenviar al servidor.
        outputGateId = 1;
        EV << "Router: reenviando paquete de la LAN al servidor (puerto 1).\n";
    }
    else if (inputGateId == 1) {
        // Paquete llegó desde el servidor, reenviar a la LAN.
        outputGateId = 0;
        EV << "Router: reenviando paquete del servidor a la LAN (puerto 0).\n";
    }
    else {
        // Esto no debería ocurrir en nuestra topología.
        EV_ERROR << "Router: paquete recibido en un puerto inesperado (" << inputGateId << "). Descartando.\n";
        delete pkt;
        return;
    }

    // Enviar el paquete por el puerto de salida determinado.
    send(pkt, "port$o", outputGateId);
}
