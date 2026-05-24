#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "gowrllib/gowrllib.h"

///////////
/// ADD ///
///////////

class AddNode : public ImFlow::BaseNode {
public:
    AddNode() {
        setTitle("Add");
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                return gowrllib::util::clamp(a(x, y) + b(x, y), 0.0f, 1.0f);
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                return gowrllib::util::clamp(a(x, y) - b(x, y), 0.0f, 1.0f);
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                return a(x, y) * b(x, y);
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                float bv = b(x, y);
                // Avoid division by zero
                if (bv < 0.0001f) return 0.0f;
                return gowrllib::util::clamp(a(x, y) / bv, 0.0f, 1.0f);
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                float av = a(x, y);
                float bv = b(x, y);
                return av < 0.5f
                    ? 2.0f * av * bv
                    : 1.0f - 2.0f * (1.0f - av) * (1.0f - bv);
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                return std::abs(a(x, y) - b(x, y));
                });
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
        setStyle(ImFlow::NodeStyle::cyan());

        addIN<NoiseFunc>("A", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<NoiseFunc>("B", NoiseFunc{}, [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            NoiseFunc a = getInVal<NoiseFunc>("A");
            NoiseFunc b = getInVal<NoiseFunc>("B");
            return NoiseFunc([a, b](float x, float y) -> float {
                float av = a(x, y);
                float bv = b(x, y);
                return av + bv - 2.0f * av * bv;
                });
                });
    }
};