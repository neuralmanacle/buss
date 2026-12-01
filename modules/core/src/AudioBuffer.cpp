#include <buss/core/AudioBuffer.hpp>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace buss::core
{
    AudioBuffer::AudioBuffer(
        AudioFormat format,
        FrameCount frames
        )
        
        : format_(format),
            
        frames_(frames)
    {
        if(!format_.isValid())
        {
            throw std::invalid_argument(
                                        "Invalid audio format"
                                        );
        }
        
        if (format_.sampleFormat != SampleFormat::Float32)
        {
            throw std::invalid_argument(
                                        "AudioBuffer requires Float32 format"
                                        );
        }
        
        if (frames_ > std::numeric_limits<std::size_t>::max() / format_.channels)
        {
            throw std::length_error(
                                    "Audio buffer size overflow"
                                    );
        }
        
        const auto totalSamples = frames_ * format_.channels;
        
        if (totalSamples > samples_.max_size())
        {
            throw std::length_error(
                                    "Audio buffer exceeds maximum size"
                                    );
        }
        
        samples_.resize(totalSamples, Sample{0});
    }

    const AudioFormat& AudioBuffer::format() const noexcept
    {
        return format_;
    }
    
    FrameCount AudioBuffer::frameCount() const noexcept
    {
        return frames_;
    }

    ChannelCount AudioBuffer::channelCount() const noexcept
    {
        return format_.channels;
    }

    std::size_t AudioBuffer::sampleCount() const noexcept
    {
        return samples_.size();
    }

    std::size_t AudioBuffer::sizeInBytes() const noexcept
    {
        return samples_.size() * sizeof(Sample);
    }

    std::size_t AudioBuffer::index(
                                   FrameCount frame,
                                   ChannelCount channel
                                   ) const
    {
        if (frame >= frames_ || channel >= format_.channels)
        {
            throw std::out_of_range("Invalid audio sample index");
        }
        
        return frame * format_.channels + channel;
    }

    Sample& AudioBuffer::at(FrameCount frame, ChannelCount channel)
    {
        return samples_[index(frame, channel)];
    }

    const Sample& AudioBuffer::at(FrameCount frame, ChannelCount channel) const
    {
        return samples_[index(frame, channel)];
    }

    std::span<Sample> AudioBuffer::samples() noexcept
    {
        return samples_;
    }

    // Return a read-only view of the underlying sample storage.
    std::span<const Sample> AudioBuffer::samples() const noexcept
    {
        return samples_;
    }

    void AudioBuffer::clear() noexcept
    {
        std::fill( samples_.begin(), samples_.end(), Sample{0});
    }
}
