// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mEndpoint.h"

namespace inet::lwm2m {

// RFC 8428 absolute names and a single value label per record. This profile
// uses definite-length CBOR and non-negative integers up to INT_MAX.
static void append(Bytes& data, uint8_t major, size_t value)
{
    if (value < 24)
        data.push_back((major << 5) | value);
    else {
        unsigned n = value <= 255 ? 1 : value <= 65535 ? 2 : 4;
        data.push_back((major << 5) | (n == 1 ? 24 : n == 2 ? 25 : 26));
        for (unsigned i = n; i > 0; --i)
            data.push_back(value >> (8 * (i - 1)));
    }
}

Bytes encodeSenml(const Records& records)
{
    Bytes result;
    append(result, 4, records.size());
    for (const auto& [path, resource] : records) {
        result.insert(result.end(), {0xa2, 0x00});
        append(result, 3, path.size());
        result.insert(result.end(), path.begin(), path.end());
        switch (resource.type) {
            case Resource::INTEGER:
                result.push_back(2);
                if (number(resource.value) < 0)
                    throw cRuntimeError("Invalid SenML integer at %s", path.c_str());
                append(result, 0, number(resource.value));
                break;
            case Resource::BOOLEAN:
                result.push_back(4);
                result.push_back(resource.value == "1" ? 0xf5 : 0xf4);
                break;
            case Resource::STRING:
            case Resource::BINARY:
                result.push_back(resource.type == Resource::STRING ? 3 : 8);
                append(result, resource.type == Resource::STRING ? 3 : 2, resource.value.size());
                result.insert(result.end(), resource.value.begin(), resource.value.end());
                break;
            default:
                throw cRuntimeError("Cannot encode executable resource");
        }
    }
    return result;
}

bool decodeSenml(const Bytes& data, Records& result)
{
    size_t cursor = 0;
    auto read = [&](int major) -> int {
        if (cursor >= data.size() || data[cursor] >> 5 != major)
            return -1;
        int info = data[cursor++] & 31;
        if (info < 24)
            return info;
        if (info > 26)
            return -1;
        size_t count = 1u << (info - 24);
        if (data.size() - cursor < count)
            return -1;
        uint32_t n = 0;
        while (count--)
            n = (n << 8) | data[cursor++];
        return n > INT_MAX ? -1 : int(n);
    };
    auto readString = [&](int major, std::string& value) {
        int n = read(major);
        if (n < 0 || size_t(n) > data.size() - cursor)
            return false;
        value.assign(data.begin() + cursor, data.begin() + cursor + n);
        cursor += n;
        // Limit text to printable ASCII in this simulation profile.
        return major == 2 || std::all_of(value.begin(), value.end(), [](unsigned char ch) { return ch >= 32 && ch < 127; });
    };

    Records decoded;
    int count = read(4);
    if (count < 1)
        return false;
    for (int i = 0; i < count; ++i) {
        if (read(5) != 2)
            return false;
        Resource resource{Resource::EXECUTE, ""};
        std::string path;
        for (int j = 0; j < 2; ++j) {
            int label = read(0);
            if (label == 0) {
                if (!readString(3, path) || numericPath(path).size() < 3)
                    return false;
            }
            else if (label == 2) {
                int n = read(0);
                if (n < 0)
                    return false;
                resource = {Resource::INTEGER, std::to_string(n)};
            }
            else if (label == 3 || label == 8) {
                resource.type = label == 3 ? Resource::STRING : Resource::BINARY;
                if (!readString(label == 3 ? 3 : 2, resource.value))
                    return false;
            }
            else if (label == 4) {
                if (cursor == data.size() || (data[cursor] != 0xf4 && data[cursor] != 0xf5))
                    return false;
                resource = {Resource::BOOLEAN, data[cursor++] == 0xf5 ? "1" : "0"};
            }
            else
                return false;
        }
        if (path.empty() || resource.type == Resource::EXECUTE || !decoded.emplace(path, resource).second)
            return false;
    }
    if (cursor != data.size())
        return false;
    result = std::move(decoded);
    return true;
}

} // namespace inet::lwm2m
