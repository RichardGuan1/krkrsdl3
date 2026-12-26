#include "TVPMovieTheoraHeaders.h"

#include <cstdio>
#include <utility>

int main()
{
    using namespace krkrsdl3;
    TheoraHeaders headers;
    // Exercise the framing only. libtheora validates the packet contents.
    const std::vector<uint8_t> ogg = {0, 2, 0x80, 1, 0, 1, 0x81, 0, 2, 0x82, 3};
    if (!SplitTheoraHeaders(ogg, headers) ||
        headers[0].data != ogg.data() + 2 || headers[0].size != 2 ||
        headers[1].data != ogg.data() + 6 || headers[1].size != 1 ||
        headers[2].data != ogg.data() + 9 || headers[2].size != 2)
        return 1;

    // Xiph lacing: an exact multiple of 255 requires a zero terminator.
    std::vector<uint8_t> mkv = {2, 1, 255, 0, 0x80};
    mkv.insert(mkv.end(), 255, 0x81);
    mkv.push_back(0x82);
    if (!SplitTheoraHeaders(mkv, headers) ||
        headers[0].data != mkv.data() + 4 || headers[0].size != 1 ||
        headers[1].data != mkv.data() + 5 || headers[1].size != 255 ||
        headers[2].data != mkv.data() + 260 || headers[2].size != 1)
        return 2;

    for (const auto* data : {&ogg, &std::as_const(mkv)})
    {
        for (size_t n = 0; n < data->size(); ++n)
        {
            if (SplitTheoraHeaders({data->begin(), data->begin() + n}, headers))
            {
                std::fprintf(stderr, "accepted truncated headers at %zu bytes\n", n);
                return 3;
            }
        }
    }
    auto trailing = ogg;
    trailing.push_back(0);
    if (SplitTheoraHeaders(trailing, headers) || SplitTheoraHeaders({2, 0, 1, 1, 2}, headers) ||
        SplitTheoraHeaders({0, 0, 0, 1, 1, 0, 1, 2}, headers))
        return 4;
}
