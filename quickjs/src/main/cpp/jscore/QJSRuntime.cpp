//
// Created by huangjy on 2021/11/1.
//

#include "QJSRuntime.h"
#include "QJSRecycler.h"

JSRuntime *QJSRuntime::QJS_NewRuntime() {
    JSRuntime *runtime = JS_NewRuntime();
    if(runtime == nullptr){
        return nullptr;
    }
    QJSCache *cache = new QJSCache();
    QJSRecycler::Instance().Set(runtime, cache);

    return runtime;
}

void QJSRuntime::QJS_RunGC(JSRuntime *runtime) {
    if(runtime == nullptr){
        return;
    }
    JS_RunGC(runtime);
}

void QJSRuntime::QJS_FreeRuntime(JSRuntime *runtime) {
    if(runtime == nullptr){
        return;
    }
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache != nullptr){
        cache->ClearClassDefCache(runtime);
        delete cache;
    }
    QJSRecycler::Instance().Remove(runtime);
    JS_FreeRuntime(runtime);
}