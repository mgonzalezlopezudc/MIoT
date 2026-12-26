// SPDX-License-Identifier: LGPL-3.0-or-later
#include "LoRaWan.h"
#include <algorithm>

namespace inet::lorawan {

int Settings::macLimit(int dr)
{
    LoRaMode::at(dr);
    static constexpr int limits[] = {59, 59, 59, 123, 250, 250};
    return limits[dr];
}

int Settings::applicationLimit(int dr, int options)
{
    if (options < 0 || options > 15)
        throw omnetpp::cRuntimeError("Invalid FOpts length");
    return macLimit(dr) - 8 - options;
}

int Settings::rx1Rate(int dr, int offset)
{
    LoRaMode::at(dr);
    if (offset < 0 || offset > 5)
        throw omnetpp::cRuntimeError("Invalid RX1 offset");
    return std::max(0, dr - offset);
}

void Settings::addChannels(const Bytes &list)
{
    if (list.size() != 16)
        return;
    if (list[15] == 0) {
        for (int i = 0; i < 5; i++) {
            int hz = 100 * readLe(list, 3 * i, 3);
            if (validFrequency(hz)) {
                channels.resize(i + 4);
                channels[i + 3] = hz;
                enabled.set(i + 3);
            }
        }
    } else if (list[15] == 1) {
        static constexpr int extra[] = {865062500, 865402500, 865602500, 865785000, 865985000};
        for (int i = 0; i < 40; i++)
            if (list[i / 8] & (1 << (i % 8))) {
                enabled.set(channels.size());
                channels.push_back(i < 35 ? 863100000 + i * 200000 : extra[i - 35]);
            }
    }
}

void Settings::backoff(uint64_t unanswered)
{
    if (unanswered >= 96 && unanswered % 32 == 0) {
        power = 0;
        if (unanswered >= 128) {
            if (rate > 0)
                --rate;
            else {
                nbTrans = 1;
                enabled |= 7;
            }
        }
    }
}

Bytes Settings::commands(const Bytes &requests, bool adr, Bytes &persistent)
{
    Bytes answers;
    persistent.clear();
    for (size_t i = 0; i < requests.size();) {
        auto cid = requests[i];
        if (cid == 3) {
            // TS001 5.2: masks accumulate atomically. Only the last request
            // in a contiguous block sets rate, power and transmission count.
            auto mask = enabled;
            std::bitset<80> defined;
            for (size_t n = 0; n < channels.size(); ++n)
                defined[n] = channels[n] != 0;
            bool valid = true;
            size_t start = i;
            do {
                if (requests.size() - i < 5)
                    return answers;
                int control = (requests[i + 4] >> 4) & 7;
                int bits = readLe(requests, i + 2, 2);
                if (control < 5) {
                    for (int j = 0; j < 16; ++j)
                        mask[16 * control + j] = bits & (1 << j);
                } else if (control == 5) {
                    for (int j = 0; j < 80; ++j)
                        mask[j] = defined[j] && (bits & (1 << (j / 8)));
                } else if (control == 6)
                    mask = defined;
                else
                    valid = false;
                i += 5;
            } while (i < requests.size() && requests[i] == 3);
            int dr = requests[i - 4] >> 4, tx = requests[i - 4] & 15;
            bool channelOk = valid && mask.any() && (mask & ~defined).none();
            bool rateOk = dr == 15 || (adr && dr <= 5);
            bool powerOk = tx == 15 || (adr && tx <= 7);
            uint8_t status = channelOk | (rateOk << 1) | (powerOk << 2);
            if (channelOk && (!adr || status == 7))
                enabled = mask;
            if (adr && status == 7) {
                if (tx != 15)
                    power = tx;
                if (dr != 15)
                    rate = dr;
                nbTrans = std::max(1, requests[i - 1] & 15);
            }
            for (; start < i; start += 5)
                answers.insert(answers.end(), {3, status});
        } else if (cid == 5 && requests.size() - i >= 5) {
            int off = (requests[i + 1] >> 4) & 7, dr = requests[i + 1] & 15, hz = 100 * readLe(requests, i + 2, 3);
            uint8_t status = validFrequency(hz) | ((dr <= 5) << 1) | ((off <= 5) << 2);
            if (status == 7) {
                offset = off;
                rx2Rate = dr;
                rx2Hz = hz;
            }
            persistent.insert(persistent.end(), {5, status});
            i += 5;
        } else if ((cid == 4 || cid == 8) && requests.size() - i >= 2) {
            if (cid == 4) {
                dutyExponent = requests[i + 1] & 15;
                answers.push_back(cid);
            } else {
                delay = std::max(1, requests[i + 1] & 15);
                persistent.push_back(cid);
            }
            i += 2;
        } else
            break; // Cannot locate another command after an unknown CID.
    }
    return answers;
}
} // namespace inet::lorawan
