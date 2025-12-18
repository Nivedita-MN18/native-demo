#include <node_api.h>

napi_value sumUpTo(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);

    double n;
    napi_get_value_double(env, args[0], &n);

    // Heavy CPU loop (native)
    double sum = 0;
    for (long long i = 0; i < (long long)n; i++) {
        sum += i;
    }

    napi_value result;
    napi_create_double(env, sum, &result);
    return result;
}

napi_value init(napi_env env, napi_value exports) {
    napi_value fn;
    napi_create_function(env, nullptr, 0, sumUpTo, nullptr, &fn);
    napi_set_named_property(env, exports, "sumUpTo", fn);
    return exports;
}

NAPI_MODULE(NODE_GYP_MODULE_NAME, init)
