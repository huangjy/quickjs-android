//
// Created by huangjy on 2022/1/18.
//

#include "JNIRecycler.h"
#include "JSInterface.h"
#include "JNIUtility.h"

JNIRecycler::JNIRecycler() {
}

JNIRecycler::~JNIRecycler() {
}

JNIRecycler & JNIRecycler::Instance() {
    static JNIRecycler instance;
    return instance;
}

void JNIRecycler::SetContext(JSContext *ctxRef, const jobject context) {
    if(context == nullptr){
        return;
    }
    jobject objRef = JNIUtility::JNI_RetainObject(context);
    this->ctxObjs[ctxRef] = objRef;
}

jobject JNIRecycler::GetContext(JSContext *ctxRef) {
    return this->ctxObjs[ctxRef];
}

void JNIRecycler::RemoveContext(JSContext *ctxRef) {
    if(ctxRef == nullptr) {
        return;
    }
    jobject objRef = this->ctxObjs[ctxRef];
    JNIUtility::JNI_ReleaseObject(objRef);
    this->ctxObjs.erase(ctxRef);
}