//
// Created by huangjy on 2021/11/11.
//

#include "JNIMethod.h"

JNIMethod::JNIMethod(const std::string& name, const std::string& sign, bool is_static) {
    this->name = name;
    this->sign = sign;
    this->is_static = is_static;
}

JNIMethod::~JNIMethod() {

}

void JNIMethod::LoadMethod(jclass* clazz) {
    if(clazz == nullptr){
        LOGE("Class can not be null!");
        return;
    }
    JNIEnv *env = JNI_GetEnv();

    if(this->name.length() == 0 || this->sign.length() == 0) {
        LOGE("Class %s method name or sign can not be empty", this->name.c_str());
        return;
    }
    const char *name = this->name.c_str();
    const char *sign = this->sign.c_str();

    jmethodID methodId = nullptr;
    if(this->is_static){
        methodId = env->GetStaticMethodID(*clazz, name, sign);
    } else {
        methodId = env->GetMethodID(*clazz, name, sign);
    }

    if(methodId == nullptr){
        LOGE("Can not find method %s", name);
        return;
    }
    this->method = methodId;
}

jmethodID JNIMethod::GetMethodID() {
    return this->method;
}
