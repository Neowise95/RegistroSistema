// RedOptimizadaIA/src/network/RedCompleta.ned
//
// Define la red completa, conectando todos los sub-módulos.
// Esta es la topología que se instanciará en la simulación.
//

package redoptimizadaia.network;

import redoptimizadaia.modules.Computer;
import redoptimizadaia.modules.Switch;
import redoptimizadaia.modules.Router;
import redoptimizadaia.modules.Server;

network RedCompleta
{
    parameters:
        int numComputers = 5; // Número de computadoras en la red
        @display("bgb=800,600"); // Tamaño del lienzo de la GUI

    types:
        // Definimos un canal estándar para la LAN con un datarate de 100Mbps y un delay de 100 microsegundos.
        channel LanChannel extends ned.DatarateChannel {
            datarate = 100Mbps;
            delay = 100us;
        }

    submodules:
        computer[numComputers]: Computer {
            @display("p=100,200,row,120");
        }
        myswitch: Switch {
            @display("p=400,200");
        }
        myrouter: Router {
            @display("p=550,200");
        }
        server: Server {
            @display("p=700,200");
        }

    connections:
        // Conectar cada computadora a un puerto del switch
        for i=0..numComputers-1 {
            computer[i].port <--> LanChannel <--> myswitch.port[i];
        }

        // Conectar el switch al router (usando el siguiente puerto disponible del switch)
        myswitch.port[numComputers] <--> LanChannel <--> myrouter.port[0];

        // Conectar el router al servidor
        myrouter.port[1] <--> LanChannel <--> server.port;
}
