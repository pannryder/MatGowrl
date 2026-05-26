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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "clamp((" + a.expression + ") + (" + b.expression + "), 0.0, 1.0)";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "clamp((" + a.expression + ") - (" + b.expression + "), 0.0, 1.0)";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "(" + a.expression + ") * (" + b.expression + ")";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            // Guard against division by zero in GLSL
            std::string expr =
                "clamp((" + a.expression + ") / max((" + b.expression + "), 0.0001), 0.0, 1.0)";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            // Store inputs in temp vars to avoid evaluating them twice
            std::string expr =
                "((" + a.expression + ") < 0.5 ? "
                "2.0 * (" + a.expression + ") * (" + b.expression + ") : "
                "1.0 - 2.0 * (1.0 - (" + a.expression + ")) * (1.0 - (" + b.expression + ")))";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr = "abs((" + a.expression + ") - (" + b.expression + "))";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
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
            const ShaderNode& a = getInVal<ShaderNode>("A");
            const ShaderNode& b = getInVal<ShaderNode>("B");
            std::string expr =
                "(" + a.expression + ") + (" + b.expression + ") - "
                "2.0 * (" + a.expression + ") * (" + b.expression + ")";
            ShaderNode result(expr, "", "");
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }
};