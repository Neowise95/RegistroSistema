// RedOptimizadaIA/src/modules_cc/Switch.cc
//
// Implementación de la lógica para el módulo Switch.
//

#include "Switch.h"
#include "../messages/Packet_m.h"

// Registrar el módulo en OMNeT++
Define_Module(Switch);

void Switch::initialize()
{
    // La tabla de reenvío se inicializa vacía. El switch aprenderá
    // las rutas dinámicamente a medida que reciba paquetes.
    EV << "Switch: inicializado. La tabla de reenvío está vacía.\n";
}

void Switch::handleMessage(cMessage *msg)
{
    // Convertir el mensaje genérico a nuestro tipo de paquete.
    Packet *pkt = check_and_cast<Packet *>(msg);

    // Obtener la dirección de origen y el puerto de llegada.
    int sourceAddr = pkt->getSourceAddress();
    int destAddr = pkt->getDestinationAddress();
    int inputGateId = pkt->getArrivalGate()->getIndex();

    EV << "Switch: paquete recibido de la dirección " << sourceAddr << " en el puerto " << inputGateId
       << ", destinado a " << destAddr << ".\n";

    // --- FASE DE APRENDIZAJE ---
    // Registrar la dirección de origen en la tabla de reenvío asociada al puerto de llegada.
    // Si ya existe una entrada, se sobrescribirá (lo cual es correcto si un dispositivo se mueve).
    forwardingTable[sourceAddr] = inputGateId;
    EV << "Switch: aprendiendo que la dirección " << sourceAddr << " está en el puerto " << inputGateId << ".\n";

    // --- FASE DE REENVÍO ---
    // Buscar el puerto de salida para la dirección de destino.
    auto it = forwardingTable.find(destAddr);

    if (it != forwardingTable.end()) {
        // --- DESTINO CONOCIDO ---
        int outputGateId = it->second;
        EV << "Switch: destino " << destAddr << " es conocido. Reenviando al puerto " << outputGateId << ".\n";
        send(pkt, "port$o", outputGateId);
    }
    else {
        // --- DESTINO DESCONOCIDO: INUNDACIÓN (FLOODING) ---
        EV << "Switch: destino " << destAddr << " es desconocido. Inundando todos los puertos.\n";
        // Reenviar el paquete por todos los puertos excepto el de entrada.
        for (int i = 0; i < gateSize("port"); i++) {
            if (i != inputGateId) {
                Packet *copy = pkt->dup(); // Crear una copia para cada puerto de salida
                send(copy, "port$o", i);
            }
        }
        // El paquete original ya no es necesario, así que se elimina para liberar memoria.
        delete pkt;
    }
}
