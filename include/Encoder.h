#ifndef ENCODER_H
#define ENCODER_H

#include <cstdint>
#include <iostream>
#include <math.h>
#include <cstdint> //max int
#include "CImg.h"
#include "../include/WavFile.h"

namespace se {

enum class seResult {
    SUCCESS = 0
};

class Encoder {
public:
    Encoder(std::string srcPath);
    seResult process();
    seResult save(std::string dstPath);
    void EnableDebugOutput(bool val);
    uint32_t GetProgress();

private:
    uint32_t getGsPixel(std::unique_ptr<cimg_library::CImg<u_char> > &src, uint32_t &x, uint32_t &y);
    void debugInfo();

    std::unique_ptr<cimg_library::CImg<u_char>> _src;

    std::string _srcPath;
    std::string _dstPath;
    uint32_t _spectralRes;
    double _lowFreqLimit;
    double _highFreqLimit;
    uint32_t _pixelPerSecond;
    uint32_t _fs;

    double _freqStepHz;
    uint32_t _timeStepSamples;
    double _resizeRatio;

    bool _enableDebug;
    bool _performTailoff;
    double _tailoffFactor;

    std::vector<int16_t> _buffer;
    uint32_t _progress;
};

}

#endif
