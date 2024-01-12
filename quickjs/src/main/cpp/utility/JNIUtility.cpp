//
// Created by huangjy on 2021/12/7.
//

#include <memory>
#include "JNIUtility.h"
#include "JNICache.h"
#include "JSInterface.h"
#include "QJSCache.h"
#include "JNIRecycler.h"
#include "QJSValue.h"
#include "quickjs.h"

JSRuntime *JNIUtility::JNI_GetRuntimeRef(const jobject rt) {
    jfieldID filedId = GET_FIELD(JSRuntime, runtimeRef);
    if(filedId == nullptr){
        LOGE("Can not find java variable [runtimeRef] of JSRuntime class");
        return nullptr;
    }
    jlong runtimeRef = JNI_GetEnv()->GetLongField(rt, filedId);
    if(runtimeRef == 0){
        LOGE("JSRuntime 0x%lx runtime reference is null", reinterpret_cast<long>(rt));
        return nullptr;
    }
    return reinterpret_cast<JSRuntime *>(runtimeRef);
}

jobject JNIUtility::JNI_NewObject(JSContext *context, const JSValue& value) {
    if(JS_IsUndefined(value) || JS_IsNull(value)){
        return nullptr;
    }
    jclass clazz = FIND_CLASS(JSObject);
    if (clazz == nullptr) {
        LOGE("JSValue class can not be found!");
        return nullptr;
    }
    jmethodID methodId = GET_METHOD(JSObject, <init>);
    if (methodId == nullptr) {
        LOGE("Can not find java constructor method of JSContext class");
        return nullptr;
    }

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if (ctxObject == nullptr) {
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return nullptr;
    }
    int valueType = QJSValue::QJS_GetValueType(context, value);
    jstring jsonString = nullptr;
    if(valueType == TYPE_ARRAY || valueType == TYPE_OBJECT){
        jsonString = JNIUtility::JNI_Value2JSONString(context, value);
    }
    // copy value
    JSValue newVal = QJSValue::QJS_DupValue(context, value);
#if defined(JS_NAN_BOXING)
    return JNI_GetEnv()->NewObject(clazz, methodId, ctxObject, valueType, (jlong)newVal, (jlong)0, jsonString);
#else
    return JNI_GetEnv()->NewObject(clazz, methodId, ctxObject, valueType, (jlong)newVal.tag,
                                   (jlong)newVal.u.ptr, jsonString);
#endif
}

JSValue JNIUtility::JNI_FromObject(JSContext* context, const jobject object) {
    if (object == nullptr) {
        return JS_UNDEFINED;
    }

    JNIEnv* env = JNI_GetEnv();
    jfieldID filedId = GET_FIELD(JSObject, tagValue);
    if(filedId == nullptr){
        LOGE("Can not find java variable [tagValue] of JSObject class");
        return JS_UNDEFINED;
    }
    jlong tagValue = JNI_GetEnv()->GetLongField(object, filedId);
#if defined(JS_NAN_BOXING)
    return (JSValue)(tagValue);
#else
    JSValue result; result.tag = tagValue;
    jfieldID ptrFieldId = GET_FIELD(JSObject, pValue);
    if(ptrFieldId == nullptr){
        LOGE("Can not find java variable [pValue] of JSObject class");
        return JS_UNDEFINED;
    }
    result.u.ptr = (void *)(env->GetLongField(object, ptrFieldId));
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, result, "convert object");
#endif
    return result;
#endif
}

