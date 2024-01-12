//
// Created by huangjy on 2021/11/1.
//

#ifndef QUICKJS_ANDROID_QJSCONTEXT_H
#define QUICKJS_ANDROID_QJSCONTEXT_H

#include "quickjs.h"
#include <string>
#include <jni.h>
#include <JSInterface.h>

class QJSContext {
public:
    /**
     * Create new JS Context
     * @param runtime
     * @return
     */
    static JSContext *QJS_NewContext(JSRuntime * runtime = nullptr);

    /**
     * Evaluate script in JS Context
     * @param context JSContext
     * @param script Javascript string
     * @param sourceURL Source url string
     * @return JSScript evaluate result
     */
    static JSValue QJS_EvaluateScript(JSContext *context, const char* script, const char* sourceURL);

    /**
     * Compile script in JS Context
     * @param context JSContext
     * @param script Javascript string
     * @param sourceURL Source url string
     * @return JSScript compile result
     */
    static JSValue QJS_CompileScript(JSContext *context, const char* script, const char* sourceURL);

    /**
     * Evaluate binary in JS Context
     * @param context JSContext
     * @param script Javascript binary
     * @param int binary length
     * @param sourceURL Source url string
     * @return JSScript evaluate result
     */
    static JSValue QJS_EvaluateBinary(JSContext *context, const char* script, int len, const char* sourceURL);

    /**
     * Release JS Context
     * @param context
     */
    static void QJS_FreeContext(JSContext *context);

    /**
     * Report exception when evaluate script
     * @param context JSContext
     */
     static void QJS_ReportException(JSContext *context);

     /**
      * Execute pending job for next tick
      * @param context JSContext
      */
     static void QJS_ExecutePendingJob(JSContext *context);

    /**
     * Get global object of current context
     * @param context JSContext
     */
     static JSValue QJS_GetGlobalObject(JSContext *context);
};


#endif //QUICKJS_ANDROID_QJSCONTEXT_H
