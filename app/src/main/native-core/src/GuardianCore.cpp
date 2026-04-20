#ifdef __ANDROID__
#include < jni.h>

#include <string>

extern "C" JNIEXPORT jstring JNICALL
Java_app_guardian_MainActivity_nativeHello(
    JNIEnv* env,
    jobject /* this */)
{
  return env->NewStringUTF("Hello from C++");
}
#endif