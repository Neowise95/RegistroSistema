// RedOptimizadaIA/src/modules_cc/Router.h
//
// Define la clase C++ para el módulo Router.
//

#ifndef __REDOPTIMIZADAIA_ROUTER_H_
#define __REDOPTIMIZADAIA_ROUTER_H_

#include <omnetpp.h>

using namespace omnetpp;

class Router : public cSimpleModule
{
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

#endif // __REDOPTIMIZADAIA_ROUTER_H_
