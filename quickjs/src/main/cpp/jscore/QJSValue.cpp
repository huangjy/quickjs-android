//
// Created by huangjy on 2021/12/17.
//

#include "QJSValue.h"
#include "QJSCache.h"
#include "JNIUtility.h"
#include "QJSClass.h"
#include "JSInterface.h"
#include "JNICache.h"
#include "QJSContext.h"

JSValue QJSValue::QJS_NewObject(JSContext *context, const jobject object) {
    if(context == nullptr || object == nullptr) {
        return JS_UNDEFINED;
    }
    // get class name
    JNIEnv *env = JNI_GetEnv();
    jclass clazz = env->GetObjectClass(object);
    if(clazz == nullptr){
        return JS_UNDEFINED;
    }

    jmethodID methodId = GET_METHOD(Class, getSimpleName);
    jstring simpleName = (jstring)env->CallObjectMethod(clazz, methodId);
    const char *charName = env->GetStringUTFChars(simpleName, NULL);
    if(charName == nullptr){
        return JS_UNDEFINED;
    }
    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime, charName);
    if(jsClass == nullptr || jsClass->classID < 0){
        return JS_UNDEFINED;
    }

    JSValue result = JS_NewObjectClass(context, jsClass->classID);
    jobject javaObject = JNIUtility::JNI_RetainObject(object);
    JS_SetOpaque(result, javaObject);

#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, result, "new object");
#endif

    env->ReleaseStringUTFChars(simpleName, charName);
    env->DeleteLocalRef(simpleName);
    return result;
}

JSValue QJSValue::QJS_NewFunction(JSContext *context, jobject function) {
    if(context == nullptr || function == nullptr){
        return JS_UNDEFINED;
    }
    JSValue funcData = JS_NewObject(context);
    jobject javaObject = JNIUtility::JNI_RetainObject(function);
    JS_SetOpaque(funcData, javaObject);

    JSValue result = JS_NewCFunctionData(context, &QJSValue::QJS_FunctionCallback, 1, 0, 1, &funcData);
    JS_SetOpaque(result, javaObject);

#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, result, "new function");
#endif
    // clear funcData
    QJSValue::QJS_FreeValue(context, funcData);

    return result;
}

JSValue QJSValue::QJS_NewJSON(JSContext *context, const char* json) {
    if(context == nullptr || json == nullptr){
        return JS_UNDEFINED;
    }
    JSValue result = JS_ParseJSON(context, json, strlen(json), "<input>");
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, result, "new json");
#endif

    return result;
}

JSValue QJSValue::QJS_JSONString(JSContext *context, const JSValue& value) {
    if(context == nullptr || JS_IsUndefined(value)){
        return JS_UNDEFINED;
    }
    if(!JS_IsArray(context, value) && !JS_IsObject(value)){
        return JS_UNDEFINED;
    }
    JSValue result = JS_JSONStringify(context, value, JS_NULL, JS_NULL);
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, result, "save string");
#endif
    return result;
}

jobject QJSValue::QJS_GetOpaque(JSContext *context, const JSValue& value) {
    if(context == nullptr || JS_IsUndefined(value)){
        return nullptr;
    }
    // get opaque value
    JSClassID classID = QJSClass::QJS_GetClassID(context, value);
    if(classID < 0){
        return nullptr;
    }
    void *opaque = JS_GetOpaque(value, classID);
    return reinterpret_cast<jobject>(opaque);
}

void QJSValue::QJS_SetProperty(JSContext *context, const JSValue& target, const char* key, const JSValue& property) {
    if(context == nullptr || key == nullptr){
        return;
    }
    JS_SetPropertyStr(context, target, key, QJSValue::QJS_DupValue(context, property));
}

JSValue QJSValue::QJS_GetProperty(JSContext *context, const JSValue& target, const char* key) {
    if(context == nullptr || key == nullptr){
        return JS_UNDEFINED;
    }
    const char * charString = key;
    return JS_GetPropertyStr(context, target, charString);
}

JSValue QJSValue::QJS_ExecFunction(JSContext *context, const JSValue& func, const JSValue& target, int argc, JSValueConst *argv) {
    if(context == nullptr){
        return JS_UNDEFINED;
    }
    if(argc == 0){
        argv = NULL;
    }
    JSValue result = JS_Call(context, func, target, argc, argv);
    // fix promise problem
    QJSContext::QJS_ExecutePendingJob(context);

    return result;
}

