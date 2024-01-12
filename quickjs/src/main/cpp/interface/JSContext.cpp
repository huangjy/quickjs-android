//
// Created by huangjy on 2021/11/1.
//
#include <QJSContext.h>
#include <QJSValue.h>
#include "JSInterface.h"
#include "JNICache.h"
#include "JNIUtility.h"
#include "QJSCache.h"
#include "QJSRuntime.h"
#include "JNIRecycler.h"

JNI_METHOD(JSContext, jlong, create)(JNIEnv *env, jobject thiz, jlong runtime_ref) {
    auto runtime = reinterpret_cast<JSRuntime *>(runtime_ref);
    if(runtime == nullptr){
        return (jlong)(NULL);
    }
    JSContext *context = QJSContext::QJS_NewContext(runtime);
    if(context == nullptr){
        return (jlong)(NULL);
    }

    JNIRecycler::Instance().SetContext(context, thiz);
    return reinterpret_cast<jlong>(context);
}

JNI_METHOD(JSContext, void, clearAllValues)(JNIEnv *env, jobject thiz, jlong context, jobjectArray values) {
    auto ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return;
    }
    int length = JNIUtility::JNI_GetArrayLength(values);
    for(int i = 0; i < length; i++){
        jobject object = JNIUtility::JNI_GetArrayElement(values, i);
        JSValue value = JNIUtility::JNI_Object2Value(ctx, object);
        QJSValue::QJS_FreeValue(ctx, value);
        env->DeleteLocalRef(object);
    }
}

JNI_METHOD(JSContext, void, destroy)(JNIEnv *env, jobject thiz, jlong context) {
    auto ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return;
    }
    // remove from  runtime
    JNIRecycler::Instance().RemoveContext(ctx);
    QJSContext::QJS_FreeContext(ctx);
}

JNI_METHOD(JSContext, jobject, evaluate)(JNIEnv *env, jobject thiz, jlong context, jstring script, jstring source_url) {
    auto *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return nullptr;
    }
    const char *charScript = env->GetStringUTFChars(script, nullptr);
    if(charScript == nullptr){
        LOGW("Script string can not be null!");
        return nullptr;
    }
    const char *charSource = env->GetStringUTFChars(source_url, nullptr);
    JSValue result = QJSContext::QJS_EvaluateScript(ctx, charScript, charSource);

    env->ReleaseStringUTFChars(script, charScript);
    if(charSource != nullptr){
        env->ReleaseStringUTFChars(source_url, charSource);
    }

    if (JS_IsException(result)) {
        QJSContext::QJS_ReportException(ctx);
        QJSValue::QJS_FreeValue(ctx, result);
        return nullptr;
    }

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSContext, jobject, evaluateBinary)(JNIEnv *env, jobject thiz, jlong context, jbyteArray array, jstring source_url) {
    auto ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return nullptr;
    }
    char* script = (char *) env->GetByteArrayElements(array, 0);
    jint len = env->GetArrayLength(array);
    if(script == nullptr){
        LOGW("Script string can not be null!");
        return nullptr;
    }

    const char *charSource = env->GetStringUTFChars(source_url, 0);
    JSValue result = QJSContext::QJS_EvaluateBinary(ctx, script, len, charSource);

    env->ReleaseByteArrayElements(array, (jbyte *)script, 0);
    if(charSource != nullptr){
        env->ReleaseStringUTFChars(source_url, charSource);
    }

    if (JS_IsException(result)) {
        QJSContext::QJS_ReportException(ctx);
        QJSValue::QJS_FreeValue(ctx, result);
        return nullptr;
    }

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSContext, jbyteArray, compile)(JNIEnv *env, jobject thiz, jlong context, jstring script, jstring source_url) {
    auto *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return nullptr;
    }
    const char *charScript = env->GetStringUTFChars(script, nullptr);
    if(charScript == nullptr){
        LOGW("Script string can not be null!");
        return nullptr;
    }
    const char *charSource = env->GetStringUTFChars(source_url, nullptr);
    JSValue result = QJSContext::QJS_CompileScript(ctx, charScript, charSource);

    env->ReleaseStringUTFChars(script, charScript);
    if(charSource != nullptr){
        env->ReleaseStringUTFChars(source_url, charSource);
    }

    if (JS_IsException(result)) {
        QJSContext::QJS_ReportException(ctx);
        QJSValue::QJS_FreeValue(ctx, result);
        return nullptr;
    }

    jbyteArray retObj = JNIUtility::JNI_Value2Bytecode(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSContext, jobject, globalObject)(JNIEnv *env, jobject thiz, jlong context) {
    auto ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        LOGW("JSContext reference is null!");
        return nullptr;
    }

    JSValue globalObject = QJSContext::QJS_GetGlobalObject(ctx);
    jobject retObj = JNIUtility::JNI_Value2Object(ctx, globalObject);
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(ctx, globalObject, "global object");
#endif
    QJSValue::QJS_FreeValue(ctx, globalObject);

    return retObj;
}
