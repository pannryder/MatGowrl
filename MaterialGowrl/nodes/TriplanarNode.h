#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "glsl/triplanar_glsl.h"

class TriplanarNode : public ImFlow::BaseNode {
public:
    TriplanarNode() {
        setTitle("Triplanar");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& input = getInVal<ShaderNode>("Input");

            std::string s = std::to_string(m_scale);
            std::string sharp = std::to_string(m_sharpness);

            // Substitute world-space projections for uv in each axis
            std::string exprXY = replaceAll(input.expression,
                "vec2(uv.x, uv.y)",
                "vec2(fragPos.x, fragPos.y) * " + s);

            std::string exprXZ = replaceAll(input.expression,
                "vec2(uv.x, uv.y)",
                "vec2(fragPos.x, fragPos.z) * " + s);

            std::string exprYZ = replaceAll(input.expression,
                "vec2(uv.x, uv.y)",
                "vec2(fragPos.y, fragPos.z) * " + s);

            std::string w =
                "triplanar_weights(normalize(normal), " + sharp + ")";

            std::string blendExpr =
                "(" + w + ".x * (" + exprXY + ")"
                " + " + w + ".y * (" + exprXZ + ")"
                " + " + w + ".z * (" + exprYZ + "))";

            ShaderNode result(blendExpr, gowrllib::glsl::triplanar,
                "triplanar", input.type);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 2.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Sharpness", &m_sharpness, 1.0f, 16.0f);
    }

private:
    static std::string replaceAll(std::string str,
        const std::string& from,
        const std::string& to)
    {
        size_t pos = 0;
        while ((pos = str.find(from, pos)) != std::string::npos) {
            str.replace(pos, from.length(), to);
            pos += to.length();
        }
        return str;
    }

    float m_scale = 1.0f;
    float m_sharpness = 4.0f;
};