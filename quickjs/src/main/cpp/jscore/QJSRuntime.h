//
// Created by huangjy on 2021/11/1.
//

#ifndef QUICKJS_ANDROID_QJSRUNTIME_H
#define QUICKJS_ANDROID_QJSRUNTIME_H

#include "quickjs.h"

class QJSRuntime {
public:
    /**
     * Create new JSRuntime
     * @return JSRuntime instance
     */
    static JSRuntime *QJS_NewRuntime();

    /**
     * Run garbage collection with JSRuntime
     * @param JSRuntime instance
     */
    static void QJS_RunGC(JSRuntime *runtime);
    /**
     * Release JSRuntime instance
     * @param runtime
     */
    static void QJS_FreeRuntime(JSRuntime *runtime);
};

#endif //QUICKJS_ANDROID_QJSRUNTIME_H
