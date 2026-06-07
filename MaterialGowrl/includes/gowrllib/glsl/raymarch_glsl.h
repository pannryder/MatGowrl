#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline std::string densityWrapper(const std::string& funcName,
            const std::string& densityExpr,
            bool  isSDF = false,
            float sdfScale = 5.0f)
        {
            std::string body;
            if (isSDF)
                body = "    return clamp(-(" + densityExpr + ") * "
                + std::to_string(sdfScale) + ", 0.0, 1.0);\n";
            else
                body = "    return clamp(" + densityExpr + ", 0.0, 1.0);\n";

            return "float " + funcName + "(vec3 pos) {\n" + body + "}\n\n";
        }

        inline std::string marchFloat(const std::string& funcName,
            const std::string& densityFuncName,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float densityScale = 1.0f)
        {
            std::string s = std::to_string(steps);
            std::string ss = std::to_string(stepSize);
            std::string md = std::to_string(maxDist);
            std::string ds = std::to_string(densityScale);

            return
                "float " + funcName + "() {\n"
                "    vec3  rayDir = normalize(fragPos - u_camPos);\n"
                "    float acc    = 0.0;\n"
                "    for (int i = 0; i < " + s + "; i++) {\n"
                "        float t = float(i) * " + ss + ";\n"
                "        if (t > " + md + " || acc >= 0.99) break;\n"
                "        vec3  pos = fragPos + rayDir * t;\n"
                "        float d   = " + densityFuncName + "(pos)"
                " * " + ds + " * " + ss + ";\n"
                "        acc += d * (1.0 - acc);\n"
                "    }\n"
                "    return clamp(acc, 0.0, 1.0);\n"
                "}\n";
        }

        inline std::string marchVec3(const std::string& funcName,
            const std::string& densityFuncName,
            const std::string& colourExpr,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float densityScale = 1.0f)
        {
            std::string s = std::to_string(steps);
            std::string ss = std::to_string(stepSize);
            std::string md = std::to_string(maxDist);
            std::string ds = std::to_string(densityScale);

            return
                "vec3 " + funcName + "() {\n"
                "    vec3  rayDir = normalize(fragPos - u_camPos);\n"
                "    vec3  col    = vec3(0.0);\n"
                "    float acc    = 0.0;\n"
                "    for (int i = 0; i < " + s + "; i++) {\n"
                "        float t = float(i) * " + ss + ";\n"
                "        if (t > " + md + " || acc >= 0.99) break;\n"
                "        vec3  pos = fragPos + rayDir * t;\n"
                "        float d   = " + densityFuncName + "(pos)"
                " * " + ds + " * " + ss + ";\n"
                "        vec3  c   = " + colourExpr + ";\n"
                "        col  += c * d * (1.0 - acc);\n"
                "        acc  += d * (1.0 - acc);\n"
                "    }\n"
                "    return col;\n"
                "}\n";
        }

        inline std::string marchDistance(const std::string& funcName,
            const std::string& densityFuncName,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float threshold = 0.1f)
        {
            std::string s = std::to_string(steps);
            std::string ss = std::to_string(stepSize);
            std::string md = std::to_string(maxDist);
            std::string thr = std::to_string(threshold);

            return
                "float " + funcName + "() {\n"
                "    vec3 rayDir = normalize(fragPos - u_camPos);\n"
                "    for (int i = 0; i < " + s + "; i++) {\n"
                "        float t = float(i) * " + ss + ";\n"
                "        if (t > " + md + ") break;\n"
                "        vec3 pos = fragPos + rayDir * t;\n"
                "        if (" + densityFuncName + "(pos) >= " + thr + ")\n"
                "            return t / " + md + ";\n"
                "    }\n"
                "    return 1.0;\n"
                "}\n";
        }

    } // namespace glsl
} // namespace gowrllib