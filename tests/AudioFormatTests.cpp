#include <gtest/gtest.h>
#include <buss/core/AudioFormat.hpp>

using namespace buss::core;

// Verify the default audio configuration.
TEST(AudioFormatTest, DefaultFormat)
{
    AudioFormat format;

    EXPECT_EQ(format.sampleRate, kDefaultSampleRate);
    EXPECT_EQ(format.channels, kDefaultChannelCount);
    EXPECT_EQ(format.sampleFormat, SampleFormat::Float32);
    EXPECT_TRUE(format.isValid());
}

// Verify the byte size of every supported sample format.
TEST(AudioFormatTest, BytesPerSample)
{
    AudioFormat format;

    format.sampleFormat = SampleFormat::Int16;
    EXPECT_EQ(format.bytesPerSample(), 2u);

    format.sampleFormat = SampleFormat::Int24;
    EXPECT_EQ(format.bytesPerSample(), 3u);

    format.sampleFormat = SampleFormat::Int32;
    EXPECT_EQ(format.bytesPerSample(), 4u);

    format.sampleFormat = SampleFormat::Float32;
    EXPECT_EQ(format.bytesPerSample(), 4u);
}

// Verify the size of a stereo Float32 frame.
TEST(AudioFormatTest, StereoFrameSize)
{
    AudioFormat format;

    format.channels = 2;
    format.sampleFormat = SampleFormat::Float32;

    EXPECT_EQ(format.bytesPerFrame(), 8u);
}

// Verify the size of a mono Int16 frame.
TEST(AudioFormatTest, MonoFrameSize)
{
    AudioFormat format;

    format.channels = 1;
    format.sampleFormat = SampleFormat::Int16;

    EXPECT_EQ(format.bytesPerFrame(), 2u);
}

// Verify multichannel audio support.
TEST(AudioFormatTest, MultichannelFrameSize)
{
    AudioFormat format;

    format.channels = 8;
    format.sampleFormat = SampleFormat::Float32;

    EXPECT_EQ(format.bytesPerFrame(), 32u);
}

// Reject a zero sample rate.
TEST(AudioFormatTest, InvalidSampleRate)
{
    AudioFormat format;

    format.sampleRate = 0;

    EXPECT_FALSE(format.isValid());
}

// Reject a zero channel count.
TEST(AudioFormatTest, InvalidChannelCount)
{
    AudioFormat format;

    format.channels = 0;

    EXPECT_FALSE(format.isValid());
}

// Reject an unsupported sample format.
TEST(AudioFormatTest, InvalidSampleFormat)
{
    AudioFormat format;

    format.sampleFormat = static_cast<SampleFormat>(99);

    EXPECT_FALSE(format.isValid());
    EXPECT_EQ(format.bytesPerSample(), 0u);
}
