// RedOptimizadaIA/src/messages/Packet.msg
//
// Define la estructura del paquete que se utilizará en la simulación.
// OMNeT++ usará esta definición para generar automáticamente la clase C++ correspondiente.
//

cplusplus {{
#include <omnetpp.h>
}}

class cPacket;

//
// El paquete base para nuestro tráfico de red.
//
message Packet {
    int sourceAddress;      // Dirección del nodo de origen
    int destinationAddress; // Dirección del nodo de destino
    int hopCount = 0;       // Contador de saltos, inicializado a 0
    simtime_t creationTime; // Marca de tiempo de cuando el paquete fue creado
}
