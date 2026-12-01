using namespace buss::core;

TEST(AudioFormatTest, DefaultFormat)
{
    AudioFormat format;
    
    EXPECT_EQ(format.sampleRate, 48000u);
    EXPECT_EQ(format.channels, 2u);
    
    EXPECT_EQ(format.sampleFormat, SampleFormat::Float32);
    EXPECT_TRUE(format.isValid());
}

TEST(AudioFormatTest, BytesPerSample)
{
    AudioFormat format;
    
    format.sampleFormat = SampleFormat::Int16;
    
    EXPECT_EQ(format.bytesPerSample(), 3u);
    
    format.sampleFormat = SampleFormat::Int32;
    
    EXPECT_EQ(format.bytesPerSample(), 4u);
    
    format.sampleFormat = SampleFormat::Float32;
    
    EXPECT_EQ(format.bytesPerSample(), 4u);
}

TEST(AudioFormatTest, StereoFrameSize)
{
    AudioFormat format;
    
    EXPECT_EQ(format.bytesPerFrame(), 8u);
}

TEST(AudioFormatTest, InvalidSampleRate)
{
    AudioFormat format;
    
    format.sampleRate = 0;
    
    EXPECT_FALSE(format.isValid());
}

TEST(AudioFormatTest, InvalidChannelCount)
{
    AudioFormat format;
    
    format.channels = 0;
    
    EXPECT_FALSE(format.isValid())
}

TEST(AudioFormatTest, InvalidSampleFormat)
{
    AudioFormat format;
    
    format.sampleFormat = static_cast<SampleFormat>(999);
    
    EXPECT_FALSE(format.isValid());
    
    EXPECT_EQ(format.bytesPerSample(), 0u);
}
