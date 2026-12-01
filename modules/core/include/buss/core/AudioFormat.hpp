#pragma once

#include<buss/core/AudioTypes.hpp>

namespace buss::core
{
    enum class SampleFormat
    {
        Int16,
        Int24,
        Int32,
        Float32
    };

    struct AudioFormat
    {
        SampleRate sampleRate = kDefaultSampleRate;
        ChannelCount channels = kDefaultChannelCount;
        SampleFormat sampleFormat = SampleFormat::Float32;
        
        [[no discard]]
        constexpr bool isValid() const noexcept
        {
            return sampleRate > 0 && channels > 0 && bytesPerSample() > 0;
        }
        
        [[no discard]]
        constexpr std::size_t bytesPerSample() const noexcept
        {
            switch (sampleFormat)
            {
                case SampleFormat::Int16: return 2;
                case SampleFormat::Int24: return 3;
                case SampleFormat::Int32: return 4;
                case SampleFormat::Float32 return 4;
            }
            
            return 0;
        }
        
        [[no discard]]
        constexpr std::uint64_t bytesPerFrame() const noexcept
        {
            return static_cast<std::uint64_t>(channels) * bytesPerSample();
        }
    };
}
