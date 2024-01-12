//
// Created by huangjy on 2022/1/27.
//

#include "QJSClass.h"
#include "JNIUtility.h"
#include "QJSCache.h"
#include "QJSValue.h"
#include "QJSContext.h"
#include "JNICache.h"

QJSClass::QJSClass(const char *className, const jobject classDef) {
    JSClassID classID = 0;JS_NewClassID(&classID);
    this->classID = classID;

    this->classDef = JNIUtility::JNI_RetainObject(classDef);
    this->className = strdup(className);

    JNIEnv* env = JNI_GetEnv();

    jobjectArray propList = JNIUtility::JNI_GetPropertyArray(classDef);
    jsize propSize = JNIUtility::JNI_GetArrayLength(propList);

    jobjectArray funcList = JNIUtility::JNI_GetFunctionArray(classDef);
    jsize funcSize = JNIUtility::JNI_GetArrayLength(funcList);

    this->ConfigLayout(propSize, propList, funcSize, funcList);

    env->DeleteLocalRef(funcList);
    env->DeleteLocalRef(propList);
}

QJSClass::~QJSClass() {
    if(this->className != NULL){
        free(this->className);
    }

    for(int i = 0; i < this->funcSize; i++){
        if(this->funcEntries[i].name != nullptr){
            free((void *)this->funcEntries[i].name);
        }
    }
    if(this->funcEntries != NULL){
        free(this->funcEntries);
    }
}

void QJSClass::ConfigLayout(int propSize, jobjectArray propList, int funcSize, jobjectArray funcList) {
    if(propSize < 0 || funcSize < 0){
        return;
    }

    JNIEnv* env = JNI_GetEnv();

    // config function size
    size_t totalSize = propSize + funcSize;
    JSCFunctionListEntry *funcEntries = (JSCFunctionListEntry *)malloc(sizeof(JSCFunctionListEntry) * totalSize);
    memset(funcEntries, 0, sizeof(JSCFunctionListEntry) * totalSize);
    this->funcSize = totalSize;

    // config properties
    for(int i = 0; i < propSize; i++){
        jobject property = JNIUtility::JNI_GetArrayElement(propList, i);
        jfieldID fieldId = GET_FIELD(JSProperty, name);
        jstring name = (jstring)env->GetObjectField(property, fieldId);
        const char * propName = env->GetStringUTFChars(name, nullptr);
        funcEntries[i] = JS_CGETSET_MAGIC_DEF(strdup(propName), &QJSClass::QJS_PropertyGetter, &QJSClass::QJS_PropertySetter, (int16_t)(i));
        env->ReleaseStringUTFChars(name, propName);
        env->DeleteLocalRef(name);
        env->DeleteLocalRef(property);
    }

    // config functions
    for(int i = 0; i < funcSize; i++){
        jobject function = JNIUtility::JNI_GetArrayElement(funcList, i);
        jfieldID fieldId = GET_FIELD(JSFunction, name);
        jstring name = (jstring)env->GetObjectField(function, fieldId);
        const char * funcName = env->GetStringUTFChars(name, nullptr);
        funcEntries[propSize + i] = JS_CFUNC_MAGIC_DEF(strdup(funcName), 0, &QJSClass::QJS_CallFunction, (int16_t)(propSize + i));
        env->ReleaseStringUTFChars(name, funcName);
        env->DeleteLocalRef(name);
        env->DeleteLocalRef(function);
    }
    this->funcEntries = funcEntries;
}

JSValue QJSClass::QJS_TargetClassName(JSContext *context, const JSValue& target_val) {
    if(context == nullptr || JS_IsUndefined(target_val)){
        return JS_UNDEFINED;
    }
    JSValue proto = JS_GetPropertyStr(context, target_val, "constructor");
    if(JS_IsUndefined(proto)){
        return JS_UNDEFINED;
    }
    JSValue baseClass = JS_GetPropertyStr(context, proto, "baseClass");
    if(JS_IsUndefined(baseClass)){
        return JS_UNDEFINED;
    }
    QJSValue::QJS_FreeValue(context, proto);

    return baseClass;
}


