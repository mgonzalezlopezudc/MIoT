// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_TESTS_RUNNER_PROBEASSERTIONS_H
#define MIOT_TESTS_RUNNER_PROBEASSERTIONS_H

#include <omnetpp.h>

// Keep NDEBUG for the release ABI. Only translation units in the temporary
// probe library get this override, including headers they subsequently parse.
#ifdef NDEBUG
#undef ASSERT
#undef ASSERT2
#define ASSERT2(condition, message) \
    ((condition) ? (void)0 : throw omnetpp::cRuntimeError("Probe assertion failed at %s:%d: %s", \
            __FILE__, __LINE__, (message)))
#define ASSERT(condition) ASSERT2(condition, #condition)
#endif

#endif
