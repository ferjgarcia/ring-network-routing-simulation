#ifndef NET
#define NET

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>

using namespace omnetpp;

class Net: public cSimpleModule {
private:
    cOutVector hopCountVector;  // para graficar evolución
    cStdDev hopCountStats;      // para promedio y count
    int tablaRuteo[8];

public:
    Net();
    virtual ~Net();
protected:
    virtual void initialize();
    virtual void finish();
    virtual void handleMessage(cMessage *msg);
};

Define_Module(Net);

#endif /* NET */

Net::Net() {
}

Net::~Net() {
}

//Idea propuesta, utilizar ambas interfaces, es decir que el nodo[0] va a mandar un mensaje hello por la interfaz 0 y por la interfaz 1
// Cual elige?, la que tenga menor cantidad de saltos hacia el nodo destino que es el nodo[5]. 

void Net::initialize() {
    hopCountVector.setName("Hop Count");
    hopCountStats.setName("Hop Count Stats");

    //inicializamos la tabla de ruteo
    for (int i = 0; i < 2; i++) tablaRuteo[i] = -1;

    Packet *hello0 = new Packet("Hello");
    
    hello0->setIsHello(true);
    hello0->setHelloOrigen(getParentModule()->getIndex());
    hello0->setDestination(5);
    hello0->setHopCount(0);

    //hacemos un send para saber cual llega primero, fijandonos en la cantidad de saltos
    send(hello0, "toLnk$o", 0);

    //ahora para la interfaz 1
    Packet *hello1 = new Packet("Hello");

    hello1->setIsHello(true);
    hello1->setHelloOrigen(getParentModule()->getIndex());
    hello1->setDestination(5);
    hello1->setHopCount(0);

    send(hello1, "toLnk$o", 1);
}

void Net::finish() {
    recordScalar("Hop Count Mean", hopCountStats.getMean());
    recordScalar("Hop Count Total Packets", hopCountStats.getCount());
}

void Net::handleMessage(cMessage *msg) {

    // All msg (events) on net are packets
    Packet *pkt = (Packet *) msg;

    // If this node is the final destination, send to App
    if (pkt->getIsHello()) {
        if (pkt->getDestination() == this->getParentModule()->getIndex()) {
            //creamos el paquete echo, e inicializamos
            Packet *echo = new Packet("Echo");
            echo->setIsEcho(true);
            echo->setIsHello(false);
            echo->setDestination(pkt->getHelloOrigen());
            echo->setHopCount(pkt->getHopCount());
            echo->setHelloDestino(pkt->getDestination());

            // verificamos por cual interfaz vino
            int interfaz = pkt->arrivedOn("toLnk$i", 0) ? 0 : 1;
            send(echo, "toLnk$o", interfaz);
            delete pkt;
        }
        else {  // Si no somos el destino del Hello
            pkt->setHopCount(pkt->getHopCount() + 1);
            int interfaz_que_vino = pkt->arrivedOn("toLnk$i", 0) ? 0 : 1;
            //si tenemos que el nodo 0 le llega por la interfaz 1 => va a mandar a la interfaz 0, es decir, flujo horario.
            // si tenemos que el nodo 0 le llega por la interfaz 0 => va a mandar por la interfaz 1, es decir, flujo antihorario.
            int interfaz_de_salida = 1 - interfaz_que_vino;
            send(pkt, "toLnk$o", interfaz_de_salida);
        }
    }
    else if (pkt->getIsEcho()){   // Si el paquete es el ECHO
        if (pkt->getDestination() == this->getParentModule()->getIndex()){// Si somos el destino final del echo de vuelta
            int interfaz_que_vino = pkt->arrivedOn("toLnk$i", 0) ? 0 : 1;
            tablaRuteo[interfaz_que_vino] = pkt->getHopCount();

            // Record the hop count
            hopCountVector.record(pkt->getHopCount());  // Guardo las estadísticas del hop count de echo
            hopCountStats.collect(pkt->getHopCount());
            delete pkt;
        }
        else{   // SI no somos el final, lo seguimos enviando
            // verificamos por cual interfaz vino
            int interfaz_que_vino = pkt->arrivedOn("toLnk$i", 0) ? 0 : 1;
            int interfaz_de_salida = 1 - interfaz_que_vino;
            pkt->setHopCount(pkt->getHopCount() + 1);
            send(pkt, "toLnk$o", interfaz_de_salida);
        }
    }
    else {  // No es ECHO ni HELLO
        if (pkt->getDestination() == this->getParentModule()->getIndex()) {
            // el destino, mando a App
            send(pkt, "toApp$o");
        }
        else { // si no somos el destino
            pkt->setHopCount(pkt->getHopCount()+1);
            bool where = pkt->arrivedOn("toApp$i");
            int interfaz0 = tablaRuteo[0];
            int interfaz1 = tablaRuteo[1];
            if ( interfaz0 == -1 && interfaz1 != -1){ // Casos de errores en que no se haya completado la tabla
                send(pkt, "toLnk$o", 1);
            }
            else if ( interfaz0 != -1 && interfaz1 == -1){  // Casos de errores en que no se haya completado la tabla
                send(pkt, "toLnk$o", 0);
            }
            else { // Si es más corto el camino por izquierda, uso ese, sino el otro
                if (interfaz0 > interfaz1){
                    send(pkt, "toLnk$o", 1);
                }
                else if (interfaz1 > interfaz0){
                    send(pkt, "toLnk$o", 0);
                }
                else if (interfaz0 != -1 && interfaz1 != -1 && interfaz0 == interfaz1){ // Si tabla no vacía y las entradas iguales 
                    int to = 0;
                    if (!where){    // Si vino de lnk, calculamos su próximo avance
                        to = pkt->arrivedOn("toLnk$i", 0) ? 0 : 1;  
                    }   // Si no vino de lnk, significa que vino de App(es uno nuevo), entonces lo envío por la compuerta 1.
                    send(pkt, "toLnk$o", 1 - to);
                }
            }

        }
        
    }
}


// Some references for later: 
//  https://omnet-manual.com/how-to-calculate-network-routing-hop-count-in-omnet/ ----- Hop Count
