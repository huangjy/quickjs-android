//
// Created by huangjy on 2022/3/1.
//

#ifndef QUICKJS_ANDROID_QJSRECYCLER_H
#define QUICKJS_ANDROID_QJSRECYCLER_H

#include "QJSCache.h"
#include "QJSRuntime.h"
#include <map>
#include "quickjs.h"

class QJSRecycler {
private:
    std::map<JSRuntime *, QJSCache *> jsCaches;
private:
    QJSRecycler();
    ~QJSRecycler();
    QJSRecycler(const QJSRecycler &);
    QJSRecycler &operator=(const QJSRecycler &);
public:
    /**
     * Singleton instance of QJSCache
     * @return QJSCache instance
     */
    static QJSRecycler &Instance();
    /**
     * Store QJSCache with JSRuntime
     * @param runtime JSRuntime pointer
     * @param cache QJSCache instance
     */
    void Set(JSRuntime *runtime, QJSCache *cache);
    /**
     * Get QJSCache with JSRuntime pointer
     * @param runtime JSRuntime pointer
     * @return QJSCache instance
     */
    QJSCache *Get(JSRuntime *runtime);

    /**
     * Remove QJSCache with JSRuntime pointer
     * @param runtime JSRuntime pointer
     */
    void Remove(JSRuntime *runtime);
};


#endif //QUICKJS_ANDROID_QJSRECYCLER_H
