//
// Created by huangjy on 2022/1/27.
//

#ifndef QUICKJS_ANDROID_QJSCLASS_H
#define QUICKJS_ANDROID_QJSCLASS_H

#include "quickjs.h"
#include <jni.h>
#include <map>
#include <string>

class QJSClass {
public:
    char *className;
    int funcSize;
    JSCFunctionListEntry *funcEntries;
    jobject classDef;
    JSClassID classID;
public:
    QJSClass(const char *className, const jobject classDef);
    ~QJSClass();
    void ConfigLayout(int propSize, jobjectArray propArray, int funcSize, jobjectArray funcArray);
private:
    /**
     * Get target JSValue class name
     * @param context Current JSContext
     * @param target_val Target JSValue
     * @return Class name string
     */
    static JSValue QJS_TargetClassName(JSContext *context, const JSValue& target_val);

    /**
     * Create class proto value
     * @param context Current JSContext
     * @param jsClass Current JSClass
     * @return Class proto value
     */
    static JSValue QJS_CreateClassProto(JSContext *context, QJSClass *jsClass);

    /**
     * Quickjs customer class constructor implementation
     * @param context Current JSContext reference
     * @param this_val Target JSValue instance
     * @param argc Arguments count
     * @param argv Arguments array pointer
     * @return JSValue return value
     */
    static JSValue QJS_ClassConstructor(JSContext *context, JSValue this_val, int argc, JSValue *argv);

    /**
     * Quickjs customer class finalizer implementation
     * @param runtime Current JSRuntime reference
     * @param value Current JSValue instance
     */
    static void QJS_ClassFinalizer(JSRuntime *runtime, JSValue value);
    /**
     * Quickjs java property getter method implementation
     * @param context
     * @param this_val
     * @param offset
     * @return
     */
    static JSValue QJS_PropertyGetter(JSContext *context, JSValue this_val, int offset);

    /**
     * Quickjs java property setter method implementation
     * @param context
     * @param this_val
     * @param val
     * @param offset
     * @return
     */
    static JSValue QJS_PropertySetter(JSContext *context, JSValue this_val, JSValue val, int offset);

    /**
     * Quickjs java export method implementation
     * @param context
     * @param this_val
     * @param val
     * @param offset
     * @return
     */
    static JSValue QJS_CallFunction(JSContext *context, JSValue this_val, int argc, JSValue *argv, int offset);
public:
    /**
     * Create new JSClass value instance with java class definition
     * @param context Current JSContext reference
     * @param jclazz Java class definition
     * @return JSClass value instance
     */
    static JSValue QJS_NewClassValue(JSContext *context, jobject jclazz);

    /**
     * Get JSClass instance
     * @param context Current JSContext reference
     * @param jclazz Java class definition
     * @return JSClass instance
     */
    static QJSClass *QJS_GetJSClass(JSContext *context, jobject jclazz);

    /**
     * Get JSClass class id with object
     * @param context Current JSContext reference
     * @param object Java object instance
     * @return JSClass class id
     */
    static JSClassID QJS_GetClassID(JSContext *context, const JSValue& object);

    /**
     * Release JSClass with class name
     * @param jsClass JSClass class instance
     */
    static void QJS_ReleaseClass(JSRuntime *runtime, QJSClass *jsClass);
};

#endif //QUICKJS_ANDROID_QJSCLASS_H
