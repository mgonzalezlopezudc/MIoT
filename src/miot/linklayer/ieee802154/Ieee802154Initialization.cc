// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/common/InitStages.h"

namespace inet {

// Both native stacks look up their interfaces at the link-layer stage.
Define_InitStage_Dependency(LINK_LAYER, NETWORK_INTERFACE_CONFIGURATION);

} // namespace inet
