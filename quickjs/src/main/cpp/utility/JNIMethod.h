//
// Created by huangjy on 2021/11/11.
//

#ifndef QUICKJS_ANDROID_JNIMETHOD_H
#define QUICKJS_ANDROID_JNIMETHOD_H

#include <string>
#include "JSInterface.h"

class JNIMethod {
private:
    std::string name;
    std::string sign;
    jmethodID method;
    bool is_static;
public:
    JNIMethod(const std::string& name, const std::string& sign, bool is_static);
    ~JNIMethod();
public:
    /**
     * Get method id
     * @return
     */
    jmethodID GetMethodID();
    /**
     * Load method of class
     * @param clazz
     */
    void LoadMethod(jclass* clazz);
};


#endif //QUICKJS_ANDROID_JNIMETHOD_H
