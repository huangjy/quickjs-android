//
// Created by huangjy on 2021/12/7.
//

#ifndef QUICKJS_ANDROID_JNIUTILITY_H
#define QUICKJS_ANDROID_JNIUTILITY_H

#include <jni.h>
#include "quickjs.h"
#include <string>

class JNIUtility {
public:
    /**
     * Get runtime reference of JSRuntime instance
     * @param rt JSRuntime instance
     * @return JSRuntime reference
     */
    static JSRuntime *JNI_GetRuntimeRef(const jobject rt);

    /**
     * Retain jobject
     * @param object
     */
    static jobject JNI_RetainObject(const jobject object);

    /**
     * New java JSValue instance
     * @param context JSContext reference
     * @param value JSValue reference
     * @return JSValue instance
     */
    static jobject JNI_NewObject(JSContext *context, const JSValue& value);

    /**
     * Release jobject
     * @param object
     */
    static void JNI_ReleaseObject(const jobject object);

    /**
     * New java JSValue array instance
     * @param context Current JSContext reference
     * @param length JSValue arguments length
     * @param values JSValue arguments array
     * @return Java JSValue array instance
     */
    static jobjectArray JNI_NewObjectArray(JSContext *context, int length, JSValue* values);

    /**
     * Get value reference of java JSValue instance
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return JSValue reference
     */
    static JSValue JNI_FromObject(JSContext* context, const jobject object);

    /**
     * Convert JSValue instance to Java object
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return Java object
     */
    static jobject JNI_Value2Object(JSContext *context, const JSValue &value);

    /**
     * Convert Java object to JSValue instance
     * @param context Current JSContext reference
     * @param object Java object
     * @return JSValue instance
     */
    static JSValue JNI_Object2Value(JSContext *context, jobject object);

    /**
     * Get length of Java array instance
     * @param array Java array instance
     * @return Length of Java array instance
     */
    static jsize JNI_GetArrayLength(const jobjectArray& array);

    /**
     * Get element of Java array at index
     * @param array Java array instance
     * @param index Index of element
     * @return Element of Java array at index
     */
    static jobject JNI_GetArrayElement(const jobjectArray& array, int index);

    /**
     * Get class property list with JSClass definition
     * @param clazz JSClass definition
     * @return Pointer to class property
     */
    static jobjectArray JNI_GetPropertyArray(const jobject clazz);

    /**
     * Get class functions list with JSClass definition
     * @param clazz JSClass definition
     * @return Pointer to class functions
     */
    static jobjectArray JNI_GetFunctionArray(const jobject clazz);

    /**
     * Call java class constructor with arguments
     * @param context Current JSContext
     * @param className Name of java class
     * @param target Constructor target
     * @param length length of arguments
     * @param args constructor arguments
     * @return New java instance
     */
    static jobject JNI_Constructor(JSContext *context, const char* className, const JSValue& target, int length, JSValue* args);
    /**
     * Call java class property getter method
     * @param context Current JSContext
     * @param className Name of java class
     * @param target Java target instance
     * @param propName Name of java property
     * @return Java property value
     */
    static jobject JNI_PropertyGetter(JSContext *context, const char* className, const jobject target, const char* propName);

    /**
     * Call java class property setter method
     * @param context Current JSContext
     * @param className Name of java class
     * @param target Java target instance
     * @param propName Name of java property
     * @param value Java property value
     */
    static void JNI_PropertySetter(JSContext *context, const char* className, const jobject target, const char* propName, const JSValue& value);

    /**
     * Call java function with function name
     * @param context Current JSContext
     * @param className Name of java class
     * @param target Java target instance
     * @param funcName Java function name
     * @param argc Argument count
     * @param argv Argument array pointer
     * @return Java return value
     */
    static jobject JNI_CallFunction(JSContext *context, const char* className, const jobject target, const char* funcName, int argc, JSValue* argv);

    /**
     * Call java function with function id
     * @param context Current JSContext
     * @param function Java function handler
     * @param argc Argument count
     * @param argv Argument array pointer
     * @return Java return value
     */
    static jobject JNI_CallMethod(JSContext *context, jobject function, int argc, JSValue* argv);

    /**
     * Convert JSValue to json string object
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return JSON string object
     */
    static jstring JNI_Value2JSONString(JSContext *context, const JSValue& value);
/**
     * Convert JSValue to byte code
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return JSValue bytecode
     */
    static jbyteArray JNI_Value2Bytecode(JSContext *context, const JSValue& value);
    /**
     * Report exception
     * @param context Current JSContext reference
     * @param exception
     * @param stack
     */
    static void JNI_ReportException(JSContext *context, const char *exception, const char *stack);

    /**
     * Get hash code of java object
     * @param object Java object instance
     * @return Hash code of java object
     */
    static int JNI_GetHashCode(jobject object);
};


#endif //QUICKJS_ANDROID_JNIUTILITY_H
