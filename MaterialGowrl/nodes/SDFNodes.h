#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"

// -----------------------------------------------------------------------------------------------------------------
// SDF SPHERE

class SDFSphereNode : public ImFlow::BaseNode {
public:
    SDFSphereNode() {
        setTitle("SDF Sphere");
        setStyle(EditorStyle::mathStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string expr =
                "sdf_sphere("
                "pos - vec3(" + std::to_string(m_cx) + ", "
                + std::to_string(m_cy) + ", "
                + std::to_string(m_cz) + "), "
                + std::to_string(m_radius) + ")";
            return ShaderNode(expr, gowrllib::glsl::sdf,
                "sdf", ShaderNodeType::Volume);
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Radius", &m_radius, 0.01f, 0.01f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Centre X", &m_cx, 0.01f, -5.0f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Centre Y", &m_cy, 0.01f, -5.0f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Centre Z", &m_cz, 0.01f, -5.0f, 5.0f);
    }

private:
    float m_radius = 0.5f;
    float m_cx = 0.0f, m_cy = 0.0f, m_cz = 0.0f;
};

// -----------------------------------------------------------------------------------------------------------------
// SDF BOX

class SDFBoxNode : public ImFlow::BaseNode {
public:
    SDFBoxNode() {
        setTitle("SDF Box");
        setStyle(EditorStyle::mathStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string expr =
                "sdf_box("
                "pos - vec3(" + std::to_string(m_cx) + ", "
                + std::to_string(m_cy) + ", "
                + std::to_string(m_cz) + "), "
                "vec3(" + std::to_string(m_hx) + ", "
                + std::to_string(m_hy) + ", "
                + std::to_string(m_hz) + "))";
            return ShaderNode(expr, gowrllib::glsl::sdf,
                "sdf", ShaderNodeType::Volume);
                });
    }

    void draw() override {
        ImGui::Text("Half Extents");
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("X##hx", &m_hx, 0.01f, 0.01f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Y##hy", &m_hy, 0.01f, 0.01f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Z##hz", &m_hz, 0.01f, 0.01f, 5.0f);
        ImGui::Text("Centre");
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("X##cx", &m_cx, 0.01f, -5.0f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Y##cy", &m_cy, 0.01f, -5.0f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Z##cz", &m_cz, 0.01f, -5.0f, 5.0f);
    }

private:
    float m_hx = 0.5f, m_hy = 0.5f, m_hz = 0.5f;
    float m_cx = 0.0f, m_cy = 0.0f, m_cz = 0.0f;
};

// -----------------------------------------------------------------------------------------------------------------
// SDF CAPSULE

class SDFCapsuleNode : public ImFlow::BaseNode {
public:
    SDFCapsuleNode() {
        setTitle("SDF Capsule");
        setStyle(EditorStyle::mathStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string expr =
                "sdf_capsule(pos, "
                + std::to_string(m_height) + ", "
                + std::to_string(m_radius) + ")";
            return ShaderNode(expr, gowrllib::glsl::sdf,
                "sdf", ShaderNodeType::Volume);
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Height", &m_height, 0.01f, 0.01f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Radius", &m_radius, 0.01f, 0.01f, 5.0f);
    }

private:
    float m_height = 1.0f;
    float m_radius = 0.3f;
};

// -----------------------------------------------------------------------------------------------------------------
// SDF TORUS

class SDFTorusNode : public ImFlow::BaseNode {
public:
    SDFTorusNode() {
        setTitle("SDF Torus");
        setStyle(EditorStyle::mathStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            std::string expr =
                "sdf_torus(pos, "
                + std::to_string(m_majorRadius) + ", "
                + std::to_string(m_minorRadius) + ")";
            return ShaderNode(expr, gowrllib::glsl::sdf,
                "sdf", ShaderNodeType::Volume);
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Major R", &m_majorRadius, 0.01f, 0.01f, 5.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Minor R", &m_minorRadius, 0.01f, 0.01f, 5.0f);
    }

private:
    float m_majorRadius = 0.5f;
    float m_minorRadius = 0.2f;
};

// -----------------------------------------------------------------------------------------------------------------
// SDF OPERATIONS

class SDFUnionNode : public ImFlow::BaseNode {
public:
    SDFUnionNode() {
        setTitle("SDF Union");
        setStyle(EditorStyle::mathStyle());
        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "sdf_union(" + a.expression + ", " + b.expression + ")";
            ShaderNode result(expr, gowrllib::glsl::sdf, "sdf", ShaderNodeType::Volume);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
};

class SDFIntersectNode : public ImFlow::BaseNode {
public:
    SDFIntersectNode() {
        setTitle("SDF Intersect");
        setStyle(EditorStyle::mathStyle());
        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "sdf_intersect(" + a.expression + ", " + b.expression + ")";
            ShaderNode result(expr, gowrllib::glsl::sdf, "sdf", ShaderNodeType::Volume);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
};

class SDFSubtractNode : public ImFlow::BaseNode {
public:
    SDFSubtractNode() {
        setTitle("SDF Subtract");
        setStyle(EditorStyle::mathStyle());
        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            // Subtracts B from A
            std::string expr = "sdf_subtract(" + a.expression + ", " + b.expression + ")";
            ShaderNode result(expr, gowrllib::glsl::sdf, "sdf", ShaderNodeType::Volume);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
};

class SDFSmoothUnionNode : public ImFlow::BaseNode {
public:
    SDFSmoothUnionNode() {
        setTitle("SDF Smooth Union");
        setStyle(EditorStyle::mathStyle());
        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr =
                "sdf_smooth_union(" + a.expression + ", "
                + b.expression + ", " + std::to_string(m_k) + ")";
            ShaderNode result(expr, gowrllib::glsl::sdf, "sdf", ShaderNodeType::Volume);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Blend", &m_k, 0.01f, 0.01f, 2.0f);
    }

private:
    float m_k = 0.3f;
};