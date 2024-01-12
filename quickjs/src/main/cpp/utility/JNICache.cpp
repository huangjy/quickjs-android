//
// Created by huangjy on 2021/11/11.
//

#include "JNICache.h"

JNICache::JNICache() {
}

JNICache::~JNICache() {

}

JNICache & JNICache::Instance() {
    static JNICache instance;
    return instance;
}

void JNICache::InitRuntimeClass() {
    JNIClass *clazz = new JNIClass("com/quickjs/JSRuntime");
    clazz->InitVariables({{
                                  {"name","runtimeRef"},
                                  {"sign", "J"}
                          }});
    this->classes["JSRuntime"] = clazz;
}


void JNICache::InitContextClass() {
    JNIClass *clazz = new JNIClass("com/quickjs/JSContext");
    clazz->InitMethods({{
                                {"name", "release"},
                                {"sign", "()V"}
                        },{
                                {"name", "jsConstructor"},
                                {"sign", "(Ljava/lang/String;Lcom/quickjs/JSObject;[Ljava/lang/Object;)Ljava/lang/Object;"}
                        },{
                                {"name", "jsPropGetter"},
                                {"sign", "(Ljava/lang/String;Ljava/lang/Object;Ljava/lang/String;)Ljava/lang/Object;"}
                        },{
                                {"name", "jsPropSetter"},
                                {"sign", "(Ljava/lang/String;Ljava/lang/Object;Ljava/lang/String;Ljava/lang/Object;)V"}
                        },{
                                {"name", "jsCallFunction"},
                                {"sign", "(Ljava/lang/String;Ljava/lang/Object;Ljava/lang/String;[Ljava/lang/Object;)Ljava/lang/Object;"}
                        },{
                                {"name", "jsCallMethod"},
                                {"sign", "(Lcom/quickjs/JSFunctionHandler;[Ljava/lang/Object;)Ljava/lang/Object;"}
                        },{
                                {"name", "jsException"},
                                {"sign", "(Ljava/lang/String;Ljava/lang/String;)V"}
                        }});
    clazz->InitVariables({{
                                  {"name","contextRef"},
                                  {"sign", "J"}
                          }});
    this->classes["JSContext"] = clazz;
}

void JNICache::InitValueClass() {
    JNIClass *clazz = nullptr;

    // JSValue class
    clazz = new JNIClass("com/quickjs/JSObject");
    clazz->InitMethods({{
                                {"name", "<init>"},
                                {"sign", "(Lcom/quickjs/JSContext;IJJLjava/lang/String;)V"}
                        }});
    clazz->InitVariables({{

                                  {"name","tagValue"},
                                  {"sign", "J"}
                          },{

                                  {"name","pValue"},
                                  {"sign", "J"}
                          }});
    this->classes["JSObject"] = clazz;
}

void JNICache::InitSystemClass() {
    JNIClass *clazz = nullptr;
    // Class
    clazz = new JNIClass("java/lang/Class");
    clazz->InitMethods({{
                                {"name", "getSimpleName"},
                                {"sign", "()Ljava/lang/String;"}
                        }});
    this->classes["Class"] = clazz;

    // Integer
    clazz = new JNIClass("java/lang/Integer");
    clazz->InitMethods({{
                                {"name", "intValue"},
                                {"sign", "()I"}
                        },{
                                {"name", "<init>"},
                                {"sign", "(I)V"}

                        }});
    this->classes["Integer"] = clazz;

    // Long
    clazz = new JNIClass("java/lang/Long");
    clazz->InitMethods({{
                                {"name", "longValue"},
                                {"sign", "()J"}
                        },{
                                {"name", "<init>"},
                                {"sign", "(J)V"}

                        }});
    this->classes["Long"] = clazz;

    // Double
    clazz = new JNIClass("java/lang/Double");
    clazz->InitMethods({{
                                {"name", "doubleValue"},
                                {"sign", "()D"}
                        },{
                                {"name", "<init>"},
                                {"sign", "(D)V"}

                        }});
    this->classes["Double"] = clazz;

    // Boolean
    clazz = new JNIClass("java/lang/Boolean");
    clazz->InitMethods({{
                                {"name", "booleanValue"},
                                {"sign", "()Z"}
                        },{
                                {"name", "<init>"},
                                {"sign", "(Z)V"}

                        }});
    this->classes["Boolean"] = clazz;


    // Integer
    clazz = new JNIClass("java/lang/String");
    this->classes["String"] = clazz;

    // Object
    clazz = new JNIClass("java/lang/Object");
    clazz->InitMethods({{
                                {"name", "getClass"},
                                {"sign", "()Ljava/lang/Class;"}
                        }, {
                                {"name", "toString"},
                                {"sign", "()Ljava/lang/String;"}
                        }, {
                                {"name", "hashCode"},
                                {"sign", "()I"}
                        }});
    this->classes["Object"] = clazz;
}

void JNICache::InitClassDefinition() {
    JNIClass *clazz = nullptr;
    // JSClass
    clazz = new JNIClass("com/quickjs/JSClass");
    clazz->InitVariables({{
                                  {"name", "name"},
                                  {"sign", "Ljava/lang/String;"}
                          }});
    clazz->InitMethods({{
                                {"name", "getExportFields"},
                                {"sign", "()[Lcom/quickjs/JSProperty;"},
                        }, {
                                {"name", "getExportFunctions"},
                                {"sign", "()[Lcom/quickjs/JSFunction;"},
                        }, {
                                {"name", "getSuperClassName"},
                                {"sign", "()Ljava/lang/String;"},
                        }});
    this->classes["JSClass"] = clazz;

    // JSProperty
    clazz = new JNIClass("com/quickjs/JSProperty");
    clazz->InitVariables({{
                                  {"name", "name"},
                                  {"sign", "Ljava/lang/String;"}
                          }});
    this->classes["JSProperty"] = clazz;

    // JSFunction
    clazz = new JNIClass("com/quickjs/JSFunction");
    clazz->InitVariables({{
                                  {"name", "name"},
                                  {"sign", "Ljava/lang/String;"}
                          }});
    this->classes["JSFunction"] = clazz;
}

void JNICache::LoadJNIClasses() {
    // Java system class
    InitSystemClass();
    // JSContext class
    InitContextClass();
    // JSValue class
    InitValueClass();
    // JSClass class
    InitClassDefinition();
}

JNIClass *JNICache::FindClass(const std::string& name) {
    if(name.length() <= 0){
        LOGE("Class name can not be null!");
        return nullptr;
    }
    JNIClass *clazz =  this->classes[name];
    if(clazz == nullptr){
        LOGE("Class %s may not be registered!", name.c_str());
        return nullptr;
    }
    return clazz;
}