#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "glsl/fresnel_glsl.h"
#include "ImGuiTheme.h"

class FresnelNode : public ImFlow::BaseNode {
public:
    FresnelNode() {
        setTitle("Fresnel");
        setStyle(EditorStyle::mathStyle());

        // Optional colour tint for the fresnel rim
        addIN<ShaderNode>("Colour", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string power = std::to_string(m_power);
            std::string bias = std::to_string(m_bias);

            std::string fresnelExpr =
                "clamp(fresnel_factor(" + power + ") + " + bias + ", 0.0, 1.0)";

            std::string expr;
            ShaderNodeType outType;

            if (inPin("Colour")->isConnected()) {
                // Multiply fresnel factor by colour input
                const ShaderNode& col = getInVal<ShaderNode>("Colour");
                std::string colExpr = (col.type == ShaderNodeType::Vec3)
                    ? col.expression
                    : "vec3(" + col.expression + ")";

                expr = colExpr + " * " + fresnelExpr;
                outType = ShaderNodeType::Vec3;
            }
            else {
                // Plain greyscale fresnel
                expr = fresnelExpr;
                outType = ShaderNodeType::Float;
            }

            ShaderNode result(expr, gowrllib::glsl::fresnel,
                "fresnel", outType);
            if (inPin("Colour")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Colour"));
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Power", &m_power, 0.1f, 10.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Bias", &m_bias, 0.0f, 1.0f);

        if (!inPin("Colour")->isConnected()) {
            ImGui::TextDisabled("(connect Colour for tint)");
        }
    }

private:
    float m_power = 2.0f;
    float m_bias = 0.0f;
};
