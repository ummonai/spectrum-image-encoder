#include <iostream>
#include <future>
#include <chrono>
#include <thread>

#include "../include/Encoder.h"

void ProgressDisp(std::unique_ptr<se::Encoder> &encoder)
{
    uint32_t progress = encoder->GetProgress();

    while(progress<99) {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        progress = encoder->GetProgress();
        std::cout << progress << "%.." << std::endl;
    }
}

int main(int argc, char *argv[]) {
    auto encoder = std::unique_ptr<se::Encoder>(new se::Encoder("../other/klarens.jpg"));
    encoder->EnableDebugOutput(true);
    auto future = std::async(std::launch::async, ProgressDisp, std::ref(encoder));
    encoder->process();
    encoder->save("../other/output.wav");

    return 0;
}
