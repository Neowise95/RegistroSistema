// RedOptimizadaIA/src/modules/Switch.ned
//
// Define el módulo simple para un Switch.
// Este módulo reenviará paquetes a través de sus puertos basándose en una tabla de enrutamiento (lógica a implementar en C++).
//

package redoptimizadaia.modules;

simple Switch
{
    parameters:
        @display("i=device/switch"); // Icono para la GUI de OMNeT++
    gates:
        inout port[]; // Vector de puertas para conectar múltiples dispositivos (PCs y Router)
}
