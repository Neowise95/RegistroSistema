// RedOptimizadaIA/src/modules/Router.ned
//
// Define el módulo simple para un Router.
// Este módulo conectará la subred local (computadoras + switch) con el servidor.
//

package redoptimizadaia.modules;

simple Router
{
    parameters:
        @display("i=device/router"); // Icono para la GUI de OMNeT++
    gates:
        inout port[]; // Vector de puertas para conectar el switch y el servidor
}
