#include "JniBridge.h"
#include "GuardianStateManager.h"
#include "GuardianRepository.h"

#include <memory>

static GuardianStateManager *fromHandle(jlong handle)
{
    return reinterpret_cast<GuardianStateManager *>(handle);
}

JNIEXPORT jlong JNICALL
Java_app_guardian_nativecore_GuardianNative_create(
    JNIEnv *, jobject)
{

    auto repo = std::make_unique<GuardianRepository>("safety.db");
    auto *manager = new GuardianStateManager(std::move(repo));
    return reinterpret_cast<jlong>(manager);
}

JNIEXPORT void JNICALL
Java_app_guardian_nativecore_GuardianNative_destroy(
    JNIEnv *, jobject, jlong handle)
{

    delete fromHandle(handle);
}

JNIEXPORT void JNICALL
Java_app_guardian_nativecore_GuardianNative_updateState(
    JNIEnv *, jobject,
    jlong handle,
    jint level,
    jdouble lat,
    jdouble lon)
{

    auto *mgr = fromHandle(handle);
    if (!mgr)
        return;

    mgr->updateState(
        static_cast<SafetyLevel>(level),
        lat,
        lon);
}

JNIEXPORT jobjectArray JNICALL
Java_app_guardian_nativecore_GuardianNative_getHistory(
    JNIEnv *env, jobject, jlong handle)
{

    auto *mgr = fromHandle(handle);
    if (!mgr)
        return nullptr;

    auto history = mgr->history();

    jclass entryCls = env->FindClass(
        "app/guardian/nativecore/GuardianEntry");

    jmethodID ctor = env->GetMethodID(
        entryCls, "<init>", "(IDDDJ)V");

    jobjectArray array = env->NewObjectArray(
        history.size(), entryCls, nullptr);

    for (size_t i = 0; i < history.size(); ++i)
    {
        const auto &e = history[i];

        jlong ts = std::chrono::duration_cast<std::chrono::milliseconds>(
                       e.timestamp.time_since_epoch())
                       .count();

        jobject obj = env->NewObject(
            entryCls,
            ctor,
            static_cast<jint>(e.level),
            e.lat,
            e.lon,
            ts);

        env->SetObjectArrayElement(array, i, obj);
        env->DeleteLocalRef(obj);
    }

    return array;
}
