#pragma once
#include <cstdint>

namespace decoy_guard {

void initDecoySubsystem();
void tickDecoyFrame();
bool isDecoyCanaryTripped() noexcept;

}
