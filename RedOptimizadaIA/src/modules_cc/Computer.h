// RedOptimizadaIA/src/modules_cc/Computer.h
//
// Define la clase C++ para el módulo Computer.
//

#ifndef __REDOPTIMIZADAIA_COMPUTER_H_
#define __REDOPTIMIZADAIA_COMPUTER_H_

#include <omnetpp.h>

using namespace omnetpp;

class Computer : public cSimpleModule
{
  private:
    cMessage *sendEvent; // Temporizador para el envío de paquetes
    int sequenceNumber;  // Número de secuencia para los paquetes enviados
    int destAddress;     // Dirección del servidor de destino

  protected:
    // El framework de OMNeT++ llama a estos métodos en etapas clave de la simulación.
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

  public:
    // Destructor
    virtual ~Computer();
};

#endif // __REDOPTIMIZADAIA_COMPUTER_H_
