// RedOptimizadaIA/src/modules_cc/Server.cc
//
// Implementación de la lógica para el módulo Server.
//

#include "Server.h"
#include "../messages/Packet_m.h"

// Registrar el módulo en OMNeT++
Define_Module(Server);

void Server::initialize()
{
    fuzzyController = new FuzzyLogicController();
    EV << "Server: Controlador de Lógica Difusa inicializado.\n";

    // Inicializar variables para cálculo de métricas
    totalBitsReceived = 0;
    lastMetricCalculationTime = simTime();
    currentThroughput = 0;
    currentBandwidth = 100 * 1000 * 1000; // Capacidad del canal en bps (100Mbps)

    // Configurar estadísticas
    latencyStats.setName("TotalLatency");
    latencyVector.setName("LatencyOverTime");
    throughputVector.setName("ThroughputOverTime");

    // Iniciar el temporizador para el cálculo de métricas
    metricTimer = new cMessage("metricTimer");
    scheduleAt(simTime() + 1.0, metricTimer); // Calcular métricas cada segundo
}

void Server::handleMessage(cMessage *msg)
{
    if (msg == metricTimer) {
        // --- CÁLCULO PERIÓDICO DE MÉTRICAS ---
        simtime_t interval = simTime() - lastMetricCalculationTime;
        // Calcular throughput en bits por segundo (bps)
        currentThroughput = (interval == 0) ? 0 : (totalBitsReceived / interval.dbl());
        // Estimar ancho de banda disponible
        currentBandwidth = (100 * 1000 * 1000) - currentThroughput;

        EV << "Server: Cálculo de métricas: Throughput = " << (currentThroughput / 1e6) << " Mbps, "
           << "Ancho de Banda Disponible = " << (currentBandwidth / 1e6) << " Mbps.\n";

        // Registrar throughput
        throughputVector.record(currentThroughput / 1e6); // Registrar en Mbps

        // Reiniciar para el próximo intervalo
        totalBitsReceived = 0;
        lastMetricCalculationTime = simTime();
        scheduleAt(simTime() + 1.0, metricTimer); // Reprogramar el temporizador
    }
    else {
        // --- PROCESAMIENTO DE PAQUETES ---
        Packet *pkt = check_and_cast<Packet *>(msg);
        EV << "Server: paquete recibido de " << pkt->getSourceAddress() << ".\n";

        // Acumular bits para el cálculo de throughput
        totalBitsReceived += pkt->getBitLength();

        // Calcular latencia
        simtime_t latency = simTime() - pkt->getCreationTime();
        latencyStats.collect(latency);
        latencyVector.record(latency);

        // --- INVOCACIÓN DEL ALGORITMO DE IA ---
        // Usamos las métricas dinámicas (convertidas a Mbps para el controlador)
        double networkQualityScore = fuzzyController->evaluate(latency.dbl(), currentBandwidth / 1e6, currentThroughput / 1e6);
        EV << "Server: Puntuación de Calidad de la Red (evaluada por IA): " << networkQualityScore << " / 10.0\n";

        delete pkt;
    }
}

void Server::finish()
{
    EV << "Server: Fin de la simulación.\n";
    EV << "Estadísticas de Latencia:\n";
    EV << " - Media:    " << latencyStats.getMean() << "s\n";
    EV << " - Máxima:   " << latencyStats.getMax() << "s\n";
    EV << " - Mínima:   " << latencyStats.getMin() << "s\n";
    EV << " - Desv. Est.: " << latencyStats.getStddev() << "s\n";

    recordScalar("Latencia Media", latencyStats.getMean());
    recordScalar("Latencia Máxima", latencyStats.getMax());
    recordScalar("Latencia Mínima", latencyStats.getMin());
    recordScalar("Throughput Medio (Mbps)", throughputVector.getMean());
}

Server::~Server()
{
    cancelAndDelete(metricTimer);
    delete fuzzyController;
}
