//
// Created by huangjy on 2021/11/11.
//

#ifndef QUICKJS_ANDROID_JNICLASS_H
#define QUICKJS_ANDROID_JNICLASS_H

#include "JSInterface.h"
#include <string>
#include <map>
#include <vector>
#include "JNIMethod.h"
#include "JNIVariable.h"

class JNIClass {
private:
    std::string name;
    jclass clazz;
    std::map<std::string, JNIMethod *> methods;
    std::map<std::string, JNIVariable *> variables;
public:
    JNIClass(const std::string& name);
    ~JNIClass();
private:
    /**
     * Load java class
     */
    void _LoadClass();
public:
    /**
     * Get java class
     * @return
     */
    jclass GetClass();

    /**
     * Init all java methods
     * @param methods
     */
    void InitMethods(const std::vector<std::map<std::string, std::string>>& methods);

    /**
     * Get Method of current class
     * @param name
     * @param sign
     * @return
     */
    JNIMethod *GetMethod(const std::string& name);

    /**
     * Init all java methods
     * @param variables
     */
    void InitVariables(const std::vector<std::map<std::string, std::string>>& variables);

    /**
     * Get variable of current class
     * @param name Variable name
     * @return
     */
    JNIVariable *GetVariable(const std::string& name);
};


#endif //QUICKJS_ANDROID_JNICLASS_H
