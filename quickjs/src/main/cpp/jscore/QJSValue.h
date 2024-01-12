//
// Created by huangjy on 2021/12/17.
//

#ifndef QUICKJS_ANDROID_QJSVALUE_H
#define QUICKJS_ANDROID_QJSVALUE_H

#include "quickjs.h"
#include <jni.h>
#include <string>

static const int TYPE_NULL      = 0;
static const int TYPE_UNDEFINED = 1;
static const int TYPE_INTEGER   = 2;
static const int TYPE_DOUBLE    = 3;
static const int TYPE_BOOLEAN   = 4;
static const int TYPE_STRING    = 5;
static const int TYPE_FUNCTION  = 6;
static const int TYPE_ARRAY     = 7;
static const int TYPE_OBJECT    = 8;
static const int TYPE_EXPORT    = 9;
static const int TYPE_EXCEPTION = 10;
static const int TYPE_UNKNOWN   = 99;

class QJSValue {
private:
    /**
     * For two purpose
     * 1. Calculate how many JSValue was created;
     * 2. Match Java JSValue and C++ JSValue through index;
     */
    static long JSValue_Index;
public:
    /**
     * Create new JSValue with Java object
     * @param context Current JSContext
     * @param object Java object
     * @return JSValue instance
     */
    static JSValue QJS_NewObject(JSContext *context, const jobject object);

    /**
     * Create new function with function id
     * @param context Current JSContext
     * @param function Function handler
     * @return JSValue of function
     */
    static JSValue QJS_NewFunction(JSContext *context, jobject function);

    /**
     * Create new object with json string
     * @param context Current JSContext
     * @param json JSON string pointer
     * @return JSValue of JSON object
     */
    static JSValue QJS_NewJSON(JSContext * context, const char* json);

    /**
     * Get opaque data of JSValue instance
     * @param context Current JSContext reference
     * @param value Current JSValue instance
     * @return Opaque instance of current JSValue instance
     */
    static jobject QJS_GetOpaque(JSContext *context, const JSValue& value);

    /**
     * Set property with name to current JSValue instance
     * @param context Current JSContext reference
     * @param target Current JSValue instance
     * @param key Property name string
     * @param property Property value instance
     */
    static void QJS_SetProperty(JSContext *context, const JSValue& target, const char* key, const JSValue& property);

    /**
     * Get property with name of current JSValue instance
     * @param context Current JSContext reference
     * @param target Current JSValue instance
     * @param key Property name string
     * @return Property value instance
     */
    static JSValue QJS_GetProperty(JSContext *context, const JSValue& target, const char* key);

    /**
     * Convert JSValue instance to json string
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return JSON string
     */
    static JSValue QJS_JSONString(JSContext *context, const JSValue& value);

    /**
     * Call javascript function with arguments
     * @param context Current JSContext reference
     * @param func Function JSValue instance
     * @param target Target JSValue instance
     * @param argc Arguments count
     * @param argv Arguments array pointer
     * @return JSValue return value
     */
    static JSValue QJS_ExecFunction(JSContext *context, const JSValue& func, const JSValue& target, int argc, JSValueConst *argv);

    /**
     * Javascript function callback implementation
     * @param ctx Current JSContext reference
     * @param func Function JSValue instance
     * @param argc Argument count
     * @param argv Arguments array pointer
     * @param magic Magic number
     * @param data Function param data
     * @return JSValue return value
     */
    static JSValue QJS_FunctionCallback(JSContext *context, JSValue func, int argc, JSValue* argv, int magic, JSValueConst *data);

    /**
     * Get object type of current JSValue
     * @param context Current JSContext reference
     * @param value JSValue instance
     * @return JSValue type (Java JSValue type)
     */
    static int QJS_GetValueType(JSContext *context, const JSValue& value);

    /**
     * Duplicate JSValue instance
     * @param context Current JSContext reference
     * @param value JSValue instance
     */
    static JSValue QJS_DupValue(JSContext *context, const JSValue &value);

    /**
     * Release JSValue instance
     * @param context Current JSContext reference
     * @param value JSValue instance
     */
    static void QJS_FreeValue(JSContext *context, JSValue &value);

    /**
     * Print JSValue Description
     * @param context
     * @param value
     * @param desc
     */
    static void QJS_PrintValue(JSContext *context, const JSValue &value, const char *desc);
};


#endif //QUICKJS_ANDROID_QJSVALUE_H
