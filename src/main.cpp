#include "../include/Encoder.h"

int main(int argc, char *argv[]) {
    auto encoder = std::unique_ptr<se::Encoder>(new se::Encoder("../other/test3.jpg"));
    encoder->EnableDebugOutput(true);
    encoder->process();
    encoder->save("../other/output.wav");

    return 0;
}
