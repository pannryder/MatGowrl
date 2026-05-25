#pragma once
#include <functional>
#include "ImNodeFlow.h"

struct NoiseFunc {
    std::function<float(float, float)> fn;

    // Default construct with a silent zero function
    NoiseFunc() : fn([](float, float) { return 0.0f; }) {}

    // Construct from a lambda
    NoiseFunc(std::function<float(float, float)> f) : fn(f) {}

    // ImNodeFlow needs this to be comparable
    bool operator==(const NoiseFunc& other) const { return false; }
    bool operator!=(const NoiseFunc& other) const { return true; }

    // Call operator so it works like a function
    float operator()(float x, float y) const { return fn(x, y); }

    // Bool check for validity
    explicit operator bool() const { return fn != nullptr; }

    std::shared_ptr<ImFlow::NodeStyle> noiseNode = ImFlow::NodeStyle::green();

};