jobject JNIUtility::JNI_Value2Object(JSContext *context, const JSValue &value) {
    if(JS_IsUndefined(value) || JS_IsNull(value)){
        return nullptr;
    }
    JNIEnv *env = JNI_GetEnv();
    if(JS_IsNumber(value)){
        if(JS_VALUE_GET_TAG(value) == JS_TAG_INT) {
            jclass clazz = FIND_CLASS(Integer);
            jmethodID methodId = GET_METHOD(Integer, <init>);
            return env->NewObject(clazz, methodId, JS_VALUE_GET_INT(value));
        } else {
            jclass clazz = FIND_CLASS(Double);
            jmethodID methodId = GET_METHOD(Double, <init>);
            return env->NewObject(clazz, methodId, JS_VALUE_GET_FLOAT64(value));
        }
    } else if(JS_IsBool(value)){
        jclass clazz = FIND_CLASS(Boolean);
        jmethodID methodId = GET_METHOD(Boolean, <init>);
        return env->NewObject(clazz, methodId, JS_VALUE_GET_BOOL(value));
    } else if(JS_IsString(value)) {
        return env->NewStringUTF(JS_ToCString(context, value));
    } else {
        return JNIUtility::JNI_NewObject(context, value);
    }
}

JSValue JNIUtility::JNI_Object2Value(JSContext *context, jobject object) {
    if (object == nullptr) {
        return JS_UNDEFINED;
    }

    JNIEnv* env = JNI_GetEnv();
    if(env->IsInstanceOf(object, FIND_CLASS(Integer))) {
        jmethodID methodId = GET_METHOD(Integer, intValue);
        return JS_NewInt32(context, env->CallIntMethod(object, methodId));
    } else if(env->IsInstanceOf(object, FIND_CLASS(Long))) {
        jmethodID methodId = GET_METHOD(Long, longValue);
        return JS_NewInt64(context, env->CallLongMethod(object, methodId));
    } else if(env->IsInstanceOf(object, FIND_CLASS(Boolean))) {
        jmethodID methodId = GET_METHOD(Boolean, booleanValue);
        return JS_NewBool(context, env->CallIntMethod(object, methodId));
    } else if(env->IsInstanceOf(object, FIND_CLASS(Double))) {
        jmethodID methodId = GET_METHOD(Double, doubleValue);
        return JS_NewFloat64(context, env->CallDoubleMethod(object, methodId));
    } else if(env->IsInstanceOf(object, FIND_CLASS(String))) {
        const char* str = env->GetStringUTFChars((jstring)object, nullptr);
        JSValue result = JS_NewString(context, str);
#if LOG_ENABLE
        QJSValue::QJS_PrintValue(context, result, "new string");
#endif
        env->ReleaseStringUTFChars((jstring)object, str);
        return result;
    } else if(env->IsInstanceOf(object, FIND_CLASS(JSObject))) {
        return JNIUtility::JNI_FromObject(context, object);
    } else {
        LOGE("Unsupport java class type");
        return JS_UNDEFINED;
    }
}

jsize JNIUtility::JNI_GetArrayLength(const jobjectArray& array) {
    if(array == nullptr){
        return 0;
    }
    return JNI_GetEnv()->GetArrayLength(array);
}

jobject JNIUtility::JNI_GetArrayElement(const jobjectArray& array, int index) {
    if(array == nullptr || index < 0){
        return nullptr;
    }
    JNIEnv *env = JNI_GetEnv();
    jsize length = env->GetArrayLength(array);
    if(index >= length){
        return nullptr;
    }
    return env->GetObjectArrayElement(array, index);
}

jobjectArray JNIUtility::JNI_GetPropertyArray(const jobject clazz) {
    jmethodID methodId = GET_METHOD(JSClass, getExportFields);
    if(methodId == nullptr){
        LOGE("Can not find getExportProperties method of JSClass definition");
        return nullptr;
    }
    return reinterpret_cast<jobjectArray>(JNI_GetEnv()->CallObjectMethod(clazz, methodId));
}


jobjectArray JNIUtility::JNI_GetFunctionArray(const jobject clazz) {
    jmethodID methodId = GET_METHOD(JSClass, getExportFunctions);
    if(methodId == nullptr){
        LOGE("Can not find getExportFunctions field of JSClass definition");
        return nullptr;
    }
    return reinterpret_cast<jobjectArray>(JNI_GetEnv()->CallObjectMethod(clazz, methodId));
}

