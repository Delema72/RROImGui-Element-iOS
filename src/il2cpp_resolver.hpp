#pragma once
#include <cstdint>
#include <cstddef>

namespace il2cpp_res {

// Called from the main queue after an application scene becomes active.
void allowRuntimeInitialization();
bool init();
bool isReady();

void* getClass(const char* ns, const char* name);
void* getClassInAssembly(const char* assemblyName, const char* ns, const char* name);

// Returns native function pointer (*(void**)MethodInfo)
void* resolveMethod(const char* ns, const char* cls, const char* method, int paramCount = -1);
void* resolveMethodInAssembly(const char* assemblyName, const char* ns, const char* cls, const char* method, int paramCount = -1);
// Matches by parameter type substring list (comma-separated, e.g. "System.String,RoomOptions")
void* resolveMethodSig(const char* ns, const char* cls, const char* method, int paramCount, const char* paramTypesSubstr);

int32_t resolveFieldOffset(const char* ns, const char* cls, const char* fieldName);
void* getStaticFieldPtr(const char* ns, const char* cls, const char* fieldName);

bool stringNewAvailable();
void* stringNew(const char* utf8);
void* threadAttach();
void threadDetach(void* thread);

// Hook helper: resolves IL2CPP method and hooks via static Dobby
bool hookMethod(const char* ns, const char* cls, const char* method, int paramCount, void* hookFn, void** origFn);
bool hookMethodSig(const char* ns, const char* cls, const char* method, int paramCount, const char* paramTypesSubstr, void* hookFn, void** origFn);

} // namespace il2cpp_res
