//
// Created by huangjy on 2021/11/1.
//

#include <memory>
#include "QJSContext.h"
#include "QJSRuntime.h"
#include "JNIUtility.h"
#include "QJSCache.h"
#include "JSInterface.h"
#include "QJSValue.h"

JSContext *QJSContext::QJS_NewContext(JSRuntime * runtime) {
    if(runtime == nullptr){
        LOGE("JSRuntime can not be null!");
        return nullptr;
    }
    return JS_NewContext(runtime);
}

JSValue QJSContext::QJS_EvaluateScript(JSContext *context, const char* script, const char* sourceURL) {
    if(context == nullptr || script == nullptr) {
        return JS_UNDEFINED;
    }
    JSValue result = JS_Eval(context, script, strlen(script), sourceURL, JS_EVAL_TYPE_GLOBAL);
    // fix promise problem
    QJSContext::QJS_ExecutePendingJob(context);

    return result;
}

JSValue QJSContext::QJS_CompileScript(JSContext *context, const char* script, const char* sourceURL) {
    if(context == nullptr || script == nullptr) {
        return JS_UNDEFINED;
    }
    return JS_Eval(context, script, strlen(script), sourceURL, JS_EVAL_FLAG_COMPILE_ONLY);
}

JSValue QJSContext::QJS_EvaluateBinary(JSContext *context, const char* script, int len, const char* sourceURL) {
    if(context == nullptr || script == nullptr) {
        return JS_UNDEFINED;
    }
    JSValue result = JS_EvalBinary(context, reinterpret_cast<const uint8_t*>(script), len,  JS_EVAL_TYPE_GLOBAL);
    // fix promise problem
    QJSContext::QJS_ExecutePendingJob(context);

    return result;
}

void QJSContext::QJS_ReportException(JSContext *context) {
    JSValue exception = JS_GetException(context);
    const char *exception_info = JS_ToCString(context, exception);

    JSValue stack = JS_GetPropertyStr(context, exception, "stack");
    const char *stack_info = JS_ToCString(context, stack);

    JNIUtility::JNI_ReportException(context, exception_info, stack_info);

    QJSValue::QJS_FreeValue(context, exception);
    QJSValue::QJS_FreeValue(context, stack);
}

void QJSContext::QJS_FreeContext(JSContext *context) {
    if(context == nullptr){
        return;
    }
    JS_FreeContext(context);
}

void QJSContext::QJS_ExecutePendingJob(JSContext *context) {
    if(context == nullptr) {
        return;
    }

    int ret = 0;
    JSRuntime *runtime = JS_GetRuntime(context);
    do {
        ret = JS_ExecutePendingJob(runtime, &context);
    } while (ret > 0);
}

JSValue QJSContext::QJS_GetGlobalObject(JSContext *context) {
    if(context == nullptr) {
        return JS_UNDEFINED;
    }

    return JS_GetGlobalObject(context);
}