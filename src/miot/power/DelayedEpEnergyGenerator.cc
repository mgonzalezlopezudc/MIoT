// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/power/generator/AlternatingEpEnergyGenerator.h"

namespace inet::power {

// The stock alternating generator begins generating; this variant starts with
// its sleep interval so a deterministic harvest can begin after an outage.
class DelayedEpEnergyGenerator : public AlternatingEpEnergyGenerator
{
  protected:
    virtual void initialize(int stage) override {
        if (stage == INITSTAGE_LOCAL)
            isSleeping = true;
        AlternatingEpEnergyGenerator::initialize(stage);
    }
};

Define_Module(DelayedEpEnergyGenerator);
}
