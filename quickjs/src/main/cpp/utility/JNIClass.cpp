//
// Created by huangjy on 2021/11/11.
//

#include "JNIClass.h"

JNIClass::JNIClass(const std::string& name) {
    this->name = name;
    this->_LoadClass();
}

JNIClass::~JNIClass() {
}

void JNIClass::_LoadClass() {
    if(this->name.length() == 0){
        LOGE("Class name is empty!");
        return;
    }
    JNIEnv *env = JNI_GetEnv();
    const char *name = this->name.c_str();
    jclass clazz = env->FindClass(name);
    if(clazz == nullptr){
        LOGE("Can not find class %s", name);
        return;
    }
    this->clazz = static_cast<jclass>(env->NewGlobalRef(clazz));
    env->DeleteLocalRef(clazz);
}

void JNIClass::InitMethods(const std::vector<std::map<std::string, std::string>>& methods) {
    for(auto methodDesc : methods){
        std::string name(std::move(methodDesc["name"]));
        std::string sign(std::move(methodDesc["sign"]));
        bool is_static = (methodDesc["is_static"] == "true");

        if(name.length() == 0 || sign.length() == 0){
            LOGE("Method name or sign can not be empty!");
            continue;
        }
        JNIMethod *method = new JNIMethod(name, sign, is_static);
        method->LoadMethod(&(this->clazz));
        this->methods[name] = method;
    }
}

jclass JNIClass::GetClass() {
    return this->clazz;
}

JNIMethod * JNIClass::GetMethod(const std::string& name) {
    if(name.length() <= 0){
        LOGE("Method name or sign can not be empty!");
        return nullptr;
    }
    JNIMethod *method = this->methods[name];
    if(method == nullptr){
        LOGE("Method %s can not be found", name.c_str());
        return nullptr;
    }
    return method;
}

void JNIClass::InitVariables(const std::vector<std::map<std::string, std::string>>& variables) {
    for(auto varDesc : variables){
        std::string name(std::move(varDesc["name"]));
        std::string sign(std::move(varDesc["sign"]));

        if(name.length() == 0 || sign.length() == 0){
            LOGE("Variable name or sign can not be empty!");
            continue;
        }
        JNIVariable *variable = new JNIVariable(name, sign);
        variable->LoadField(&(this->clazz));
        this->variables[name] = variable;
    }
}

JNIVariable * JNIClass::GetVariable(const std::string& name) {
    if(name.length() <= 0){
        LOGE("Variable name or sign can not be empty!");
        return nullptr;
    }
    JNIVariable *variable = this->variables[name];
    if(variable == nullptr){
        LOGE("Variable %s can not be found", name.c_str());
        return nullptr;
    }
    return variable;
}