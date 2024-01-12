//
// Created by huangjy on 2022/1/18.
//

#ifndef QUICKJS_ANDROID_JNIRECYCLER_H
#define QUICKJS_ANDROID_JNIRECYCLER_H

#include <jni.h>
#include <map>
#include "quickjs.h"

class JNIRecycler {

private:
    std::map<JSContext *, jobject> ctxObjs;
private:
    JNIRecycler();
    ~JNIRecycler();
    JNIRecycler(const JNIRecycler &);
    JNIRecycler &operator=(const JNIRecycler &);
public:
    /**
     * Singleton instance of JNIRecycler
     * @return
     */
    static JNIRecycler &Instance();
public:
    /**
     * Set JSContext java object with context reference
     * @param ctxRef JSContext reference pointer
     * @param context JSContext java object
     */
    void SetContext(JSContext *ctxRef, const jobject context);
    /**
     * Get JSContext java object with context reference
     * @param ctxRef JSContext reference pointer
     * @return JSContext java object
     */
    jobject GetContext(JSContext *ctxRef);
    /**
     * Remove JSContext java object with context reference
     * @param ctxRef JSContext reference pointer
     */
    void RemoveContext(JSContext *ctxRef);
};


#endif //QUICKJS_ANDROID_JNIRECYCLER_H
