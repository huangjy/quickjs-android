//
// Created by huangjy on 2021/12/29.
//

#ifndef QUICKJS_ANDROID_QJSCACHE_H
#define QUICKJS_ANDROID_QJSCACHE_H

#include "quickjs.h"
#include <jni.h>
#include <map>
#include <string>
#include <vector>
#include "QJSClass.h"

class QJSCache {
private:
    std::map<std::string, QJSClass *> classDefs;
public:
    QJSCache();
    ~QJSCache();
public:
    /**
     * Store JSClass definition with JSClass value
     * @param runtime JSRuntime pointer
     * @param classDef JSClass definition
     */
    static void SetClassDefCache(JSRuntime *runtime, QJSClass *classDef);

    /**
     * Get JSClass definition with JSClass value
     * @param runtime JSRuntime pointer
     * @param name JSClass name string
     * @return JSClass definition
     */
    static QJSClass *GetClassDefCache(JSRuntime *runtime, const char *name);

    /**
     * Remove JSClass definition with JSClass value
     * @param runtime JSRuntime pointer
     * @param name JSClass name string
     */
    static void RemoveClassDefCache(JSRuntime *runtime, const char *name);

    /**
     * Clear JSClass definition with class name
     * @param runtime JSRuntime pointer
     * @param iterator Clear iterator
     * @return JSClass definition
     */
    static void ClearClassDefCache(JSRuntime *runtime);

    /**
     * Clear JSClass definition with class name
     * @param runtime JSRuntime pointer
     * @param iterator Clear iterator
     * @return JSClass definition
     */
    static bool isJavaExportClass(JSRuntime *runtime, const JSValue &value);

};



#endif //QUICKJS_ANDROID_QJSCACHE_H
