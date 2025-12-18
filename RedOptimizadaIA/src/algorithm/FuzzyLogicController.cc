// RedOptimizadaIA/src/algorithm/FuzzyLogicController.cc
//
// Implementación del controlador de Lógica Difusa.
//

#include "FuzzyLogicController.h"
#include <algorithm> // Para std::min y std::max

// Constructor
FuzzyLogicController::FuzzyLogicController() {
    // Inicializar arrays de membresía si es necesario
}

// Método principal que ejecuta el proceso de lógica difusa
double FuzzyLogicController::evaluate(double latency, double bandwidth, double throughput) {
    // 1. Fuzzificar las entradas
    fuzzify(latency, bandwidth, throughput);

    // 2. Aplicar las reglas de inferencia
    double ruleOutput = applyRules();

    // 3. Defuzzificar la salida para obtener un valor concreto
    double crispOutput = defuzzify(ruleOutput);

    return crispOutput;
}

/**
 * @brief Fuzzifica las entradas nítidas (crisp) a valores difusos.
 *
 * Utiliza funciones de membresía triangulares simples para determinar el grado de
 * pertenencia de cada métrica a los conjuntos "Bajo", "Medio" y "Alto".
 */
void FuzzyLogicController::fuzzify(double latency, double bandwidth, double throughput) {
    // Lógica de Fuzzificación para Latencia (ej. en ms)
    // Bajo: < 20, Medio: 10-50, Alto: > 40
    latencyMembership[0] = std::max(0.0, 1.0 - latency / 20.0);
    latencyMembership[1] = (latency > 10 && latency < 50) ? (1.0 - abs(latency - 30.0) / 20.0) : 0.0;
    latencyMembership[2] = std::max(0.0, (latency - 40.0) / 40.0);

    // Lógica de Fuzzificación para Ancho de Banda (ej. en Mbps)
    // Bajo: < 30, Medio: 20-80, Alto: > 70
    bandwidthMembership[0] = std::max(0.0, 1.0 - bandwidth / 30.0);
    bandwidthMembership[1] = (bandwidth > 20 && bandwidth < 80) ? (1.0 - abs(bandwidth - 50.0) / 30.0) : 0.0;
    bandwidthMembership[2] = std::max(0.0, (bandwidth - 70.0) / 30.0);

    // Lógica de Fuzzificación para Rendimiento (ej. en Mbps)
    // Bajo: < 30, Medio: 20-80, Alto: > 70
    throughputMembership[0] = std::max(0.0, 1.0 - throughput / 30.0);
    throughputMembership[1] = (throughput > 20 && throughput < 80) ? (1.0 - abs(throughput - 50.0) / 30.0) : 0.0;
    throughputMembership[2] = std::max(0.0, (throughput - 70.0) / 30.0);
}

/**
 * @brief Aplica la base de reglas difusas.
 *
 * Utiliza el operador 'min' para la conjunción (AND) y 'max' para la disyunción (OR)
 * entre las reglas. El resultado es un valor agregado que representa la "calidad de la red".
 *
 * Salida: Baja (mala calidad), Media (regular), Alta (buena calidad)
 */
double FuzzyLogicController::applyRules() {
    // Definimos 3 niveles de calidad de red de salida: Mala, Regular, Buena
    double quality[3] = {0.0, 0.0, 0.0};

    // --- REGLAS PARA CALIDAD MALA ---
    // Si la latencia es Alta O el ancho de banda es Bajo
    double rule1_strength = std::max(latencyMembership[2], bandwidthMembership[0]);
    quality[0] = std::max(quality[0], rule1_strength);

    // --- REGLAS PARA CALIDAD REGULAR ---
    // Si la latencia es Media Y el ancho de banda es Medio
    double rule2_strength = std::min(latencyMembership[1], bandwidthMembership[1]);
    quality[1] = std::max(quality[1], rule2_strength);

    // --- REGLAS PARA CALIDAD BUENA ---
    // Si la latencia es Baja Y el ancho de banda es Alto Y el rendimiento es Alto
    double rule3_strength = std::min({latencyMembership[0], bandwidthMembership[2], throughputMembership[2]});
    quality[2] = std::max(quality[2], rule3_strength);

    // Por simplicidad, este ejemplo devuelve un único valor agregado, pero una implementación
    // completa pasaría el vector 'quality' a la etapa de defuzzificación.
    // Aquí, combinamos los resultados para devolver un valor único para la defuzzificación.
    return (quality[0] * 0.2) + (quality[1] * 0.5) + (quality[2] * 0.8);
}

/**
 * @brief Convierte el resultado difuso en un valor de control nítido.
 *
 * Este es un método de defuzzificación muy simplificado (media ponderada).
 * Un método más robusto sería el del Centro de Gravedad.
 */
double FuzzyLogicController::defuzzify(double ruleOutput) {
    // El valor de ruleOutput ya es un valor ponderado entre 0.2 (malo) y 0.8 (bueno).
    // Lo normalizamos a una escala de 0 a 10 para representar la "puntuación de calidad de la red".
    return ruleOutput * 10.0;
}
