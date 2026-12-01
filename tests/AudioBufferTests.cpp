
// Import the GoogleTest framework.
#include <gtest/gtest.h>

// Import the AudioBuffer class.
#include <buss/core/AudioBuffer.hpp>

// Provides numeric limits for overflow testing.
#include <limits>

// Provides standard exception types.
#include <stdexcept>

// Import the Buss core namespace for this test file.
using namespace buss::core;

// Verify that the buffer allocates the correct sample count.
TEST(AudioBufferTest, Construction)
{
    // Create a stereo buffer containing 256 frames.
    AudioBuffer buffer(AudioFormat{}, 256);

    // Verify the requested number of frames.
    EXPECT_EQ(buffer.frameCount(), 256u);

    // Verify the stereo channel configuration.
    EXPECT_EQ(buffer.channelCount(), 2u);

    // Verify that 256 stereo frames contain 512 samples.
    EXPECT_EQ(buffer.sampleCount(), 512u);

    // Verify the total sample memory requirement.
    EXPECT_EQ(buffer.sizeInBytes(), 512u * sizeof(Sample));
}

// Verify that newly allocated audio memory contains silence.
TEST(AudioBufferTest, InitiallySilent)
{
    // Allocate a new audio buffer.
    AudioBuffer buffer(AudioFormat{}, 256);

    // Iterate through every sample using a range-based loop.
    for (auto sample : buffer.samples())
    {
        // Every sample should initially equal zero.
        EXPECT_FLOAT_EQ(sample, 0.0f);
    }
}

// Verify that individual samples can be read and modified.
TEST(AudioBufferTest, ReadAndWrite)
{
    // Allocate a stereo audio buffer.
    AudioBuffer buffer(AudioFormat{}, 256);

    // Write a positive amplitude to the left channel.
    buffer.at(10, 0) = 0.5f;

    // Write a negative amplitude to the right channel.
    buffer.at(10, 1) = -0.5f;

    // Verify that the left sample was stored correctly.
    EXPECT_FLOAT_EQ(buffer.at(10, 0), 0.5f);

    // Verify that the right sample was stored correctly.
    EXPECT_FLOAT_EQ(buffer.at(10, 1), -0.5f);
}

// Verify the interleaved memory arrangement.
TEST(AudioBufferTest, InterleavedLayout)
{
    // Allocate two stereo frames containing four samples.
    AudioBuffer buffer(AudioFormat{}, 2);

    // Write the first frame's left sample.
    buffer.at(0, 0) = 1.0f;

    // Write the first frame's right sample.
    buffer.at(0, 1) = 2.0f;

    // Write the second frame's left sample.
    buffer.at(1, 0) = 3.0f;

    // Write the second frame's right sample.
    buffer.at(1, 1) = 4.0f;

    // Obtain a non-owning view of the sample memory.
    auto samples = buffer.samples();

    // Ensure four samples exist before indexing.
    ASSERT_EQ(samples.size(), 4u);

    // Verify the expected L0, R0, L1, R1 arrangement.
    EXPECT_FLOAT_EQ(samples[0], 1.0f);
    EXPECT_FLOAT_EQ(samples[1], 2.0f);
    EXPECT_FLOAT_EQ(samples[2], 3.0f);
    EXPECT_FLOAT_EQ(samples[3], 4.0f);
}

// Verify that clearing a buffer produces silence.
TEST(AudioBufferTest, Clear)
{
    // Allocate a stereo buffer.
    AudioBuffer buffer(AudioFormat{}, 256);

    // Write a non-zero amplitude.
    buffer.at(0, 0) = 0.8f;

    // Reset every sample to zero.
    buffer.clear();

    // Inspect every sample after clearing.
    for (auto sample : buffer.samples())
    {
        // Verify that no non-zero samples remain.
        EXPECT_FLOAT_EQ(sample, 0.0f);
    }
}

// Verify that invalid indices are rejected.
TEST(AudioBufferTest, BoundsChecking)
{
    // Create a buffer with valid frames numbered 0 to 255.
    AudioBuffer buffer(AudioFormat{}, 256);

    // Frame 256 is outside the valid range.
    EXPECT_THROW(
        static_cast<void>(buffer.at(256, 0)),
        std::out_of_range);

    // Channel 2 is invalid for stereo audio.
    EXPECT_THROW(
        static_cast<void>(buffer.at(0, 2)),
        std::out_of_range);
}

// Verify that invalid formats cannot create buffers.
TEST(AudioBufferTest, InvalidFormat)
{
    // Construct the default format.
    AudioFormat format;

    // Deliberately invalidate the channel count.
    format.channels = 0;

    // Verify that construction throws an exception.
    EXPECT_THROW(
        (AudioBuffer{format, 256}),
        std::invalid_argument);
}

// Verify that empty buffers are supported.
TEST(AudioBufferTest, ZeroFrames)
{
    // Create a valid format containing zero frames.
    AudioBuffer buffer(AudioFormat{}, 0);

    // An empty buffer must contain zero samples.
    EXPECT_EQ(buffer.sampleCount(), 0u);

    // Verify that its sample view is empty.
    EXPECT_TRUE(buffer.samples().empty());
}

// Verify that multichannel configurations are supported.
TEST(AudioBufferTest, Multichannel)
{
    // Construct the default audio format.
    AudioFormat format;

    // Select six channels, as used in 5.1 configurations.
    format.channels = 6;

    // Allocate 256 frames.
    AudioBuffer buffer(format, 256);

    // Verify the total number of samples: 256 * 6.
    EXPECT_EQ(buffer.sampleCount(), 1536u);
}

// Verify that unsupported integer buffers are rejected.
TEST(AudioBufferTest, RejectsIntegerFormat)
{
    // Create a valid audio format.
    AudioFormat format;

    // Select integer PCM instead of floating-point PCM.
    format.sampleFormat = SampleFormat::Int16;

    // Verify that the Float32-only buffer rejects it.
    EXPECT_THROW(
        (AudioBuffer{format, 256}),
        std::invalid_argument);
}

// Verify protection against integer multiplication overflow.
TEST(AudioBufferTest, RejectsSizeOverflow)
{
    // Request the maximum representable frame count.
    // Multiplying this by two stereo channels would overflow.
    EXPECT_THROW(
        (AudioBuffer{
            AudioFormat{},
            std::numeric_limits<FrameCount>::max()
        }),
        std::length_error);
}

// Verify read-only access to a constant buffer.
TEST(AudioBufferTest, ConstAccess)
{
    // Construct a buffer that cannot be modified.
    const AudioBuffer buffer(AudioFormat{}, 256);

    // Verify that const sample access works.
    EXPECT_FLOAT_EQ(buffer.at(0, 0), 0.0f);

    // Verify that a read-only span can be obtained.
    EXPECT_EQ(buffer.samples().size(), 512u);
}

// Verify that a mutable span modifies the original memory.
TEST(AudioBufferTest, MutableSpan)
{
    // Create a buffer containing one stereo frame.
    AudioBuffer buffer(AudioFormat{}, 1);

    // Obtain a writable, non-owning view.
    auto samples = buffer.samples();

    // Modify the first sample through the span.
    samples[0] = 0.75f;

    // Verify that the underlying buffer was modified.
    EXPECT_FLOAT_EQ(buffer.at(0, 0), 0.75f);
}

