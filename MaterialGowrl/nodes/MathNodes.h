#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"
#include "gowrllib/gowrllib.h"

///////////
/// ADD ///
///////////

class AddNode : public ImFlow::BaseNode {
public:
    AddNode() {
        setTitle("Add");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3)
                expr = "clamp(" + toVec3(a) + " + " + toVec3(b) + ", vec3(0.0), vec3(1.0))";
            else
                expr = "clamp((" + a.expression + ") + (" + b.expression + "), 0.0, 1.0)";

            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

///////////////
/// SUBTRACT //
///////////////

class SubtractNode : public ImFlow::BaseNode {
public:
    SubtractNode() {
        setTitle("Subtract");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3)
                expr = "clamp(" + toVec3(a) + " - " + toVec3(b) + ", vec3(0.0), vec3(1.0))";
            else
                expr = "clamp((" + a.expression + ") - (" + b.expression + "), 0.0, 1.0)";
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

////////////////
/// MULTIPLY ///
////////////////

class MultiplyNode : public ImFlow::BaseNode {
public:
    MultiplyNode() {
        setTitle("Multiply");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3)
                expr = toVec3(a) + " * " + toVec3(b);
            else
                expr = "(" + a.expression + ") * (" + b.expression + ")";
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

//////////////
/// DIVIDE ///
//////////////

class DivideNode : public ImFlow::BaseNode {
public:
    DivideNode() {
        setTitle("Divide");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3)
                expr = "clamp(" + toVec3(a) + " / max(" + toVec3(b) + ", vec3(0.0001)), vec3(0.0), vec3(1.0))";
            else
                expr = "clamp((" + a.expression + ") / max((" + b.expression + "), 0.0001), 0.0, 1.0)";
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

///////////////
/// OVERLAY ////////////////////////////////////////
/// Result = A < 0.5 ? 2*A*B : 1 - 2*(1-A)*(1-B) ///
////////////////////////////////////////////////////

class OverlayNode : public ImFlow::BaseNode {
public:
    OverlayNode() {
        setTitle("Overlay");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3) {
                // Per-channel overlay using mix and step
                // step(0.5, x) returns 1.0 if x >= 0.5, else 0.0
                // mix selects between dark and light formula per channel
                std::string av = toVec3(a);
                std::string bv = toVec3(b);
                expr =
                    "mix("
                    "2.0 * " + av + " * " + bv + ", "
                    "vec3(1.0) - 2.0 * (vec3(1.0) - " + av + ") * (vec3(1.0) - " + bv + "), "
                    "step(vec3(0.5), " + av + "))";
            }
            else {
                expr =
                    "((" + a.expression + ") < 0.5 ? "
                    "2.0 * (" + a.expression + ") * (" + b.expression + ") : "
                    "1.0 - 2.0 * (1.0 - (" + a.expression + ")) * (1.0 - (" + b.expression + ")))";
            }
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

//////////////////
/// DIFFERENCE /////////
/// Result = |A - B| ///
////////////////////////

class DifferenceNode : public ImFlow::BaseNode {
public:
    DifferenceNode() {
        setTitle("Difference");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3)
                expr = "abs(" + toVec3(a) + " - " + toVec3(b) + ")";
            else
                expr = "abs((" + a.expression + ") - (" + b.expression + "))";
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};

/////////////////
/// EXCLUSION ////////////////
/// Result = A + B - 2*A*B ///
//////////////////////////////

class ExclusionNode : public ImFlow::BaseNode {
public:
    ExclusionNode() {
        setTitle("Exclusion");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);

            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;
            if (outType == ShaderNodeType::Vec3) {
                std::string av = toVec3(a);
                std::string bv = toVec3(b);
                expr = av + " + " + bv + " - 2.0 * " + av + " * " + bv;
            }
            else {
                expr =
                    "(" + a.expression + ") + (" + b.expression + ") - "
                    "2.0 * (" + a.expression + ") * (" + b.expression + ")";
            }
            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
};


/////////////////
/// LESS THAN ////////////////////////////////
/// Returns 1.0 where A < B; otherwise 0.0 ///
//////////////////////////////////////////////

class LessThanNode : public ImFlow::BaseNode {
public:
    LessThanNode() {
        setTitle("Less Than");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);
            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;

            if (outType == ShaderNodeType::Vec3)
                expr = "vec3(lessThan(" + toVec3(a) + ", " + toVec3(b) + "))";
            else
                expr = "((" + a.expression + ") < (" + b.expression + ") ? 1.0 : 0.0)";

            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.5f;
};

////////////////////
/// GREATER THAN /////////////////////////////
/// Returns 1.0 where A > B; otherwise 0.0 ///
//////////////////////////////////////////////

class GreaterThanNode : public ImFlow::BaseNode {
public:
    GreaterThanNode() {
        setTitle("Greater Than");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "", ShaderNodeType::Float);
            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "", ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);
            std::string expr;

            if (outType == ShaderNodeType::Vec3)
                expr = "vec3(greaterThan(" + toVec3(a) + ", " + toVec3(b) + "))";
            else
                expr = "((" + a.expression + ") > (" + b.expression + ") ? 1.0 : 0.0)";

            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }
    }

private:
    float m_fallbackA = 0.5f;
    float m_fallbackB = 0.0f;
};