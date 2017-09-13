#include <iostream>
#include "CImg.h"
#include "../include/WavFile.h"

int main(int argc, char *argv[]) {
    cimg_library::CImg<u_char> src("../other/color-cat.png");
    uint32_t width = src.width();
    uint32_t height = src.height();


    cimg_library::CImg<u_char> dst(width, height, 1, 3);

    std::cout << "x: " << width << "y: " << height << std::endl;
    for (uint32_t y=0; y<height; ++y)
        for (uint32_t x=0; x<width; ++x) {
            // rgb to grayscale conversion: 0.299R + 0.587G + 0.114B
            uint32_t grayscale = static_cast<uint32_t>((src(x,y,0,0) * 0.299f) + (src(x,y,0,1) * 0.587f) + (src(x,y,0,2) * 0.114f));
            const uint32_t color[] = {grayscale, grayscale, grayscale};
            dst.draw_point(x,y,color);

            /* color access
            std::cout << x << "," << y << ": ";
            std::cout << "R: " << static_cast<uint32_t>(src(x,y,0,0));
            std::cout << "G: " << static_cast<uint32_t>(src(x,y,0,1));
            std::cout << "B: " << static_cast<uint32_t>(src(x,y,0,2)) << std::endl;
            */
        }
    dst.save("../other/output.png");

    auto srcWav = std::unique_ptr<wf::WavFile>(new wf::WavFile("../other/input.wav"));

    std::cout << "------------------------------------------" << std::endl;
    std::cout << "ChunkId: " << srcWav->GetChunkId() << std::endl;
    std::cout << "ChunkSize: " << srcWav->GetChunkSize() << std::endl;
    std::cout << "Format: " << srcWav->GetFormat() << std::endl;
    std::cout << "Subchunk1Id: " << srcWav->GetSubchunk1Id() << std::endl;
    std::cout << "Subchunk1Size: " << srcWav->GetSubchunk1Size() << std::endl;
    std::cout << "AudioFormat: " << srcWav->GetAudioFormat() << std::endl;
    std::cout << "ChannelsNum: " << srcWav->GetChannelsNum() << std::endl;
    std::cout << "SampleRate: " << srcWav->GetSampleRate() << std::endl;
    std::cout << "ByteRate: " << srcWav->GetByteRate() << std::endl;
    std::cout << "BlockAlign: " << srcWav->GetBlockAlign() << std::endl;
    std::cout << "BitsPerSample: " << srcWav->GetBitsPerSample() << std::endl;
    std::cout << "Subchunk2Id: " << srcWav->GetSubchunk2Id() << std::endl;
    std::cout << "Subchunk2Size: " << srcWav->GetSubchunk2Size() << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    return EXIT_SUCCESS;
}
