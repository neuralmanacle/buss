#pragma once

#include <buss/core/AudioFormat.hpp>

#include <vector>
#include <span>

namespace buss::core
{
    class AudioBuffer
    {
    public:
        AudioBuffer(AudioFormat format, FrameCount frames);
        AudioBuffer(const AudioBuffer&) = delete;
        AudioBuffer& operator=(const AudioBuffer&) = delete;
        AudioBuffer(AudioBuffer&&) = delete;
        AudioBuffer& operator=(AudioBuffer&&) = delete;
        ~AudioBuffer() = default;
        
        [[nodiscard]]
        const AudioFormat& format() const noexcept;
        [[nodiscard]]
        FrameCount frameCount() const noexcept;
        [[nodiscard]]
        ChannelCount channelCount() const noexcept;
        [[nodiscard]]
        std::size_t sampleCount() const noexcept;
        [[nodiscard]]
        std::size_t sizeInBytes() const noexcept;
        [[nodiscard]]
        Sample& at(FrameCount frame, ChannelCount channel);
        [[nodiscard]]
        const Sample& at(FrameCount frame, ChannelCount channel) const;
        
        [[nodiscard]]
        std::span<Sample> samples() noexcept;
        [[nodiscard]]
        std::span<const Sample> samples() const noexcept;
        
        void clear() noexcept;
        
    private:
        [[nodiscard]]
        std::size_t index(FrameCount frame, ChannelCount channel) const;
        
        AudioFormat format_;
        FrameCount frames_;
        
        std::vector<Sample> samples_;
    };
}