jobject JNIUtility::JNI_RetainObject(const jobject object) {
    if(object == nullptr){
        return nullptr;
    }
    return JNI_GetEnv()->NewGlobalRef(object);
}

void JNIUtility::JNI_ReleaseObject(const jobject object) {
    if(object == nullptr){
        return;
    }
    JNI_GetEnv()->DeleteGlobalRef(object);
}

jobjectArray JNIUtility::JNI_NewObjectArray(JSContext *context, int length, JSValue* values){
    jclass clazz = FIND_CLASS(Object);
    if(clazz == nullptr){
        return nullptr;
    }
    JNIEnv *env = JNI_GetEnv();

    jobjectArray array = env->NewObjectArray(length, clazz, nullptr);
    for(int i = 0; i < length; i++){
        jobject object = JNIUtility::JNI_Value2Object(context, (values)[i]);
        env->SetObjectArrayElement(array, i, object);
    }
    return array;
}

jobject JNIUtility::JNI_Constructor(JSContext *context, const char* className, const JSValue& target, int length, JSValue* args) {
    if(context == nullptr || strlen(className) <= 0){
        return nullptr;
    }
    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if(ctxObject == nullptr){
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return nullptr;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsConstructor);
    if(methodId == nullptr){
        LOGE("Can not find jsConstructor method of JSContext class");
        return nullptr;
    }

    JNIEnv *env = JNI_GetEnv();

    jstring clsName = env->NewStringUTF(className);
    jobjectArray arguments = JNIUtility::JNI_NewObjectArray(context, length, args);
    jobject value = JNIUtility::JNI_Value2Object(context, target);
    jobject result = env->CallObjectMethod(ctxObject, methodId, clsName, value, arguments);

    env->DeleteLocalRef(arguments);
    env->DeleteLocalRef(value);
    env->DeleteLocalRef(clsName);

    return result;
}

jobject JNIUtility::JNI_PropertyGetter(JSContext *context, const char* className, const jobject target, const char* propName) {
    if(context == nullptr || strlen(className) <= 0 || strlen(propName) <= 0){
        return nullptr;
    }

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if(ctxObject == nullptr){
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return nullptr;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsPropGetter);
    if(methodId == nullptr){
        LOGE("Can not find jsPropGetter method of JSContext class");
        return nullptr;
    }

    JNIEnv *env = JNI_GetEnv();
    jstring nameString = env->NewStringUTF(className);
    jstring propString = env->NewStringUTF(propName);
    jobject result = env->CallObjectMethod(ctxObject, methodId, nameString, target, propString);
    env->DeleteLocalRef(nameString);
    env->DeleteLocalRef(propString);

    return result;
}


void JNIUtility::JNI_PropertySetter(JSContext *context, const char* className, const jobject target, const char* propName, const JSValue& value) {
    if(context == nullptr || strlen(className) <= 0 || strlen(propName) <= 0){
        return;
    }

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if(ctxObject == nullptr){
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsPropSetter);
    if(methodId == nullptr){
        LOGE("Can not find jsPropSetter method of JSContext class");
        return;
    }

    JNIEnv *env = JNI_GetEnv();
    jstring nameString = env->NewStringUTF(className);
    jstring propString = env->NewStringUTF(propName);
    jobject valObj = JNIUtility::JNI_Value2Object(context, value);
    env->CallVoidMethod(ctxObject, methodId, nameString, target, propString, valObj);

    env->DeleteLocalRef(valObj);
    env->DeleteLocalRef(nameString);
    env->DeleteLocalRef(propString);
}

