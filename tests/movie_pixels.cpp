#include "TVPMoviePixels.h"

#include <array>
#include <cstdio>

using namespace krkrsdl3;

int main()
{
    tTVPMovieFrame frame;
    frame.kind = tTVPMovieFrame::tKind::Video;
    frame.width = 1;
    frame.height = 2;
    frame.format = tTVPPixelFormat::BGR24;
    // One byte of padding per source row and two per destination row.
    uint8_t bgr[] = {12, 34, 180, 99, 48, 96, 40, 99};
    frame.planes[0] = bgr;
    frame.strides[0] = 4;
    std::array<uint8_t, 12> rgba{};
    const std::array<uint8_t, 12> expected = {180, 34, 12, 255, 0, 0, 40, 96, 48, 255, 0, 0};
    if (!TVPConvertFrameToRGBA(frame, rgba.data(), 6) || rgba != expected)
    {
        std::fputs("BGR24 channel order or row padding changed\n", stderr);
        return 1;
    }

    frame.width = 2;
    frame.format = tTVPPixelFormat::YUV420P;
    uint8_t y[] = {81, 81, 81, 81};
    uint8_t uv[] = {90, 240};
    frame.planes[0] = y;
    frame.planes[1] = uv;
    frame.planes[2] = uv + 1;
    frame.strides[0] = 2;
    frame.strides[1] = frame.strides[2] = 1;
    std::array<uint8_t, 16> planar{}, interleaved{};
    if (!TVPConvertFrameToRGBA(frame, planar.data(), 8) ||
        planar[0] < 220 || planar[1] > 32 || planar[2] > 32 || planar[3] != 255)
    {
        std::fputs("I420 red sample decoded incorrectly\n", stderr);
        return 1;
    }
    frame.planes[2] = nullptr;
    if (TVPConvertFrameToRGBA(frame, interleaved.data(), 8))
    {
        std::fputs("I420 accepted a missing V plane\n", stderr);
        return 1;
    }
    frame.format = tTVPPixelFormat::NV12;
    frame.strides[1] = 2;
    if (!TVPConvertFrameToRGBA(frame, interleaved.data(), 8) || interleaved != planar)
    {
        std::fputs("NV12 and I420 produced different pixels\n", stderr);
        return 1;
    }
    return 0;
}
