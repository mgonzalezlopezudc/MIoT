// SPDX-License-Identifier: LGPL-3.0-or-later
//
#ifndef __INET_IEEE802154MACSERVICEADAPTER_H
#define __INET_IEEE802154MACSERVICEADAPTER_H

#include <map>

#include "inet/common/ModuleRefByPar.h"
#include "inet/common/SimpleModule.h"
#include "miot/linklayer/ieee802154/contract/IIeee802154MacServiceClient.h"
#include "miot/linklayer/ieee802154/contract/IIeee802154MacServiceProvider.h"

namespace inet {

class Protocol;

class INET_API IIeee802154SetClient
{
  public:
    virtual ~IIeee802154SetClient() = default;
    virtual void handleAdapterSetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacSetConfirm& confirm) = 0;
};

class INET_API Ieee802154MacServiceAdapter : public SimpleModule, public IIeee802154MacServiceClient
{
  private:
    ModuleRefByPar<IIeee802154MacServiceProvider> service;
    const Protocol *upperProtocol = nullptr;
    Ieee802154MacServiceRequestId lastRequestId = 0;
    std::map<Ieee802154MacServiceRequestId, int> setClients;
    std::map<Ieee802154MacServiceRequestId, uint64_t> dataCorrelations;
    virtual void initialize() override;
    virtual void handleMessage(cMessage *message) override;
    void prepareIndication(Packet *packet);

  public:
    // The client must be a module implementing IIeee802154SetClient. A confirmation
    // can arrive inline; refusals do not produce a callback.
    Ieee802154MacServiceAdmission submitSet(cModule *client, const Ieee802154MacSetRequest& request);
    // Management and DATA operations share the MAC's monotonically increasing ID space.
    Ieee802154MacServiceRequestId allocateRequestId();
    virtual void handleDataConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacDataConfirm& confirm) override;
    virtual void handleGetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacGetConfirm& confirm) override;
    virtual void handleSetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacSetConfirm& confirm) override;
    virtual void handleResetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacResetConfirm& confirm) override;
    virtual void handleDataIndication(Packet *packet, const Ieee802154MacDataIndication& indication) override;
    virtual void handlePromiscuousIndication(Packet *packet, const Ieee802154MacPromiscuousIndication& indication) override;
    virtual void handleCommStatusIndication(Packet *packet, const Ieee802154MacCommStatusIndication& indication) override;
};

} // namespace inet
#endif
