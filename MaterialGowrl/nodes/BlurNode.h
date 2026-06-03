#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include <string>

#include "ImGuiTheme.h"

class BlurNode : public ImFlow::BaseNode {
    inline static int s_counter = 0;
    int m_id;

public:
    BlurNode() : m_id(s_counter++) {
        setTitle("Blur");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& input = getInVal<ShaderNode>("Input");

            std::string base = "blur_" + std::to_string(m_id);
            std::string ret = (input.type == ShaderNodeType::Vec3)
                ? "vec3" : "float";
            std::string zero = ret + "(0.0)";
            std::string steps = std::to_string(m_steps);
            std::string radius = std::to_string(m_radius);

            // Substitute the sample coordinate into the upstream expression
            std::string sampleExpr = replaceAll(
                input.expression, "vec2(uv.x, uv.y)", "blur_coord");

            // Sample wrapper
            std::string sampleFn =
                ret + " " + base + "_s(vec2 blur_coord) {\n"
                "    return " + sampleExpr + ";\n"
                "}\n\n";

            std::string blurFn;

            if (m_blurType == 0) {
                // Box blur, all samples weighted equally; fast but blocky
                blurFn =
                    ret + " " + base + "() {\n"
                    "    " + ret + " acc   = " + zero + ";\n"
                    "    float count = 0.0;\n"
                    "    float step  = " + radius + " / float(" + steps + ");\n"
                    "    for (int dy = -" + steps + "; dy <= " + steps + "; dy++) {\n"
                    "        for (int dx = -" + steps + "; dx <= " + steps + "; dx++) {\n"
                    "            vec2 off = vec2(float(dx), float(dy)) * step;\n"
                    "            acc   += " + base + "_s(vec2(uv.x + off.x, uv.y + off.y));\n"
                    "            count += 1.0;\n"
                    "        }\n"
                    "    }\n"
                    "    return acc / count;\n"
                    "}\n";
            }
            else {
                // Gaussian blur, weighted by distance from centre; softer but can get chuggy
                std::string sigma = std::to_string(m_radius * m_sigmaScale);
                std::string sigma2 = std::to_string(
                    m_radius * m_sigmaScale * m_radius * m_sigmaScale);

                blurFn =
                    ret + " " + base + "() {\n"
                    "    " + ret + " acc    = " + zero + ";\n"
                    "    float totalW = 0.0;\n"
                    "    float step   = " + radius + " / float(" + steps + ");\n"
                    "    for (int dy = -" + steps + "; dy <= " + steps + "; dy++) {\n"
                    "        for (int dx = -" + steps + "; dx <= " + steps + "; dx++) {\n"
                    "            float fdx = float(dx) * step;\n"
                    "            float fdy = float(dy) * step;\n"
                    "            float w   = exp(-0.5 * (fdx*fdx + fdy*fdy) / " + sigma2 + ");\n"
                    "            acc    += " + base + "_s(vec2(uv.x + fdx, uv.y + fdy)) * w;\n"
                    "            totalW += w;\n"
                    "        }\n"
                    "    }\n"
                    "    return acc / totalW;\n"
                    "}\n";
            }

            ShaderNode result(base + "()", sampleFn + blurFn,
                "zz_blur_" + std::to_string(m_id),
                input.type);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Type", &m_blurType, "Box\0Gaussian\0");

        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Radius", &m_radius, 0.001f, 0.001f, 0.2f);

        ImGui::SetNextItemWidth(90.f);
        ImGui::SliderInt("Quality", &m_steps, 1, 4);
        ImGui::SameLine();

        // Show sample count so the user knows the GPU cost
        int n = 2 * m_steps + 1;
        ImGui::TextDisabled("(%dx%d=%d)", n, n, n * n);

        if (m_blurType == 1) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::SliderFloat("Falloff", &m_sigmaScale, 0.1f, 2.0f);
            ImGui::SameLine();
            ImGui::TextDisabled("sigma=%.4f", m_radius * m_sigmaScale);
        }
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

    int   m_blurType = 0;
    float m_radius = 0.01f;
    int   m_steps = 1;     // half-kernel size: 1→3×3, 2→5×5, 3→7×7, 4→9×9
    float m_sigmaScale = 0.5f;  // sigma = radius * sigmaScale
};
