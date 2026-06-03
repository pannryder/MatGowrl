#pragma once

#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"
#include "gowrllib/glsl/perlin_glsl.h"
#include "gowrllib/glsl/simplex_glsl.h"
#include "gowrllib/glsl/voronoi_glsl.h"

// -----------------------------------------------------------------------------------------------------------------
// PERLIN VOLUME

class PerlinVolumeNode : public ImFlow::BaseNode {
public:
    PerlinVolumeNode() {
        setTitle("Perlin Volume");
        setStyle(EditorStyle::noiseStyle());

        addIN<ShaderNode>("Offset X", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Y", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Z", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });


        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string offX = inPin("Offset X")->isConnected()
                ? getInVal<ShaderNode>("Offset X").expression
                : std::to_string(m_offsetX);

            std::string offY = inPin("Offset Y")->isConnected()
                ? getInVal<ShaderNode>("Offset Y").expression
                : std::to_string(m_offsetY);

            std::string offZ = inPin("Offset Z")->isConnected()
                ? getInVal<ShaderNode>("Offset Z").expression
                : std::to_string(m_offsetZ);

            std::string expr =
                "perlin_frac3_norm_at("
                "pos / " + std::to_string(m_scale) + " + "
                "vec3(" + offX + ", " + offY + ", " + offZ + "), "
                + std::to_string(m_octaves) + ", "
                + std::to_string(m_persistence) + ", "
                + std::to_string(m_detail) + ", "
                + std::to_string(m_seed) + ")";

            ShaderNode result(expr, gowrllib::glsl::perlin,
                "perlin", ShaderNodeType::Volume);
            if (inPin("Offset X")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset X"));
            if (inPin("Offset Y")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Y"));
            if (inPin("Offset Z")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Z"));
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 2.0f);
        if (!inPin("Offset X")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset X", &m_offsetX, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Y")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Y", &m_offsetY, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Z")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Z", &m_offsetZ, 0.1f, -100.0f, 100.0f);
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
    float m_scale = 0.5f;
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
    float m_offsetZ = 0.0f;
    int   m_octaves = 4;
    float m_persistence = 2.0f;
    float m_detail = 0.5f;
    int   m_seed = 0;
};

// -----------------------------------------------------------------------------------------------------------------
// SIMPLEX VOLUME

class SimplexVolumeNode : public ImFlow::BaseNode {
public:
    SimplexVolumeNode() {
        setTitle("Simplex Volume");
        setStyle(EditorStyle::noiseStyle());

        addIN<ShaderNode>("Offset X", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Y", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Z", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string offX = inPin("Offset X")->isConnected()
                ? getInVal<ShaderNode>("Offset X").expression
                : std::to_string(m_offsetX);

            std::string offY = inPin("Offset Y")->isConnected()
                ? getInVal<ShaderNode>("Offset Y").expression
                : std::to_string(m_offsetY);

            std::string offZ = inPin("Offset Z")->isConnected()
                ? getInVal<ShaderNode>("Offset Z").expression
                : std::to_string(m_offsetZ);

            std::string expr =
                "simplex_frac3_norm_at("
                "pos / " + std::to_string(m_scale) + " + "
                "vec3(" + offX + ", " + offY + ", " + offZ + "), "
                + std::to_string(m_octaves) + ", "
                + std::to_string(m_persistence) + ", "
                + std::to_string(m_detail) + ", "
                + std::to_string(m_seed) + ")";

            ShaderNode result(expr, gowrllib::glsl::simplex,
                "simplex", ShaderNodeType::Volume);
            if (inPin("Offset X")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset X"));
            if (inPin("Offset Y")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Y"));
            if (inPin("Offset Z")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Z"));
            return result;
                });

    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 2.0f);
        if (!inPin("Offset X")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset X", &m_offsetX, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Y")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Y", &m_offsetY, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Z")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Z", &m_offsetZ, 0.1f, -100.0f, 100.0f);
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
    float m_scale = 0.5f;
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
    float m_offsetZ = 0.0f;
    int   m_octaves = 4;
    float m_persistence = 2.0f;
    float m_detail = 0.5f;
    int   m_seed = 0;
};

// -----------------------------------------------------------------------------------------------------------------
// VORONOI VOLUME

class VoronoiVolumeNode : public ImFlow::BaseNode {
public:
    VoronoiVolumeNode() {
        setTitle("Voronoi Volume");
        setStyle(EditorStyle::noiseStyle());

        addIN<ShaderNode>("Offset X", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Y", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Offset Z", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string offX = inPin("Offset X")->isConnected()
                ? getInVal<ShaderNode>("Offset X").expression
                : std::to_string(m_offsetX);

            std::string offY = inPin("Offset Y")->isConnected()
                ? getInVal<ShaderNode>("Offset Y").expression
                : std::to_string(m_offsetY);

            std::string offZ = inPin("Offset Z")->isConnected()
                ? getInVal<ShaderNode>("Offset Z").expression
                : std::to_string(m_offsetZ);

            std::string expr =
                "voronoi_noise3_at("
                "pos / " + std::to_string(m_scale) + " + "
                "vec3(" + offX + ", " + offY + ", " + offZ + "), "
                + std::to_string(m_jitter) + ", "
                + std::to_string(m_exponent) + ", "
                + std::to_string(m_outputMode) + ", "
                + std::to_string(m_calculation) + ")";

            ShaderNode result(expr, gowrllib::glsl::voronoi,
                "voronoi", ShaderNodeType::Volume);
            if (inPin("Offset X")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset X"));
            if (inPin("Offset Y")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Y"));
            if (inPin("Offset Z")->isConnected())
                result.mergeFunctions(getInVal<ShaderNode>("Offset Z"));
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 2.0f);
        if (!inPin("Offset X")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset X", &m_offsetX, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Y")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Y", &m_offsetY, 0.1f, -100.0f, 100.0f);
        }
        if (!inPin("Offset Z")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("Offset Z", &m_offsetZ, 0.1f, -100.0f, 100.0f);
        }
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Jitter", &m_jitter, 0.0f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Output", &m_outputMode, m_outputModes, IM_ARRAYSIZE(m_outputModes));
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Distance", &m_calculation, m_calculations, IM_ARRAYSIZE(m_calculations));
        if (m_calculation == 3) { // Minkowski
            ImGui::SetNextItemWidth(120.f);
            ImGui::SliderFloat("Exponent", &m_exponent, 0.5f, 32.0f);
        }
    }

private:
    float       m_scale = 0.5f;
    float       m_offsetX = 0.0f;
    float       m_offsetY = 0.0f;
    float       m_offsetZ = 0.0f;
    float       m_jitter = 1.0f;
    float       m_exponent = 0.5f;
    int         m_outputMode = 0;
    int         m_calculation = 0;
    const char* m_outputModes[4] = { "F1", "F2", "F2-F1", "Diagram" };
    const char* m_calculations[4] = { "Euclidean", "Manhattan", "Chebyshev", "Minkowski" };
};