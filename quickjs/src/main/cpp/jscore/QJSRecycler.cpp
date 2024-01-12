//
// Created by huangjy on 2022/3/1.
//

#include "QJSRecycler.h"

QJSRecycler::QJSRecycler() {
}

QJSRecycler::~QJSRecycler() {
}

QJSRecycler &QJSRecycler::Instance() {
    static QJSRecycler instance;
    return instance;
}

void QJSRecycler::Set(JSRuntime *runtime, QJSCache *cache) {
    if(runtime == nullptr || cache == nullptr){
        return;
    }
    if(this->jsCaches[runtime] != nullptr){
        return;
    }
    this->jsCaches[runtime] = cache;
}

QJSCache *QJSRecycler::Get(JSRuntime *runtime) {
    if(runtime == nullptr){
        return nullptr;
    }
    return this->jsCaches[runtime];
}

void QJSRecycler::Remove(JSRuntime *runtime) {
    if(runtime == nullptr){
        return;
    }
    this->jsCaches.erase(runtime);
}