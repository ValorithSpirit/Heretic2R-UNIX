#include <jni.h>

JNIEXPORT jstring JNICALL
Java_io_github_m0rb_heretic2r_MainActivity_getNativeStatus(JNIEnv* env, jobject self)
{
#if defined(__aarch64__)
    return (*env)->NewStringUTF(env, "ARM64 native test APK is running.");
#else
    return (*env)->NewStringUTF(env, "Unexpected native CPU architecture.");
#endif
}