JSValue QJSClass::QJS_CreateClassProto(JSContext *context, QJSClass *jsClass) {
    if(context == nullptr || jsClass == nullptr){
        return JS_UNDEFINED;
    }
    // get class name
    JNIEnv *env = JNI_GetEnv();
    if(jsClass->classDef == nullptr){
        return JS_NewObject(context);
    }

    jmethodID methodId = GET_METHOD(JSClass, getSuperClassName);
    jstring superClassName = (jstring)env->CallObjectMethod(jsClass->classDef, methodId);
    if(superClassName == nullptr){
        return JS_NewObject(context);
    }

    JSRuntime *runtime = JS_GetRuntime(context);
    const char *charName = env->GetStringUTFChars(superClassName, NULL);
    QJSClass *superClass = QJSCache::GetClassDefCache(runtime, charName);
    if(superClass == nullptr){
        return JS_NewObject(context);
    }

    env->ReleaseStringUTFChars(superClassName, charName);

    JSClassID classID = superClass->classID;
    return JS_NewObjectClass(context, classID);
}

void QJSClass::QJS_ClassFinalizer(JSRuntime *runtime, JSValue value) {
    if(runtime == nullptr || JS_IsUndefined(value)){
        return;
    }
    void *opaque = JS_GetOpaqueData(value);
    if(opaque == nullptr){
        return;
    }
    jobject javaObject = reinterpret_cast<jobject>(opaque);
    JNIUtility::JNI_ReleaseObject(javaObject);
}

JSValue QJSClass::QJS_ClassConstructor(JSContext *context, JSValue this_val, int argc, JSValue *argv) {
    LOGD("[performance] class constructor start");
    JSValue baseClass = JS_GetPropertyStr(context, this_val, "baseClass");
    if(JS_IsUndefined(baseClass)){
        return JS_UNDEFINED;
    }
    const char* className = JS_ToCString(context, baseClass);

    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime,className);
    if(jsClass == nullptr){
        return JS_UNDEFINED;
    }

    JSValue proto = JS_GetPropertyStr(context, this_val, "prototype");
    if(JS_IsException(proto)){
        return JS_UNDEFINED;
    }

    JSClassID classID = jsClass->classID;
    JSValue result = JS_NewObjectProtoClass(context, proto, classID);
    // new java object
    jobject object = JNIUtility::JNI_Constructor(context, className, result, argc, argv);
    jobject javaObject = JNIUtility::JNI_RetainObject(object);
    JS_SetOpaque(result, javaObject);

    QJSValue::QJS_FreeValue(context, proto);
    QJSValue::QJS_FreeValue(context, baseClass);

    LOGD("[performance] class constructor end");

    return result;
}

JSValue QJSClass::QJS_PropertyGetter(JSContext *context, JSValue this_val, int offset) {
    if(context == nullptr){
        return JS_UNDEFINED;
    }
    // get class name
    JSValue classValue = QJS_TargetClassName(context, this_val);
    if(JS_IsUndefined(classValue)){
        return JS_UNDEFINED;
    }
    const char *className = JS_ToCString(context, classValue);

    // get jsclass
    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime,className);
    if(jsClass == nullptr){
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }

    // get opaque value
    JSClassID classID = jsClass->classID;
    void *opaque = JS_GetOpaque(this_val, classID);
    if(opaque == nullptr) {
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }
    jobject target = reinterpret_cast<jobject>(opaque);

    // get property name
    JSCFunctionListEntry entry = jsClass->funcEntries[offset];
    jobject object = JNIUtility::JNI_PropertyGetter(context, className, target, entry.name);

    QJSValue::QJS_FreeValue(context, classValue);
    JSValue result = JNIUtility::JNI_Object2Value(context, object);

    return QJSValue::QJS_DupValue(context, result);
}

JSValue QJSClass::QJS_PropertySetter(JSContext *context, JSValue this_val, JSValue val, int offset) {
    if(context == nullptr){
        return JS_UNDEFINED;
    }
    // get class name
    JSValue classValue = QJS_TargetClassName(context, this_val);
    if(JS_IsUndefined(classValue)){
        return JS_UNDEFINED;
    }
    const char *className = JS_ToCString(context, classValue);

    // get jsclass
    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime,className);
    if(jsClass == nullptr){
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }

    // get opaque value
    JSClassID classID = jsClass->classID;
    void *opaque = JS_GetOpaque(this_val, classID);
    if(opaque == nullptr) {
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }
    jobject target = reinterpret_cast<jobject>(opaque);

    // get property name
    JSCFunctionListEntry entry = jsClass->funcEntries[offset];
    JNIUtility::JNI_PropertySetter(context, className, target, entry.name, val);

    QJSValue::QJS_FreeValue(context, classValue);
    return JS_UNDEFINED;
}

