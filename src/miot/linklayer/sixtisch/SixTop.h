// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_SIXTOP_H
#define __MIOT_SIXTOP_H

#include <deque>
#include <set>
#include "miot/linklayer/ieee802154/Ieee802154Tsch.h"

namespace inet::sixtisch {

/** One local scheduling function per interface. A peer can affect this schedule only through a received 6P exchange. */
class INET_API SixTop
{
    using Schedule = Ieee802154TschSchedule;
    using Address = Ieee802154Address;
    using Bytes = std::vector<uint8_t>;
    using Cell = std::pair<int,int>;
    enum Command : uint8_t { ADD = 1, DELETE = 2, RELOCATE = 3, COUNT = 4, LIST = 5, SIGNAL = 6, CLEAR = 7 };
    struct Transaction {
        Command command;
        uint8_t seq;
        bool initiator;
        bool acknowledged = false;
        bool transmit = true;
        bool threeStep = false;
        bool confirmation = false;
        std::vector<Cell> offered;
        std::optional<Cell> chosen, old;
        simtime_t deadline;
    };
    struct Outgoing { Address peer; Bytes content; bool tracked; };
    Schedule& schedule;
    Address local, parent;
    std::set<Address> retire;
    int length, channels, sampleSize;
    struct Utilization { int elapsed = 0, used = 0; };
    struct Delivery { unsigned sent = 0, acknowledged = 0; bool sampled = false; };
    Utilization tx, rx;
    std::map<int,Delivery> delivery;
    int targetTx = 1, targetRx = 0, maxTx;
    simtime_t nextCheck, checkInterval;
    uint8_t sfid = 0;
    std::deque<std::pair<Command,bool>> script;
    std::map<Address,simtime_t> lastActivity;
    simtime_t timeout;
    std::map<Address,uint8_t> sequence;
    std::map<Address,Transaction> pending;
    std::deque<Outgoing> queue;
    std::optional<Outgoing> sending;
    Cell autonomous(const Address& peer) const;
    bool available(int offset) const;
    std::vector<Cell> cells(const Address& peer, bool transmit) const;
    std::vector<Cell> candidates(uint8_t seq) const;
    void initiate(Command command, const Address& peer, bool transmit = true, bool threeStep = false, std::optional<Cell> old = {});
    void account(bool transmit, bool used);
    void checkCollisions();
    void confirmation(const Address& peer, const Bytes& content, bool ackSent);
    void finish(const Address& peer, bool apply, bool advance);
    void request(const Address& peer, const Bytes& content);
    void response(const Address& peer, const Bytes& content);
    void clear(const Address& peer);

  public:
    SixTop(Schedule& schedule, const Address& local, int sampleSize, int maxTx, simtime_t checkInterval,
            int retries, const std::string& commands);
    void update(const Address& next, const std::vector<Address>& destinations);
    void observe(uint64_t asn, const std::optional<Schedule::Selection>& cell,
            bool sent, bool acknowledged, const Address& source);
    bool ready() const { return parent.isNone() || !cells(parent,true).empty(); }
    Address nextDestination() const;
    Bytes takeMessage();
    void sent(bool success);
    void receive(const Address& peer, const Bytes& content, bool ackSent);
};

} // namespace inet::sixtisch
#endif
