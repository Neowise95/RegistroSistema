// RedOptimizadaIA/src/modules/Computer.ned
//
// Define el módulo simple para una computadora (Host).
// Este módulo generará y consumirá paquetes en la red.
//

package redoptimizadaia.modules;

simple Computer
{
    parameters:
        @display("i=device/pc"); // Icono para la GUI de OMNeT++
    gates:
        inout port; // Puerta de entrada/salida para conectarse a la red (al switch)
}
