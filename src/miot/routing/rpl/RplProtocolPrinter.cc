// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/RplMessage.h"
#include "inet/common/packet/printer/ProtocolPrinterRegistry.h"
#include "inet/networklayer/icmpv6/Icmpv6ProtocolPrinter.h"

namespace inet::rpl {

// The INET ICMPv6 dissector already validates and visits the concrete header
// returned by the shared serializer. Add a display for the additional type.
class RplProtocolPrinter : public Icmpv6ProtocolPrinter
{
  public:
    virtual void print(const Ptr<const Chunk>& chunk, const Protocol *protocol,
            const cMessagePrinter::Options *options, Context& context) const override
    {
        auto header = dynamicPtrCast<const RplHeader>(chunk);
        if (!header)
            return Icmpv6ProtocolPrinter::print(chunk, protocol, options, context);
        RplMessage message(DIS);
        if (!message.decode(*header)) {
            context.infoColumn << "RPL unsupported or malformed code " << int(header->getCode());
            return;
        }
        switch (message.code) {
            case DIS:
                context.infoColumn << "RPL DIS";
                break;
            case DIO:
                context.infoColumn << "RPL DIO DODAG=" << message.dodag << " rank=" << message.rank
                                   << " version=" << int(message.version) << " MOP=" << int(message.mode);
                break;
            case DAO:
            case DCO:
                context.infoColumn << (message.code == DAO ? "RPL DAO " : "RPL DCO ") << message.target
                                   << " sequence=" << int(message.sequence) << " path=" << int(message.pathSequence)
                                   << " lifetime=" << int(message.lifetime);
                break;
            case DAO_ACK:
            case DCO_ACK:
                context.infoColumn << (message.code == DAO_ACK ? "RPL DAO-ACK" : "RPL DCO-ACK")
                                   << " sequence=" << int(message.sequence) << " status=" << int(message.status);
                break;
        }
    }
};

static void installPrinter()
{
    auto& registry = ProtocolPrinterRegistry::getInstance();
    auto previous = registry.findProtocolPrinter(&Protocol::icmpv6);
    if (previous && typeid(*previous) == typeid(Icmpv6ProtocolPrinter)) {
        registry.registerProtocolPrinter(&Protocol::icmpv6, new RplProtocolPrinter());
        delete previous;
    }
}

EXECUTE_ON_SIMULATION_LIFECYCLE_EVENT(LF_POST_NETWORK_SETUP, installPrinter());

} // namespace inet::rpl
