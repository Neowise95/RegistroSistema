// RedOptimizadaIA/src/modules/Server.ned
//
// Define el módulo simple para el Servidor.
// Este módulo alojará el algoritmo de IA para el control y optimización de la red.
//

package redoptimizadaia.modules;

simple Server
{
    parameters:
        @display("i=device/server"); // Icono para la GUI de OMNeT++
    gates:
        inout port; // Puerta para conectarse al router
}
