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
        if (!pin || !pin->isConnected()) return;

        const ShaderNode& node = getInVal<ShaderNode>("Input");

        // Always prepend shared GLSL (PERM table etc.)
        std::string functions = gowrllib::glsl::shared + node.assembleFunctions();
        m_renderer->buildShader(node.expression, functions);
        m_dirty = false;
    }

    bool isDirty()  const { return m_dirty; }
    void markDirty() { m_dirty = true; }

private:
    QuadRenderer* m_renderer = nullptr;
    bool          m_dirty = true;
};