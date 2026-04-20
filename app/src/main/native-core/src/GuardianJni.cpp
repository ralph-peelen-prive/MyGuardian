#ifdef __ANDROID__
#include < jni.h>

#include "GuardianStateManager.h"

static GuardianStateManager* fromHandle(jlong handle)
{
  return reinterpret_cast<GuardianStateManager*>(handle);
}

extern "C"
{
  // Maak een nieuwe manager
  JNIEXPORT jlong JNICALL
  Java_app_guardian_guardianNative_createManager(
      JNIEnv*, jobject)
  {
    return reinterpret_cast<jlong>(new GuardianStateManager());
  }

  // Opruimen
  JNIEXPORT void JNICALL
  Java_app_guardian_guardianNative_destroyManager(
      JNIEnv*, jobject, jlong handle)
  {
    delete fromHandle(handle);
  }

  // Status bijwerken
  JNIEXPORT void JNICALL
  Java_app_guardian_guardianNative_updateState(
      JNIEnv*, jobject,
      jlong handle,
      jint level,
      jdouble lat,
      jdouble lon)
  {
    fromHandle(handle)->updateState(
        static_cast<SafetyLevel>(level),
        lat,
        lon);
  }

  static jlong toMillis(
      const std::chrono::system_clock::time_point& tp)
  {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               tp.time_since_epoch())
        .count();
  }

  JNIEXPORT jobject JNICALL
  Java_app_guardian_GuardianNative_getHistory(
      JNIEnv* env,
      jobject,
      jlong handle)
  {
    auto* manager = fromHandle(handle);
    const auto& history = manager->history();

    // ArrayList aanmaken
    jclass arrayListClass =
        env->FindClass("java/util/ArrayList");
    jmethodID arrayListCtor =
        env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd =
        env->GetMethodID(arrayListClass, "add",
                         "(Ljava/lang/Object;)Z");

    jobject arrayList =
        env->NewObject(arrayListClass, arrayListCtor);

    // SafetyEntry class
    jclass entryClass =
        env->FindClass("app/guardian/GuardianEntry");

    jmethodID entryCtor =
        env->GetMethodID(
            entryClass,
            "<init>",
            "(Lapp/guardian/SafetyLevel;DDJ)V");

    // SafetyLevel enum
    jclass levelClass =
        env->FindClass("app/guardian/SafetyLevel");

    jmethodID levelFromInt =
        env->GetStaticMethodID(
            levelClass,
            "values",
            "()[Lapp/guardian/SafetyLevel;");

    jobjectArray levelValues =
        (jobjectArray)env->CallStaticObjectMethod(
            levelClass,
            levelFromInt);

    for (const auto& entry : history)
    {
      jobject levelObj =
          env->GetObjectArrayElement(
              levelValues,
              static_cast<jsize>(entry.level));

      jobject entryObj =
          env->NewObject(
              entryClass,
              entryCtor,
              levelObj,
              entry.latitude,
              entry.longitude,
              toMillis(entry.timestamp));

      env->CallBooleanMethod(arrayList, arrayListAdd, entryObj);

      env->DeleteLocalRef(entryObj);
      env->DeleteLocalRef(levelObj);
    }

    return arrayList;
  }
}
#endif