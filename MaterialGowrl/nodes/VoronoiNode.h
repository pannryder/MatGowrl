#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"
#include "gowrllib/glsl/voronoi_glsl.h"

class VoronoiNode : public ImFlow::BaseNode {
public:
    VoronoiNode() {
        setTitle("Voronoi Noise");
        setStyle(EditorStyle::noiseStyle());

        addIN<ShaderNode>("Offset X", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Y", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string offX = inPin("Offset X")->isConnected()
                ? getInVal<ShaderNode>("Offset X").expression
                : std::to_string(m_offsetX);

            std::string offY = inPin("Offset Y")->isConnected()
                ? getInVal<ShaderNode>("Offset Y").expression
                : std::to_string(m_offsetY);

            std::string expr =
                "voronoi_frac2_at("
                "vec2(uv.x, uv.y) / " + std::to_string(m_scale) + " + "
                "vec2(" + offX + ", " + offY + "), "
                + std::to_string(m_jitter) + ", "
                + std::to_string(m_exponent) + ", "
                + std::to_string(m_outputMode) + ", "
                + std::to_string(m_calculation) + ", "
                + std::to_string(m_octaves) + ", "
                + std::to_string(m_persistence) + ", "
                + std::to_string(m_detail) + ", "
                + std::to_string(m_seed) + ")";

            ShaderNode result(expr, gowrllib::glsl::voronoi, "voronoi");
            if (inPin("Offset X")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset X"));
            if (inPin("Offset Y")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Y"));
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 0.5f);
        if (!inPin("Offset X")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset X", &m_offsetX, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Y")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Y", &m_offsetY, 0.1f, -100.0f, 100.0f);
        }
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Jitter", &m_jitter, 0.0f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderInt("Octaves", &m_octaves, 1, 8);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Persistence", &m_persistence, 0.1f, 4.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Detail", &m_detail, 0.1f, 0.9f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Output", &m_outputMode, m_outputModes, IM_ARRAYSIZE(m_outputModes));
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Distance", &m_calculation, m_calculations, IM_ARRAYSIZE(m_calculations));
        if (m_calculation == 3) { // Minkowski
            ImGui::SetNextItemWidth(120.f);
            ImGui::SliderFloat("Exponent", &m_exponent, 0.5f, 32.0f);
        }
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragInt("Seed", &m_seed, 1, 0, 99999);
    }

private:
    float m_scale = 0.05f;
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
    float m_jitter = 1.0f;
    float m_exponent = 0.5f;
    int   m_octaves = 1;
    float m_persistence = 1.0f;
    float m_detail = 1.0f;
    int   m_outputMode = 0;
    int   m_calculation = 0;
    int   m_seed = 0;

    const char* m_outputModes[4] = { "F1", "F2", "F2 - F1", "Diagram" };
    const char* m_calculations[4] = { "Euclidean", "Manhattan", "Chebyshev", "Minkowski"};
};