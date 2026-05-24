#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "NoiseTexture.h"

class OutputNode : public ImFlow::BaseNode {
public:
    explicit OutputNode(NoiseTexture* tex) : m_tex(tex) {
        setTitle("Output");
        setStyle(ImFlow::NodeStyle::red());
        addIN<NoiseFunc>("Input", NoiseFunc{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
    }

    void draw() override {}

    void evaluate() {
        if (!m_tex) return;

        ImFlow::Pin* pin = inPin("Input");
        if (!pin || !pin->isConnected()) return;

        const NoiseFunc& fn = getInVal<NoiseFunc>("Input");
        if (fn) {
            m_tex->update([&fn](float x, float y) {
                return fn(x, y);
                });
        }

        m_dirty = false;
    }

    bool isDirty()    const { return m_dirty; }
    void markDirty() { m_dirty = true; }
    void clearDirty() { m_dirty = false; }

private:
    NoiseTexture* m_tex = nullptr;
    bool          m_dirty = true;
};