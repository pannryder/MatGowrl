#pragma once
#include <functional>
#include <string>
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

struct ShaderNode
{
    // The GLSL expression produced
    std::string expression;


    // Map of tag -> function block, automatically deduplicates
    // when nodes of the same type appear multiple times in the graph
    std::map<std::string, std::string> functionMap;

    ShaderNode() : expression("0.0") {}

    ShaderNode(std::string expr,
        const std::string& functions,
        const std::string& tag)
        : expression(std::move(expr))
    {
        if (!tag.empty())
            functionMap[tag] = functions;
    }

    // Merge another node's function map into this one
    // Used by math nodes to combine upstream contributions
    void mergeFunctions(const ShaderNode& other) {
        for (const auto& pair : other.functionMap)
            functionMap[pair.first] = pair.second;
    }

    // Assemble all function blocks into one string for the shader
    std::string assembleFunctions() const {
        std::string result;
        for (const auto& pair : functionMap)
            result += pair.second;
        return result;
    }

    // ImNodeFlow needs this to be comparable
    bool operator==(const NoiseFunc& other) const { return false; }
    bool operator!=(const NoiseFunc& other) const { return true; }
};