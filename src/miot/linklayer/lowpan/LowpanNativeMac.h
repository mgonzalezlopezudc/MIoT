// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANNATIVEMAC_H
#define __INET_LOWPANNATIVEMAC_H
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"

namespace inet { namespace lowpan {
class INET_API LowpanNativeMac : public LowpanNativeMacBase
{
  protected:
    enum State { IDLE, BACKOFF, CCA, DATA_TURNAROUND, DATA_TRANSMIT, ACK_WAIT, ACK_TURNAROUND, ACK_TRANSMIT };
    ModuleRefByPar<physicallayer::IRadio> radio;
    State state = IDLE;
    cMessage *accessTimer = nullptr;
    cMessage *ackTimer = nullptr;
    Packet *pendingAck = nullptr;
    uint8_t nextSequence = 0;
    int backoffs = 0, retries = 0;
    int maxBackoffs = 4, maxRetries = 3, minExponent = 3, maxExponent = 5;
    simtime_t nextAccessTime;
    physicallayer::IRadio::TransmissionState previousTransmission = physicallayer::IRadio::TRANSMISSION_STATE_UNDEFINED;
    bool ccaBusy = false;
    virtual void initialize(int stage) override;
    virtual void handleSelfMessage(cMessage *message) override;
    virtual void handleLowerPacket(Packet *packet) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, intval_t value, cObject *details) override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;
    void clearTransientState();
    virtual void startNextFrame() override;
    void startBackoff();
    void finishData(bool successful, PacketDropReason reason = OTHER_PACKET_DROP);
    virtual void resetAfterTransmission() override;
    void transmissionFinished();
    bool canMeetDeadline() const;
    void appendFcs(Packet *packet) const;
  public:
    virtual ~LowpanNativeMac();
};
} }
#endif
