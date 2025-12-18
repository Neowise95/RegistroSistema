// RedOptimizadaIA/src/modules_cc/Server.h
//
// Define la clase C++ para el módulo Server.
//

#ifndef __REDOPTIMIZADAIA_SERVER_H_
#define __REDOPTIMIZADAIA_SERVER_H_

#include <omnetpp.h>
#include "../algorithm/FuzzyLogicController.h"

using namespace omnetpp;

class Server : public cSimpleModule
{
  private:
    // Controlador de IA
    FuzzyLogicController *fuzzyController;

    // Temporizador para el cálculo periódico de métricas
    cMessage *metricTimer;

    // Variables para el cálculo de throughput
    long totalBitsReceived;
    simtime_t lastMetricCalculationTime;
    double currentThroughput; // en bps
    double currentBandwidth;  // en bps

    // Señales y estadísticas para OMNeT++
    cHistogram latencyStats;
    cOutVector latencyVector;
    cOutVector throughputVector; // Para registrar el throughput a lo largo del tiempo

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override; // Se llama al final de la simulación para reportar estadísticas

  public:
    // Destructor
    virtual ~Server();
};

#endif // __REDOPTIMIZADAIA_SERVER_H_
