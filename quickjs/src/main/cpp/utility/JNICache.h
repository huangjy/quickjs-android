//
// Created by huangjy on 2021/11/11.
//

#ifndef QUICKJS_ANDROID_JNICACHE_H
#define QUICKJS_ANDROID_JNICACHE_H

#include <map>
#include "JNIClass.h"
#include "JNIMethod.h"

class JNICache {

private:
    std::map<std::string, JNIClass *> classes;
private:
    JNICache();
    ~JNICache();
    JNICache(const JNICache &);
    JNICache &operator=(const JNICache &);
public:
    /**
     * Singleton instance of JNICache
     * @return
     */
    static JNICache &Instance();

private:
    /**
     * Initialize system class
     */
    void InitSystemClass();
    /**
     * Initialize JSRuntime class
     */
    void InitRuntimeClass();
    /**
     * Initialize JSContext class
     */
    void InitContextClass();
    /**
     * Initialize JSValue class
     */
    void InitValueClass();
    /**
     * Initialize JSON class
     */
    void InitJSONClass();
    /**
     * Initialize JSClass class
     */
     void InitClassDefinition();
public:
    /**
     * Find java class with name
     * @param name
     * @return
     */
    JNIClass *FindClass(const std::string& name);
    /**
     * Load all export jni classes
     */
    void LoadJNIClasses();
};

#define FIND_CLASS(cls_name)    JNICache::Instance().FindClass(#cls_name)->GetClass()

#define GET_METHOD(cls_name, method_name) \
JNICache::Instance().FindClass(#cls_name)->GetMethod(#method_name)->GetMethodID()

#define GET_FIELD(cls_name, var_name) \
JNICache::Instance().FindClass(#cls_name)->GetVariable(#var_name)->GetFieldID()

#endif //QUICKJS_ANDROID_JNICACHE_H
