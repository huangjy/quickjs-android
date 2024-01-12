//
// Created by huangjy on 2021/12/29.
//

#include "QJSCache.h"
#include "QJSRecycler.h"
#include "JNIUtility.h"
#include "QJSValue.h"

QJSCache::QJSCache() {
}

QJSCache::~QJSCache() {

}

void QJSCache::SetClassDefCache(JSRuntime *runtime, QJSClass *classDef) {
    if(runtime == nullptr || classDef == nullptr){
        return;
    }
    std::string className(classDef->className);
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache == nullptr){
        return;
    }
    if(cache->classDefs[className] != nullptr){
        return;
    }
    cache->classDefs[className] = classDef;
}

QJSClass *QJSCache::GetClassDefCache(JSRuntime *runtime, const char *name) {
    if(runtime == nullptr || name == nullptr){
        return nullptr;
    }
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache == nullptr){
        return nullptr;
    }
    std::string className(name);
    return cache->classDefs[className];
}

void QJSCache::RemoveClassDefCache(JSRuntime *runtime, const char *name) {
    if(runtime == nullptr || name == nullptr){
        return;
    }
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache == nullptr){
        return;
    }
    std::string className(name);
    cache->classDefs.erase(className);
}

void QJSCache::ClearClassDefCache(JSRuntime *runtime) {
    if(runtime == nullptr){
        return;
    }
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache == nullptr){
        return;
    }
    for(auto &item : cache->classDefs) {
        QJSClass::QJS_ReleaseClass(runtime, item.second);
    }
    cache->classDefs.clear();
}

bool QJSCache::isJavaExportClass(JSRuntime *runtime, const JSValue &value) {
    if(runtime == nullptr){
        return false;
    }
    QJSCache *cache = QJSRecycler::Instance().Get(runtime);
    if(cache == nullptr){
        return false;
    }
    JSClassID classId = JS_GetClassID(runtime, value);
    for(auto &item : cache->classDefs) {
        if(item.second->classID == classId){
            return true;
        }
    }
    return false;
}