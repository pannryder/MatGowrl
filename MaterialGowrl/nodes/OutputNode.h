#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "QuadRenderer.h"
#include "gowrllib/glsl/shared_glsl.h"

class OutputNode : public ImFlow::BaseNode {
public:
    explicit OutputNode(QuadRenderer* renderer) : m_renderer(renderer) {
        setTitle("Output");
        setStyle(EditorStyle::outputStyle());
        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
    }

    void draw() override {}

    void evaluate() {
        if (!m_renderer) return;

        ImFlow::Pin* pin = inPin("Input");
        if (!pin || !pin->isConnected()) {
            m_renderer->buildShader(
                "    fragColor = vec4(0.1, 0.1, 0.1, 1.0);\n", "");
            m_lastMainBody = "    fragColor = vec4(0.1, 0.1, 0.1, 1.0);\n";
            m_lastFunctions = "";
            m_dirty = false;
            return;
        }

        const ShaderNode& node = getInVal<ShaderNode>("Input");
        m_lastFunctions = gowrllib::glsl::shared + node.assembleFunctions();

        if (node.type == ShaderNodeType::Vec3) {
            m_lastMainBody =
                "    vec3 col = " + node.expression + ";\n"
                "    fragColor = vec4(col, 1.0);\n";
        }
        else {
            m_lastMainBody =
                "    float val = " + node.expression + ";\n"
                "    fragColor = vec4(val, val, val, 1.0);\n";
        }

        m_renderer->buildShader(m_lastMainBody, m_lastFunctions);
        m_dirty = false;
    }

    // Accessors for the exporter
    const std::string& lastMainBody()  const { return m_lastMainBody; }
    const std::string& lastFunctions() const { return m_lastFunctions; }

    bool isDirty()  const { return m_dirty; }
    void markDirty() { m_dirty = true; }

private:
    QuadRenderer* m_renderer = nullptr;
    bool          m_dirty = true;
    std::string   m_lastMainBody;
    std::string   m_lastFunctions;
};