#pragma once
#include <jni.h>

#ifdef __cplusplus
extern "C"
{
#endif

    JNIEXPORT jlong JNICALL
    Java_app_guardian_nativecore_GuardianNative_create(
        JNIEnv *, jobject);

    JNIEXPORT void JNICALL
    Java_app_guardian_nativecore_GuardianNative_destroy(
        JNIEnv *, jobject, jlong handle);

    JNIEXPORT void JNICALL
    Java_app_guardian_nativecore_GuardianNative_updateState(
        JNIEnv *, jobject,
        jlong handle,
        jint level,
        jdouble lat,
        jdouble lon);

    JNIEXPORT jobjectArray JNICALL
    Java_app_guardian_nativecore_GuardianNative_getHistory(
        JNIEnv *, jobject,
        jlong handle);

#ifdef __cplusplus
}
#endif
