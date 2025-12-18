// RedOptimizadaIA/src/modules_cc/Computer.cc
//
// Implementación de la lógica para el módulo Computer.
//

#include "Computer.h"
#include "../messages/Packet_m.h" // OMNeT++ genera este archivo a partir de Packet.msg

// Registra este módulo en la factoría de OMNeT++ para que pueda ser instanciado
// desde los archivos .ned.
Define_Module(Computer);

void Computer::initialize()
{
    // Leer la dirección del servidor de destino desde el archivo de configuración .ini.
    // El método par() busca un parámetro con el nombre "destAddress" en el omnetpp.ini.
    destAddress = par("destAddress");
    sequenceNumber = 0;

    // Crear el evento/mensaje que actuará como nuestro temporizador para enviar paquetes.
    sendEvent = new cMessage("sendEvent");

    // Programar el primer envío.
    scheduleAt(simTime() + uniform(0.0, 1.0), sendEvent);
}

void Computer::handleMessage(cMessage *msg)
{
    // Primero, verificar si el mensaje es nuestro temporizador.
    if (msg == sendEvent) {
        // Es hora de generar y enviar un nuevo paquete.
        EV << "Computer " << getIndex() << ": generando y enviando nuevo paquete hacia " << destAddress << ".\n";

        // Crear un nuevo paquete.
        Packet *pkt = new Packet("dataPacket");
        pkt->setSourceAddress(getIndex());
        pkt->setDestinationAddress(destAddress); // Usar la dirección leída desde el .ini
        pkt->setHopCount(0);
        pkt->setCreationTime(simTime());

        // Enviar el paquete a través de nuestra puerta de salida.
        send(pkt, "port");

        // Programar el próximo envío. Usamos una distribución exponencial para simular
        // la llegada de paquetes de manera más realista (intervalos de tiempo variables).
        scheduleAt(simTime() + exponential(1.0), sendEvent);

    } else {
        // Si el mensaje no es nuestro temporizador, debe ser un paquete que hemos recibido.
        // Una computadora también puede recibir paquetes (ej. respuestas del servidor).
        EV << "Computer " << getIndex() << ": paquete recibido, procesando.\n";
        // Por ahora, simplemente eliminamos el paquete recibido para liberar memoria.
        delete msg;
    }
}

Computer::~Computer()
{
    // Es una buena práctica cancelar y eliminar los eventos pendientes en el destructor
    // para evitar problemas si la simulación termina inesperadamente.
    cancelAndDelete(sendEvent);
}
