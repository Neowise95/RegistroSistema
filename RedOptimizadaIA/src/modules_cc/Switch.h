// RedOptimizadaIA/src/modules_cc/Switch.h
//
// Define la clase C++ para el módulo Switch.
//

#ifndef __REDOPTIMIZADAIA_SWITCH_H_
#define __REDOPTIMIZADAIA_SWITCH_H_

#include <omnetpp.h>
#include <map>

using namespace omnetpp;

class Switch : public cSimpleModule
{
  protected:
    // Tabla de reenvío: mapea una dirección de destino al índice del puerto de salida.
    std::map<int, int> forwardingTable;

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

#endif // __REDOPTIMIZADAIA_SWITCH_H_
