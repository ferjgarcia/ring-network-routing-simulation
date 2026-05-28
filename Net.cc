#ifndef NET
#define NET

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>

using namespace omnetpp;

class Net: public cSimpleModule {
private:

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

void Net::initialize() {
}

void Net::finish() {
}

void Net::handleMessage(cMessage *msg) {

    // All msg (events) on net are packets
    Packet *pkt = (Packet *) msg;

    // If this node is the final destination, send to App
    if (pkt->getDestination() == this->getParentModule()->getIndex()) {
        // Record the hop count
        recordScalar("Hop Count", pkt->getHopCount());

        send(msg, "toApp$o");
    }
    // If not, forward the packet to some else... to who?
    else {
        // We send to link interface #0, which is the
        // one connected to the clockwise side of the ring
        // Is this the best choice? are there others?
        
        // Increment the hop count
        pkt->setHopCount(pkt->getHopCount() + 1);

        send(msg, "toLnk$o", 0);
    }
}


// Some references for later: 
//  https://omnet-manual.com/how-to-calculate-network-routing-hop-count-in-omnet/ ----- Hop Count
//  https://omnet-manual.com/how-to-calculate-network-end-to-end-delay-in-omnet/ ----- End to End delay