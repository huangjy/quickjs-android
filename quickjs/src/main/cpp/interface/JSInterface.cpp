//
// Created by huangjy on 2021/11/1.
//

#include "JSInterface.h"
#include "../utility/JNICache.h"

JavaVM *javaVM = NULL;

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env = NULL;
    javaVM = vm;
    if (vm->GetEnv((void **) &env, JNI_VERSION_1_6) != JNI_OK) {
        return -1;
    }
    JNICache::Instance().LoadJNIClasses();
    return JNI_VERSION_1_6;
}

JNIEnv *JNI_GetEnv() {
    JNIEnv *env = NULL;
    int status = (*javaVM).GetEnv((void **) &env, JNI_VERSION_1_6);
    if (status == JNI_EDETACHED) {
        status = (*javaVM).AttachCurrentThread(&env, NULL);
        if (status != 0) {
            LOGE("Failed to attach");
        }
    }
    return env;
}

void JNI_DetachEnv() {
    JNIEnv *env = NULL;
    int status = (*javaVM).GetEnv((void **) &env, JNI_VERSION_1_6);
    if (status == JNI_EDETACHED) {
        (*javaVM).DetachCurrentThread();
    }
}