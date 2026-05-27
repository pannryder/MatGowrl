#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"

// Shared GLSL block for the time uniform
// Declared once via the tag system so multiple time nodes
// don't redeclare the uniform
static const std::string TIME_GLSL = "uniform float u_time;\n";

class TimeNode : public ImFlow::BaseNode {
public:
    TimeNode() {
        setTitle("Time");
        setStyle(EditorStyle::mathStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            // Scale and offset the time value in GLSL
            // so the user can control speed and start point
            std::string expr =
                "(u_time * " + std::to_string(m_speed) + " + "
                + std::to_string(m_offset) + ")";

            return ShaderNode(expr, TIME_GLSL, "time", ShaderNodeType::Float);
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Speed", &m_speed, 0.01f, 0.0f, 10.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Offset", &m_offset, 0.01f, -100.0f, 100.0f);
    }

private:
    float m_speed = 1.0f;
    float m_offset = 0.0f;
};