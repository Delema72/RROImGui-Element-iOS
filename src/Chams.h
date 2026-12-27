#ifndef ZEFF_CHAMS
#define ZEFF_CHAMS
#include <vector>
#include <string>
#include <mutex>
#include "imgui.h"

inline std::vector<std::string> shaders;
inline std::mutex g_shadersMutex;
inline std::string mineShader = "unity_SHC";
inline int chamsint = 0;
inline ImVec4 inWallColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
inline ImVec4 visibleColor = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);

#endif
