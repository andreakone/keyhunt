/*
 * Keyhunt Android JNI Support Library
 * Developed for optimal mobile execution of Keyhunt C++ engine
 */

#include <jni.h>
#include <string>
#include <thread>
#include <android/log.h>

#define LOG_TAG "KeyhuntJNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

extern "C" JNIEXPORT jstring JNICALL
Java_com_albertobsd_keyhunt_KeyhuntNative_getCpuArchitecture(JNIEnv* env, jobject /* this */) {
#if defined(__aarch64__)
    std::string arch = "ARMv8-A (64-bit AArch64 + NEON SIMD)";
#elif defined(__arm__)
    std::string arch = "ARMv7-A (32-bit ARM + NEON)";
#elif defined(__x86_64__)
    std::string arch = "x86_64 (64-bit + SSSE3)";
#else
    std::string arch = "Generic Native ABI";
#endif
    return env->NewStringUTF(arch.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_albertobsd_keyhunt_KeyhuntNative_getCpuCoreCount(JNIEnv* /* env */, jobject /* this */) {
    unsigned int cores = std::thread::hardware_concurrency();
    if (cores == 0) cores = 4;
    return static_cast<jint>(cores);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_albertobsd_keyhunt_KeyhuntNative_getVersion(JNIEnv* env, jobject /* this */) {
    return env->NewStringUTF("0.2.230519-Android");
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_albertobsd_keyhunt_KeyhuntNative_isNeonSupported(JNIEnv* /* env */, jobject /* this */) {
#if defined(__aarch64__) || defined(__arm__)
    return JNI_TRUE;
#else
    return JNI_FALSE;
#endif
}
