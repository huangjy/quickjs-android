//
// Created by huangjy on 2021/11/12.
//

#ifndef QUICKJS_ANDROID_JNIVARIABLE_H
#define QUICKJS_ANDROID_JNIVARIABLE_H

#include <string>
#include "JSInterface.h"

class JNIVariable {
    std::string name;
    std::string sign;
    jfieldID field;
public:
    JNIVariable(const std::string& name, const std::string& sign);
    ~JNIVariable();
public:
    /**
     * Get field id
     * @return
     */
    jfieldID GetFieldID();
    /**
     * Load variable of class
     * @param clazz
     */
    void LoadField(jclass* clazz);
};


#endif //QUICKJS_ANDROID_JNIVARIABLE_H
