#pragma once

#include<cstdint>
#include<cstddef>

namespace buss::core
{
    using Sample = float;
    using SampleRate = std::uint32_t;
    using ChannelCount = std::uint32_t;
    using FrameCount = std::size_t;

    inline constexpr SampleRate kDefaultSampleRate = 48000;
    inline constexpr ChannelCount kDefaultChannelCount = 2;
}
