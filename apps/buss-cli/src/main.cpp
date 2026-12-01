
// Import existing product name and version functions.
#include <buss/core/Version.hpp>

// Import the new audio buffer API.
#include <buss/core/AudioBuffer.hpp>

// Provides standard console input and output.
#include <iostream>

// Entry point of the executable program.
int main()
{
    // Make core audio types available within this function.
    using namespace buss::core;

    // Create the default audio configuration:
    // 48 kHz, stereo, Float32.
    AudioFormat format;

    // Allocate an audio buffer containing 256 frames.
    AudioBuffer buffer(format, 256);

    // Print the product information to the terminal.
    std::cout

        // Retrieve and print the product name.
        << getProductName() << '\n'

        // Retrieve and print the current version.
        << "Version: " << getVersion() << '\n'

        // Print the developer information.
        << "Developed by Neural Manacle\n\n";

    // Print the audio configuration and buffer diagnostics.
    std::cout

        // Print a section heading.
        << "Audio format\n"

        // Print the number of frames per second.
        << "Sample rate: " << format.sampleRate << " Hz\n"

        // Print the number of audio channels.
        << "Channels: " << buffer.channelCount() << '\n'

        // Print the total number of frames.
        << "Frames: " << buffer.frameCount() << '\n'

        // Print the total number of individual samples.
        << "Samples: " << buffer.sampleCount() << '\n'

        // Print the memory occupied by the sample data.
        << "Memory: " << buffer.sizeInBytes() << " bytes\n";

    // Write a positive amplitude to the first left sample.
    buffer.at(0, 0) = 0.5f;

    // Write a negative amplitude to the first right sample.
    buffer.at(0, 1) = -0.5f;

    // Print the contents of the first stereo frame.
    std::cout

        // Print a section heading.
        << "\nFirst stereo frame\n"

        // Retrieve and print the left sample.
        << "Left: " << buffer.at(0, 0) << '\n'

        // Retrieve and print the right sample.
        << "Right: " << buffer.at(0, 1) << '\n';

    // Set every sample in the buffer to zero.
    buffer.clear();

    // Print the cleared samples and completion message.
    std::cout

        // Confirm that the clear operation was called.
        << "\nBuffer cleared.\n"

        // Display the left sample after clearing.
        << "Left: " << buffer.at(0, 0) << '\n'

        // Display the right sample after clearing.
        << "Right: " << buffer.at(0, 1) << '\n'

        // Indicate that the demonstration has finished.
        << "Foundation demonstration complete.\n";

    // Return zero to indicate successful program execution.
    return 0;
}