JSValue QJSClass::QJS_CallFunction(JSContext *context, JSValue this_val, int argc, JSValue *argv, int offset) {
    if(context == nullptr || JS_IsUndefined(this_val)){
        return JS_UNDEFINED;
    }
    // get class name
    JSValue classValue = QJS_TargetClassName(context, this_val);
    if(JS_IsUndefined(classValue)){
        return JS_UNDEFINED;
    }
    const char *className = JS_ToCString(context, classValue);

    // get jsclass
    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime,className);
    if(jsClass == nullptr){
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }

    // get opaque value
    JSClassID classID = jsClass->classID;
    void *opaque = JS_GetOpaque(this_val, classID);
    if(opaque == nullptr) {
        QJSValue::QJS_FreeValue(context, classValue);
        return JS_UNDEFINED;
    }
    jobject target = reinterpret_cast<jobject>(opaque);

    // get function name
    JSCFunctionListEntry entry = jsClass->funcEntries[offset];
    jobject object = JNIUtility::JNI_CallFunction(context, className, target, entry.name, argc, argv);

    QJSValue::QJS_FreeValue(context, classValue);
    JSValue result = JNIUtility::JNI_Object2Value(context, object);

    return QJSValue::QJS_DupValue(context, result);
}

QJSClass *QJSClass::QJS_GetJSClass(JSContext *context, jobject jclazz) {
    if(context == nullptr || jclazz == nullptr){
        return nullptr;
    }
    // get class name
    jfieldID fieldId = GET_FIELD(JSClass, name);
    if(fieldId == nullptr){
        LOGE("Can not find name field of JSClass definition");
        return nullptr;
    }
    JNIEnv *env = JNI_GetEnv();
    jstring name = (jstring)env->GetObjectField(jclazz, fieldId);
    const char * className = env->GetStringUTFChars(name, nullptr);
    if(className == nullptr){
        return nullptr;
    }

    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime, className);
    if(jsClass == nullptr){
        jsClass = new QJSClass(className, jclazz);
        JSClassDef classDef = {
                jsClass->className,
                .finalizer = &QJSClass::QJS_ClassFinalizer
        };

        JSClassID classID = jsClass->classID;
        JS_NewClass(runtime, classID, &classDef);
        // store className
        QJSCache::SetClassDefCache(runtime, jsClass);
    }
    // release class name
    env->ReleaseStringUTFChars(name, className);
    env->DeleteLocalRef(name);

    return jsClass;
}


JSValue QJSClass::QJS_NewClassValue(JSContext *context, jobject jclazz) {
    if(context == nullptr || jclazz == nullptr){
        return JS_UNDEFINED;
    }

    // get jsclass
    QJSClass *jsClass = QJSClass::QJS_GetJSClass(context, jclazz);
    if(jsClass == nullptr){
        return JS_UNDEFINED;
    }
    // config class
    JSValue proto = QJSClass::QJS_CreateClassProto(context, jsClass);
    JS_SetPropertyFunctionList(context, proto, jsClass->funcEntries, jsClass->funcSize);

    // create constructor
    int length = strlen(jsClass->className);
    JSValue clazz = JS_NewCFunction2(context, &QJSClass::QJS_ClassConstructor, jsClass->className, length, JS_CFUNC_constructor, 0);

    // set class name
    JSValue baseClass = JS_NewString(context, jsClass->className);
    JS_SetPropertyStr(context, clazz, "baseClass", baseClass);

    JS_SetConstructor(context, clazz, proto);
    JS_SetClassProto(context, jsClass->classID, proto);
//    QJSValue::QJS_FreeValue(context, proto);
#if LOG_ENABLE
    QJSValue::QJS_PrintValue(context, clazz, "new class");
#endif

    return clazz;
}

JSClassID QJSClass::QJS_GetClassID(JSContext *context, const JSValue& object) {
    if(context == nullptr || JS_IsUndefined(object)){
        return -1;
    }
    JSValue proto = JS_GetPropertyStr(context, object, "constructor");
    if(JS_IsException(proto)){
        return -1;
    }
    JSValue baseClass = JS_GetPropertyStr(context, proto, "baseClass");
    if(JS_IsUndefined(baseClass)){
        return -1;
    }
    const char* className = JS_ToCString(context, baseClass);

    JSRuntime *runtime = JS_GetRuntime(context);
    QJSClass *jsClass = QJSCache::GetClassDefCache(runtime, className);
    if(jsClass == nullptr){
        return -1;
    }

    QJSValue::QJS_FreeValue(context, baseClass);
    QJSValue::QJS_FreeValue(context, proto);

    return jsClass->classID;
}

void QJSClass::QJS_ReleaseClass(JSRuntime *runtime, QJSClass *jsClass) {
    if(runtime == nullptr || jsClass == nullptr){
        return;
    }
    delete jsClass;
}