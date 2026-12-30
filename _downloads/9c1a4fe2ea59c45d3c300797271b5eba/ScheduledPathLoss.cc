// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/common/ModuleAccess.h"
#include "inet/physicallayer/wireless/common/pathloss/FreeSpacePathLoss.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::rpl {

using namespace physicallayer;

// An experiment control on the radio path, independent of routing decisions.
// Evaluate each directed transmission (including ACKs) at its start time.
class ScheduledPathLoss : public FreeSpacePathLoss
{
  public:
    virtual Ptr<const IReceptionPathLoss> computeReceptionPathLoss(const IRadio *receiver,
            const ITransmission *tx, const IArrival *arrival) const override
    {
        auto src = getContainingNode(check_and_cast<const cModule *>(tx->getTransmitterRadio()))->getIndex();
        auto dst = getContainingNode(check_and_cast<const cModule *>(receiver))->getIndex();
        double distance = tx->getStartPosition().distance(arrival->getStartPosition());
        auto t = tx->getStartTime();
        bool fault = t >= simtime_t(par("breakAt")) && t < simtime_t(par("restoreAt"));
        bool blocked = distance > par("range").doubleValue();
        auto peer = src == par("sensor").intValue() ? dst : dst == par("sensor").intValue() ? src : -1;
        if (peer == par("primary").intValue() && fault)
            blocked = true;
        if (peer == par("alternate").intValue() && ((fault && par("partition").boolValue()) ||
                (t < simtime_t(par("fadeUntil")) && std::fmod(t.dbl(), 1.0) < par("alternateFade").doubleValue())))
            blocked = true;
        if (blocked)
            return makeShared<DistanceReceptionPathLoss>(this, tx->getMedium()->getPropagation()->getPropagationSpeed(), m(1e9));
        return FreeSpacePathLoss::computeReceptionPathLoss(receiver, tx, arrival);
    }
};
Define_Module(ScheduledPathLoss);

} // namespace inet::rpl