JSValue QJSValue::QJS_FunctionCallback(JSContext *context, JSValue func, int argc, JSValue* argv, int magic, JSValueConst *data) {
    if(context == nullptr || data == nullptr){
        return JS_UNDEFINED;
    }
    // get class name
    jobject function = (jobject)JS_GetOpaqueData(*data);
    if(function == nullptr){
        return JS_UNDEFINED;
    }
    jobject object = JNIUtility::JNI_CallMethod(context, function, argc, argv);
    return JNIUtility::JNI_Object2Value(context, object);
}

void QJSValue::QJS_FreeValue(JSContext *context, JSValue &value) {
    if(context == nullptr){
        return;
    }
    JS_FreeValue(context, value);

#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, value, "free value");
#endif
}

int QJSValue::QJS_GetValueType(JSContext *context, const JSValue& value) {
    if(JS_IsNull(value)){
        return TYPE_NULL;
    } else if(JS_IsUndefined(value)){
        return TYPE_UNDEFINED;
    } else if(JS_IsException(value)){
        return TYPE_EXCEPTION;
    } else if (JS_IsArray(context, value)) {
        return TYPE_ARRAY;
    } else if(JS_IsFunction(context, value)) {
        return TYPE_FUNCTION;
    } else if(JS_IsString(value)) {
        return TYPE_STRING;
    } else if(JS_IsBigFloat(value)) {
        return TYPE_DOUBLE;
    } else if(JS_IsBool(value)) {
        return TYPE_BOOLEAN;
    } else if(JS_IsBigInt(context, value)) {
        return TYPE_INTEGER;
    } else if(JS_IsNull(value)) {
        return TYPE_NULL;
    } else if(JS_IsUndefined(value)) {
        return TYPE_UNDEFINED;
    } else if (JS_IsNumber(value)) {
        int tag = JS_VALUE_GET_TAG(value);
        if (tag == JS_TAG_INT) {
            return TYPE_INTEGER;
        }
        return TYPE_DOUBLE;
    } else {
        if(JS_IsObject(value)) {
            JSRuntime *rt = JS_GetRuntime(context);
            if(QJSCache::isJavaExportClass(rt, value)){
                return TYPE_EXPORT;
            }
            return TYPE_OBJECT;
        }
    }
    return TYPE_UNKNOWN;
}

JSValue QJSValue::QJS_DupValue(JSContext *context, const JSValue &value) {
    if(JS_IsUndefined(value)){
        return JS_UNDEFINED;
    }
    JSValue result = JS_DupValue(context, value);

#if LOG_ENABLE
    QJS_PrintValue(context, result, "duplicate value");
#endif
    return result;
}

void QJSValue::QJS_PrintValue(JSContext *context, const JSValue &value, const char *desc) {
    int refCount = 0; JSRefCountHeader *header = NULL;
    if (JS_VALUE_HAS_REF_COUNT(value)) {
        header = (JSRefCountHeader *)JS_VALUE_GET_PTR(value);
        refCount = header->ref_count;
    }
    if(JS_IsUndefined(value)) {
        LOGD("--- %s, type: undefined", desc);
        return;
    } else if(JS_IsNull(value)){
        LOGD("--- %s, type: null", desc);
        return;
    } else if(JS_IsNumber(value)){
        LOGD("--- %s, type: number, value : %f, refcount: %d", desc, JS_VALUE_GET_FLOAT64(value), refCount);
        return;
    } else if(JS_IsString(value)) {
        LOGD("--- %s, type: string, value: 0x%lx, refcount: %d", desc, (long) header, refCount);
        return;
    } if(JS_IsFunction(context, value)){
        LOGD("--- %s, type: function, value: 0x%lx, refcount: %d", desc, (long)header, refCount);
        return;
    } else if(JS_IsObject(value)){
        LOGD("--- %s, type: object, value: 0x%lx, refcount: %d", desc, (long)header, refCount);
        return;
    } else {
        LOGD("--- %s, type: unknown, value: 0x%lx, refcount: %d", desc, (long)header, refCount);
        return;
    }
}