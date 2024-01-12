//
// Created by huangjy on 2021/11/12.
//

#include "JNIVariable.h"

JNIVariable::JNIVariable(const std::string& name, const std::string& sign) {
    this->name = name;
    this->sign = sign;
}

JNIVariable::~JNIVariable() {

}

void JNIVariable::LoadField(jclass* clazz) {
    if(clazz == nullptr){
        LOGE("Class can not be null!");
        return;
    }
    JNIEnv *env = JNI_GetEnv();

    if(this->name.length() == 0 || this->sign.length() == 0) {
        LOGE("Class 0x%lx method name or sign can not be empty", (long)*clazz);
        return;
    }
    const char *name = this->name.c_str();
    const char *sign = this->sign.c_str();

    jfieldID fieldId = env->GetFieldID(*clazz, name, sign);
    if(fieldId == nullptr){
        LOGE("Can not find varibale %s", name);
        return;
    }
    this->field = fieldId;
}

jfieldID JNIVariable::GetFieldID() {
    return this->field;
}
