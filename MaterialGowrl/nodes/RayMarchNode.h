#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"

class RayMarchNode : public ImFlow::BaseNode {
    // Unique ID per instance so generated function names don't collide
    inline static int s_counter = 0;
    int m_id;

public:
    RayMarchNode() : m_id(s_counter++) {
        setTitle("Ray March");
        setStyle(EditorStyle::outputStyle());

        addIN<ShaderNode>("Density", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("Colour", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& density = getInVal<ShaderNode>("Density");

            std::string base = "rm_" + std::to_string(m_id);
            std::string dFunc = base + "_d";

            // Library generates the density wrapper
            std::string glsl = gowrllib::glsl::densityWrapper(
                dFunc,
                density.expression,
                m_fieldType == 1,
                m_sdfScale);

            ShaderNodeType outType;

            if (inPin("Colour")->isConnected()) {
                const ShaderNode& colour = getInVal<ShaderNode>("Colour");
                // Library generates the colour march loop
                glsl += gowrllib::glsl::marchVec3(
                    base, dFunc,
                    toVec3(colour),
                    m_steps, m_stepSize, m_maxDist, m_densityScale);
                outType = ShaderNodeType::Vec3;

                ShaderNode result(base + "()", glsl,
                    "zz_" + base, outType);
                result.mergeFunctions(density);
                result.mergeFunctions(colour);
                return result;
            }
            else {
                // Library generates the greyscale march loop
                glsl += gowrllib::glsl::marchFloat(
                    base, dFunc,
                    m_steps, m_stepSize, m_maxDist, m_densityScale);
                outType = ShaderNodeType::Float;

                ShaderNode result(base + "()", glsl,
                    "zz_" + base, outType);
                result.mergeFunctions(density);
                return result;
            }
                });
    }


    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderInt("Steps", &m_steps, 8, 256);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Step Size", &m_stepSize, 0.001f, 0.001f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Max Dist", &m_maxDist, 0.1f, 0.1f, 20.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Density", &m_densityScale, 0.01f, 0.01f, 10.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Field", &m_fieldType, "Density\0SDF\0");
        if (m_fieldType == 1) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("SDF Scale", &m_sdfScale, 0.1f, 0.1f, 20.0f);
        }
    }

private:
    int   m_steps = 64;
    float m_stepSize = 0.05f;
    float m_maxDist = 3.0f;
    float m_densityScale = 1.0f;
    int   m_fieldType = 0;   // 0 = density field, 1 = SDF field
    float m_sdfScale = 5.0f; // SDF to density conversion scale
};


class DistanceNode : public ImFlow::BaseNode {
    inline static int s_counter = 0;
    int m_id;

public:
    DistanceNode() : m_id(s_counter++) {
        setTitle("Distance");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("Density", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& density = getInVal<ShaderNode>("Density");

            std::string base = "rdist_" + std::to_string(m_id);
            std::string dFunc = base + "_d";

            // Library generates both functions
            std::string glsl =
                gowrllib::glsl::densityWrapper(
                    dFunc,
                    density.expression,
                    m_fieldType == 1,
                    m_sdfScale)
                +
                gowrllib::glsl::marchDistance(
                    base, dFunc,
                    m_steps, m_stepSize,
                    m_maxDist, m_threshold);

            ShaderNode result(base + "()", glsl,
                "zz_" + base, ShaderNodeType::Float);
            result.mergeFunctions(density);
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderInt("Steps", &m_steps, 8, 256);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Step Size", &m_stepSize, 0.001f, 0.001f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Max Dist", &m_maxDist, 0.1f, 0.1f, 20.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Threshold", &m_threshold, 0.01f, 0.001f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Field", &m_fieldType, "Density\0SDF\0");
        if (m_fieldType == 1) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("SDF Scale", &m_sdfScale, 0.1f, 0.1f, 20.0f);
        }
    }

private:
    int   m_steps = 64;
    float m_stepSize = 0.05f;
    float m_maxDist = 3.0f;
    float m_threshold = 0.1f;
    int   m_fieldType = 0;
    float m_sdfScale = 5.0f;
};