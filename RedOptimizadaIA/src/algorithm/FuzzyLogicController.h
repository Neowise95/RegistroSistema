// RedOptimizadaIA/src/algorithm/FuzzyLogicController.h
//
// Define la interfaz para el controlador de Lógica Difusa.
// Esta clase encapsulará el algoritmo de IA para optimizar la red.
//

#ifndef __REDOPTIMIZADAIA_FUZZYLOGICCONTROLLER_H_
#define __REDOPTIMIZADAIA_FUZZYLOGICCONTROLLER_H_

#include <omnetpp.h>

/**
 * @brief Implementa un controlador de lógica difusa para la optimización de la red.
 *
 * Esta clase toma métricas de red como latencia, ancho de banda y rendimiento,
 * y utiliza un conjunto de reglas difusas para calcular una acción de control,
 * como un nivel de congestión o una puntuación de calidad de servicio.
 */
class FuzzyLogicController {
private:
    // Estructuras para representar los conjuntos difusos (ej. "Bajo", "Medio", "Alto")
    // y el grado de pertenencia a cada uno.
    double latencyMembership[3]; // Bajo, Medio, Alto
    double bandwidthMembership[3]; // Bajo, Medio, Alto
    double throughputMembership[3]; // Bajo, Medio, Alto

    // Métodos privados para las etapas de la lógica difusa
    void fuzzify(double latency, double bandwidth, double throughput);
    double applyRules();
    double defuzzify(double ruleOutput);

public:
    /**
     * @brief Constructor
     */
    FuzzyLogicController();

    /**
     * @brief Evalúa las métricas de la red y devuelve un valor de control.
     *
     * @param latency Latencia actual de la red.
     * @param bandwidth Ancho de banda disponible actual.
     * @param throughput Rendimiento actual.
     * @return Un valor 'crisp' (concreto) que representa la acción de control.
     */
    double evaluate(double latency, double bandwidth, double throughput);
};

#endif // __REDOPTIMIZADAIA_FUZZYLOGICCONTROLLER_H_
