#pragma once

#include <array>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace krkrsdl3
{
struct TheoraHeader
{
    const uint8_t* data;
    size_t size;
};

using TheoraHeaders = std::array<TheoraHeader, 3>;

// Views into FFmpeg extradata. Keep the buffer alive until libtheora has
// parsed the identification, comment and setup packets.
inline bool SplitTheoraHeaders(const std::vector<uint8_t>& data, TheoraHeaders& headers)
{
    if (data.empty() || data.size() > LONG_MAX)
        return false;

    size_t offset = 0;
    const bool xiph = data[0] == 2;
    size_t sizes[2] = {};
    if (xiph)
    {
        // Matroska stores the first two lengths before all three packets.
        ++offset;
        for (auto& size : sizes)
        {
            do
            {
                if (offset == data.size())
                    return false;
                size += data[offset++];
                if (size > data.size())
                    return false;
            } while (data[offset - 1] == 255);
        }
    }

    for (size_t i = 0; i < headers.size(); ++i)
    {
        size_t size;
        if (xiph)
            size = i < 2 ? sizes[i] : data.size() - offset;
        else
        {
            // Ogg prefixes each packet with a big-endian 16-bit length.
            if (data.size() - offset < 2)
                return false;
            size = (data[offset] << 8) | data[offset + 1];
            offset += 2;
        }
        if (!size || size > data.size() - offset)
            return false;
        headers[i] = {data.data() + offset, size};
        offset += size;
    }
    return offset == data.size();
}
} // namespace krkrsdl3
