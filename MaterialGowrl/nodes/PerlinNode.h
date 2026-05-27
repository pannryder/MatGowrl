#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"
#include "gowrllib/glsl/perlin_glsl.h"

class PerlinNode : public ImFlow::BaseNode {
public:
    PerlinNode() {
        setTitle("Perlin Noise");
        setStyle(EditorStyle::noiseStyle());

        addIN<ShaderNode>("Offset X", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Y", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            // Use pin expression if connected, otherwise bake slider value
            std::string offX = inPin("Offset X")->isConnected()
                ? getInVal<ShaderNode>("Offset X").expression
                : std::to_string(m_offsetX);

            std::string offY = inPin("Offset Y")->isConnected()
                ? getInVal<ShaderNode>("Offset Y").expression
                : std::to_string(m_offsetY);
            // Build the GLSL expression with current parameter values
            // baked in as literals
            std::string expr =
                "perlin_frac2_norm("
                "uv.x / " + std::to_string(m_scale) + " + (" + offX + "), "
                "uv.y / " + std::to_string(m_scale) + " + (" + offY + "), "
                + std::to_string(m_octaves) + ", "
                + std::to_string(m_persistence) + ", "
                + std::to_string(m_detail) + ", "
                + std::to_string(m_seed) + ")";

            // Merge upstream function maps if pins are connected
            ShaderNode result(expr, gowrllib::glsl::perlin, "perlin");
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
        // Only show offset sliders when pins are unconnected
        if (!inPin("Offset X")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset X", &m_offsetX, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Y")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Y", &m_offsetY, 0.1f, -100.0f, 100.0f);
        }
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderInt("Octaves", &m_octaves, 1, 8);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Persistence", &m_persistence, 0.1f, 4.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Detail", &m_detail, 0.1f, 0.9f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragInt("Seed", &m_seed, 1, 0, 99999);
    }

private:
    float m_scale = 0.05f;
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
    int   m_octaves = 4;
    float m_persistence = 2.0f;
    float m_detail = 0.5f;
    int   m_seed = 0;
};