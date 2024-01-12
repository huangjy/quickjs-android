//
// Created by huangjy on 2021/11/1.
//

#include "JSInterface.h"
#include "JNIUtility.h"
#include "QJSValue.h"
#include "JNICache.h"
#include "QJSClass.h"
#include "QJSContext.h"

JNI_METHOD(JSObject, jobject, makeClass)(JNIEnv *env, jclass thiz, jlong context, jobject clazz) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return NULL;
    }

    JSValue result = QJSClass::QJS_NewClassValue(ctx, clazz);
    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);

    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSObject, jobject, makeObject)(JNIEnv *env, jclass thiz, jlong context, jobject object) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return nullptr;
    }

    JSValue result = QJSValue::QJS_NewObject(ctx, object);
    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);

    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSObject, jobject, makeFunction)(JNIEnv *env, jclass thiz, jlong context, jobject function) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return NULL;
    }
    JSValue result = QJSValue::QJS_NewFunction(ctx, function);
    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);

    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSObject, jobject, makeJSON)(JNIEnv *env, jclass clazz, jlong context, jstring json) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return NULL;
    }
    const char * charJSON = env->GetStringUTFChars(json, nullptr);
    if(charJSON == nullptr){
        return nullptr;
    }

    JSValue result = QJSValue::QJS_NewJSON(ctx, charJSON);
    env->ReleaseStringUTFChars(json, charJSON);

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);

    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSObject, jobject, getProperty)(JNIEnv *env, jobject thiz, jlong context, jstring key) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return nullptr;
    }
    JSValue target = JNIUtility::JNI_Object2Value(ctx, thiz);

    const char * charName = env->GetStringUTFChars(key, nullptr);
    if(charName == nullptr){
        return nullptr;
    }

    JSValue result = QJSValue::QJS_GetProperty(ctx, target, charName);
    env->ReleaseStringUTFChars(key, charName);

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}


JNI_METHOD(JSObject, jobject, getAtIndex)(JNIEnv *env, jobject thiz, jlong context, jint index) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return nullptr;
    }
    JSValue value = JNIUtility::JNI_Object2Value(ctx, thiz);
    if(!JS_IsArray(ctx, value)){
        return nullptr;
    }

    JSValue result = JS_GetPropertyUint32(ctx, value, index);
    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}


JNI_METHOD(JSObject, void, setProperty)(JNIEnv *env, jobject thiz, jlong context, jstring key, jobject property) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return;
    }
    const char * charName = env->GetStringUTFChars(key, nullptr);
    if(charName == nullptr){
        return;
    }

    JSValue target = JNIUtility::JNI_Object2Value(ctx, thiz);
    JSValue prop = JNIUtility::JNI_Object2Value(ctx, property);

    QJSValue::QJS_SetProperty(ctx, target, charName, prop);
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(ctx, prop, "set property");
#endif

    env->ReleaseStringUTFChars(key, charName);
}


JNI_METHOD(JSObject, jobject, execFunction)(JNIEnv *env, jobject thiz, jlong context, jobjectArray arguments) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if (ctx == nullptr) {
        return nullptr;
    }
    JSValue func = JNIUtility::JNI_Object2Value(ctx, thiz);
    int length = JNIUtility::JNI_GetArrayLength(arguments);

    JSValue *argumentVals = (JSValue *) malloc(sizeof(JSValue) * length);
    for (int i = 0; i < length; i++) {
        auto argument = JNIUtility::JNI_GetArrayElement(arguments, i);
        argumentVals[i] = JNIUtility::JNI_Object2Value(ctx, argument);
        env->DeleteLocalRef(argument);
    }
    JSValue result = QJSValue::QJS_ExecFunction(ctx, func, JS_UNDEFINED, length, argumentVals);

    if(argumentVals != nullptr){
        free(argumentVals);
    }

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);

    return retObj;
}

JNI_METHOD(JSObject, jobject, invokeMethod)(JNIEnv *env, jobject thiz, jlong context, jstring name, jobjectArray arguments) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if (ctx == nullptr) {
        return nullptr;
    }
    JSValue target = JNIUtility::JNI_Object2Value(ctx, thiz);
    const char *charName = env->GetStringUTFChars(name, nullptr);
    if (charName == nullptr) {
        return nullptr;
    }
    JSValue func = QJSValue::QJS_GetProperty(ctx, target, charName);
    int length = JNIUtility::JNI_GetArrayLength(arguments);

    JSValue *argumentVals = (JSValue *) malloc(sizeof(JSValue) * length);
    for (int i = 0; i < length; i++) {
        auto argument = JNIUtility::JNI_GetArrayElement(arguments, i);
        argumentVals[i] = JNIUtility::JNI_Object2Value(ctx, argument);
        env->DeleteLocalRef(argument);
    }
    JSValue result = QJSValue::QJS_ExecFunction(ctx, func, target, length, argumentVals);

    if(argumentVals != nullptr){
        free(argumentVals);
    }
    env->ReleaseStringUTFChars(name, charName);

    jobject retObj = JNIUtility::JNI_Value2Object(ctx, result);
    QJSValue::QJS_FreeValue(ctx, result);
    QJSValue::QJS_FreeValue(ctx, func);

    return retObj;
}

JNI_METHOD(JSObject, jobject , getOpaque)(JNIEnv *env, jobject thiz, jlong context) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return nullptr;
    }
    JSValue value = JNIUtility::JNI_Object2Value(ctx, thiz);
    return QJSValue::QJS_GetOpaque(ctx, value);
}

JNI_METHOD(JSObject, void, destroy)(JNIEnv *env, jobject thiz, jlong context) {
    JSContext *ctx = reinterpret_cast<JSContext *>(context);
    if(ctx == nullptr){
        return;
    }
    JSValue value = JNIUtility::JNI_Object2Value(ctx, thiz);
    QJSValue::QJS_FreeValue(ctx, value);
}