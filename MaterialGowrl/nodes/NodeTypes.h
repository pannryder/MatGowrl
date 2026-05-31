#pragma once
#include <string>
#include <map>

enum class ShaderNodeType {
    Float, // greyscale scalar
    Vec3,   // colour
    Volume   // scalar density evaluated at vec3 pos
};

struct ShaderNode {
    std::string expression;
    std::map<std::string, std::string> functionMap;
    ShaderNodeType type = ShaderNodeType::Float;

    ShaderNode() : expression("0.0"), type(ShaderNodeType::Float) {}

    ShaderNode(std::string expr,
        const std::string& functions,
        const std::string& tag,
        ShaderNodeType t = ShaderNodeType::Float)
        : expression(std::move(expr))
        , type(t)
    {
        if (!tag.empty())
            functionMap[tag] = functions;
    }

    void mergeFunctions(const ShaderNode& other) {
        for (const auto& pair : other.functionMap)
            functionMap[pair.first] = pair.second;
    }

    std::string assembleFunctions() const {
        std::string result;
        for (const auto& pair : functionMap)
            result += pair.second;
        return result;
    }

    bool operator==(const ShaderNode& o) const { return false; }
    bool operator!=(const ShaderNode& o) const { return true; }
};

// Helpers

inline std::string toVec3(const ShaderNode& node) {
    if (node.type == ShaderNodeType::Vec3)
        return node.expression;
    return "vec3(" + node.expression + ")";
}

// Returns the dominant type — vec3 wins over float
inline ShaderNodeType dominantType(const ShaderNode& a, const ShaderNode& b) {
    if (a.type == ShaderNodeType::Vec3 || b.type == ShaderNodeType::Vec3)
        return ShaderNodeType::Vec3;
    return ShaderNodeType::Float;
}