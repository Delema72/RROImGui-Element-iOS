#pragma once
void RRO_DiagnosticsStart();
void RRO_DiagnosticsStage(const char* stage);
int RRO_DiagnosticHook(void* address, void* replacement, void** original, int sourceLine);

bool RRO_HookBackendFailed();
