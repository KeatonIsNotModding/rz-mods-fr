#include <jni.h>
#include <android/log.h>
#include <pthread.h>
#include <dlfcn.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>

#define LOG_TAG "RZMOD"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,  LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN,  LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Minimal IL2CPP forward declarations
struct Il2CppDomain;
struct Il2CppAssembly;
struct Il2CppImage;
struct Il2CppClass;
struct MethodInfo;
struct FieldInfo;
struct Il2CppObject;
struct Il2CppString;

namespace {
    void* g_il2cpp_handle = nullptr;

    // Function pointer stubs resolved at runtime from libil2cpp.so
    Il2CppDomain* (*il2cpp_domain_get)() = nullptr;
    const Il2CppAssembly** (*il2cpp_domain_get_assemblies)(const Il2CppDomain*, size_t*) = nullptr;
    const Il2CppImage* (*il2cpp_assembly_get_image)(const Il2CppAssembly*) = nullptr;
    Il2CppClass* (*il2cpp_class_from_name)(const Il2CppImage*, const char*, const char*) = nullptr;
    MethodInfo* (*il2cpp_class_get_method_from_name)(Il2CppClass*, const char*, int) = nullptr;
    void* (*il2cpp_thread_attach)(Il2CppDomain*) = nullptr;
    void (*il2cpp_thread_detach)(void*) = nullptr;

    template <typename T>
    T sym(const char* name) {
        if (!g_il2cpp_handle) return nullptr;
        return reinterpret_cast<T>(dlsym(g_il2cpp_handle, name));
    }

    bool resolve_il2cpp_api() {
        il2cpp_domain_get = sym<decltype(il2cpp_domain_get)>("il2cpp_domain_get");
        il2cpp_domain_get_assemblies = sym<decltype(il2cpp_domain_get_assemblies)>("il2cpp_domain_get_assemblies");
        il2cpp_assembly_get_image = sym<decltype(il2cpp_assembly_get_image)>("il2cpp_assembly_get_image");
        il2cpp_class_from_name = sym<decltype(il2cpp_class_from_name)>("il2cpp_class_from_name");
        il2cpp_class_get_method_from_name = sym<decltype(il2cpp_class_get_method_from_name)>("il2cpp_class_get_method_from_name");
        il2cpp_thread_attach = sym<decltype(il2cpp_thread_attach)>("il2cpp_thread_attach");
        il2cpp_thread_detach = sym<decltype(il2cpp_thread_detach)>("il2cpp_thread_detach");

        return il2cpp_domain_get && il2cpp_domain_get_assemblies &&
               il2cpp_assembly_get_image && il2cpp_class_from_name &&
               il2cpp_thread_attach && il2cpp_thread_detach;
    }

    void* init_thread(void*) {
        LOGI("rzmod init thread started");

        // Wait for libil2cpp.so to be loaded by Unity
        for (int i = 0; i < 60; ++i) {
            g_il2cpp_handle = dlopen("libil2cpp.so", RTLD_NOLOAD);
            if (g_il2cpp_handle) break;
            usleep(250000); // 250ms
        }

        if (!g_il2cpp_handle) {
            LOGE("libil2cpp.so not found after waiting");
            return nullptr;
        }

        if (!resolve_il2cpp_api()) {
            LOGE("failed to resolve core IL2CPP API symbols");
            return nullptr;
        }

        Il2CppDomain* domain = il2cpp_domain_get();
        if (!domain) {
            LOGE("il2cpp_domain_get returned null");
            return nullptr;
        }

        void* attached_thread = il2cpp_thread_attach(domain);
        LOGI("attached to IL2CPP domain: %p (thread=%p)", domain, attached_thread);

        // TODO: Add your Unity/IL2CPP class lookups, hooks, and UI logic here.

        if (attached_thread) {
            il2cpp_thread_detach(attached_thread);
        }
        return nullptr;
    }
} // namespace

__attribute__((constructor))
void rzmod_entry() {
    LOGI("librzmod.so constructed");
    pthread_t tid;
    if (pthread_create(&tid, nullptr, init_thread, nullptr) == 0) {
        pthread_detach(tid);
    } else {
        LOGE("failed to create init thread");
    }
}
