#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"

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
            std::string steps = std::to_string(m_steps);
            std::string stepSize = std::to_string(m_stepSize);
            std::string maxDist = std::to_string(m_maxDist);
            std::string dScale = std::to_string(m_densityScale);

            // Density wrapper; pos is the parameter, set by the march loop
            std::string densityFn =
                "float " + base + "_d(vec3 pos) {\n";
            if (m_fieldType == 0) {
                // Density field
                densityFn +=
                    "    return clamp(" + density.expression + ", 0.0, 1.0);\n";
            }
            else {
                // SDF field
                // negative = inside = dense, so invert it!
                densityFn +=
                    "    return clamp(-(" + density.expression + ") * "
                    + std::to_string(m_sdfScale) + ", 0.0, 1.0);\n";
            }
            densityFn += "}\n\n";

            if (inPin("Colour")->isConnected()) {
                const ShaderNode& colour = getInVal<ShaderNode>("Colour");

                // Colour march
                // front to back alpha compositing
                std::string marchFn = densityFn +
                    "vec3 " + base + "() {\n"
                    "    vec3  rayDir = normalize(fragPos - u_camPos);\n"
                    "    vec3  col    = vec3(0.0);\n"
                    "    float acc    = 0.0;\n"
                    "    for (int i = 0; i < " + steps + "; i++) {\n"
                    "        float t = float(i) * " + stepSize + ";\n"
                    "        if (t > " + maxDist + " || acc >= 0.99) break;\n"
                    "        vec3  pos = fragPos + rayDir * t;\n"
                    "        float d   = " + base + "_d(pos)"
                    " * " + dScale + " * " + stepSize + ";\n"
                    "        vec3  c   = " + toVec3(colour) + ";\n"
                    "        col      += c * d * (1.0 - acc);\n"
                    "        acc      += d * (1.0 - acc);\n"
                    "    }\n"
                    "    return col;\n"
                    "}\n";

                ShaderNode result(base + "()", marchFn,
                    "zz_" + base, ShaderNodeType::Vec3);
                result.mergeFunctions(density);
                result.mergeFunctions(colour);
                return result;

            }
            else {
                // Greyscale march
                std::string marchFn = densityFn +
                    "float " + base + "() {\n"
                    "    vec3  rayDir = normalize(fragPos - u_camPos);\n"
                    "    float acc    = 0.0;\n"
                    "    for (int i = 0; i < " + steps + "; i++) {\n"
                    "        float t = float(i) * " + stepSize + ";\n"
                    "        if (t > " + maxDist + " || acc >= 0.99) break;\n"
                    "        vec3  pos = fragPos + rayDir * t;\n"
                    "        float d   = " + base + "_d(pos)"
                    " * " + dScale + " * " + stepSize + ";\n"
                    "        acc      += d * (1.0 - acc);\n"
                    "    }\n"
                    "    return clamp(acc, 0.0, 1.0);\n"
                    "}\n";

                ShaderNode result(base + "()", marchFn,
                    "zz_" + base, ShaderNodeType::Float);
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


// -------------
// DISTANCE NODE
// Marches the ray and returns the normalised distance to the first
// point where the field exceeds a threshold — 0.0 = at surface,
// 1.0 = max distance or no hit. Feed into Gradient Ramp to colour by depth.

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
            std::string steps = std::to_string(m_steps);
            std::string stepSize = std::to_string(m_stepSize);
            std::string maxDist = std::to_string(m_maxDist);
            std::string threshold = std::to_string(m_threshold);

            // Density wrapper
            std::string densityFn =
                "float " + base + "_d(vec3 pos) {\n";
            if (m_fieldType == 0)
                densityFn +=
                "    return clamp(" + density.expression + ", 0.0, 1.0);\n";
            else
                densityFn +=
                "    return clamp(-(" + density.expression + ") * "
                + std::to_string(m_sdfScale) + ", 0.0, 1.0);\n";
            densityFn += "}\n\n";

            // March and return normalised depth at first threshold crossing
            std::string marchFn = densityFn +
                "float " + base + "() {\n"
                "    vec3 rayDir = normalize(fragPos - u_camPos);\n"
                "    for (int i = 0; i < " + steps + "; i++) {\n"
                "        float t = float(i) * " + stepSize + ";\n"
                "        if (t > " + maxDist + ") break;\n"
                "        vec3 pos = fragPos + rayDir * t;\n"
                "        if (" + base + "_d(pos) >= " + threshold + ")\n"
                "            return t / " + maxDist + ";\n"
                "    }\n"
                "    return 1.0;\n" // no hit
                "}\n";

            ShaderNode result(base + "()", marchFn,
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