jobject JNIUtility::JNI_CallFunction(JSContext *context, const char *className, const jobject target, const char *funcName, int argc, JSValue* argv) {
    if(context == nullptr || strlen(className) <= 0 || strlen(funcName) <= 0){
        return nullptr;
    }

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if(ctxObject == nullptr){
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return nullptr;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsCallFunction);
    if(methodId == nullptr){
        LOGE("Can not find jsCallFunction method of JSContext class");
        return nullptr;
    }

    JNIEnv *env = JNI_GetEnv();
    jstring classString = env->NewStringUTF(className);
    jstring funcString = env->NewStringUTF(funcName);

    jobjectArray arguments = JNIUtility::JNI_NewObjectArray(context, argc, argv);
    jobject result = env->CallObjectMethod(ctxObject, methodId, classString, target, funcString, arguments);

    env->DeleteLocalRef(arguments);
    env->DeleteLocalRef(funcString);
    env->DeleteLocalRef(classString);

    return result;
}


jobject JNIUtility::JNI_CallMethod(JSContext *context, jobject function, int argc, JSValue* argv) {
    if(context == nullptr || function == nullptr){
        return nullptr;
    }
    JNIEnv *env = JNI_GetEnv();

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    if(ctxObject == nullptr){
        LOGE("Can not find JSContext [0x%lx]!", (long)context);
        return nullptr;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsCallMethod);
    if(methodId == nullptr){
        LOGE("Can not find jsCallMethod method of JSContext class");
        return nullptr;
    }

    jobjectArray arguments = JNIUtility::JNI_NewObjectArray(context, argc, argv);
    jobject result = env->CallObjectMethod(ctxObject, methodId, function, arguments);
    env->DeleteLocalRef(arguments);

    return result;
}

void JNIUtility::JNI_ReportException(JSContext *context, const char *exception,
                                     const char *stack) {
    if (context == nullptr) {
        return;
    }

    jmethodID methodId = GET_METHOD(JSContext, jsException);
    if (methodId == nullptr){
        LOGE("Can not find jsException method of JSContext class");
        return;
    }

    jobject ctxObject = JNIRecycler::Instance().GetContext(context);
    JNIEnv *env = JNI_GetEnv();

    jstring exception_str = exception ? env->NewStringUTF(exception): nullptr;
    jstring stack_str = stack ? env->NewStringUTF(stack) : nullptr;

    env->CallVoidMethod(ctxObject, methodId, exception_str, stack_str);

    env->DeleteLocalRef(exception_str);
    env->DeleteLocalRef(stack_str);
}

jstring JNIUtility::JNI_Value2JSONString(JSContext *context, const JSValue& value) {
    if(context == nullptr){
        return nullptr;
    }
    JSValue json = QJSValue::QJS_JSONString(context, value);
    if(JS_IsUndefined(json)){
        return nullptr;
    }

    const char *string = JS_ToCString(context, json);
    jstring result = JNI_GetEnv()->NewStringUTF(string);
    QJSValue::QJS_FreeValue(context, json);

    return result;
}

jbyteArray JNIUtility::JNI_Value2Bytecode(JSContext *context, const JSValue& value) {
    if(context == nullptr){
        return nullptr;
    }
    size_t buf_len = 0;
    unsigned char *buffer = JS_WriteObject(context, &buf_len, value, JS_WRITE_OBJ_BYTECODE);
    if(buf_len <= 0) {
        return nullptr;
    }

    JNIEnv *env = JNI_GetEnv();
    jbyteArray byteArray = env->NewByteArray(buf_len);
    env->SetByteArrayRegion(byteArray, 0, buf_len, (jbyte *)buffer);

    return byteArray;
}

int JNIUtility::JNI_GetHashCode(jobject object) {
    if(object == nullptr){
        return 0;
    }
    jmethodID methodId = GET_METHOD(Object, hashCode);
    if(methodId == nullptr){
        LOGE("Can not find hashCode method of Object class");
        return 0;
    }

    JNIEnv *env = JNI_GetEnv();
    return env->CallIntMethod(object, methodId);
}
