//
// Created by huangjy on 2021/11/1.
//

#ifndef QUICKJS_ANDROID_JSINTERFACE_H
#define QUICKJS_ANDROID_JSINTERFACE_H

#include <jni.h>
#include <string>
#include <android/log.h>
#include "quickjs.h"

#define LOG_ENABLE 0

#if LOG_ENABLE
#define LOG_TAG "JSCore"

#define LOGI(...)  __android_log_print(ANDROID_LOG_INFO,LOG_TAG,__VA_ARGS__)
#define LOGE(...)  __android_log_print(ANDROID_LOG_ERROR,LOG_TAG,__VA_ARGS__)
#define LOGW(...)  __android_log_print(ANDROID_LOG_WARN,LOG_TAG,__VA_ARGS__)
#define LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)
#else
#define LOGI(...)
#define LOGE(...)
#define LOGW(...)
#define LOGD(...)
#endif

extern "C" JNIEnv *JNI_GetEnv();

extern "C" void JNI_DetachEnv();


#define JNI_METHOD(clsname, rettype, method) \
extern "C" JNIEXPORT rettype JNICALL Java_com_quickjs_##clsname##_##method

#endif //QUICKJS_ANDROID_JSINTERFACE_H
