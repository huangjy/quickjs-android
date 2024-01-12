//
// Created by huangjy on 2021/11/1.
//
#include <QJSRuntime.h>
#include "JSInterface.h"
#include "JNIUtility.h"

JNI_METHOD(JSRuntime, jlong, create)(JNIEnv *env, jobject thiz) {
    JSRuntime *runtime = QJSRuntime::QJS_NewRuntime();
    if(runtime == nullptr){
        LOGE("Create JSRuntime failed!");
        return (jlong)(NULL);
    }
    return reinterpret_cast<jlong>(runtime);
}


JNI_METHOD(JSRuntime, void, runGC)(JNIEnv *env, jobject thiz, jlong runtimeRef) {
    JSRuntime *runtime = reinterpret_cast<JSRuntime *>(runtimeRef);
    if(runtime == nullptr){
        LOGW("Runtime reference is null!");
        return;
    }
    QJSRuntime::QJS_RunGC(runtime);
}

JNI_METHOD(JSRuntime, void, destroy)(JNIEnv *env, jobject thiz, jlong runtimeRef) {
    JSRuntime *runtime = reinterpret_cast<JSRuntime *>(runtimeRef);
    if(runtime == nullptr){
        LOGE("Runtime reference can not be null!");
        return;
    }
    QJSRuntime::QJS_FreeRuntime(runtime);
}