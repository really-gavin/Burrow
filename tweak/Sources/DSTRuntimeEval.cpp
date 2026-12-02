// Runs Burrow's script directly in Discord's JS runtime.
//
// Discord 355 no longer loads its bundle through -[RCTInstance _loadScriptFromSource:],
// so the script is evaluated from -[RCTHost instance:didInitializeRuntime:] instead,
// which React Native calls on the JS thread right before Discord's bundle is read.

#include <jsi/jsi.h>
#include <cstring>
#include <string>

namespace jsi = facebook::jsi;

static void copyError(char *out, size_t size, const char *message) {
    if (!out || size == 0) return;
    std::strncpy(out, message ? message : "unknown error", size - 1);
    out[size - 1] = '\0';
}

extern "C" bool DSTEvaluateInRuntime(void *runtimePointer, const void *bytes, size_t length,
                                     const char *url, char *error, size_t errorSize) {
    if (!runtimePointer || !bytes || length == 0) {
        copyError(error, errorSize, "no runtime or empty script");
        return false;
    }
    auto &runtime = *static_cast<jsi::Runtime *>(runtimePointer);
    std::string source(static_cast<const char *>(bytes), length);
    try {
        runtime.evaluateJavaScript(std::make_shared<jsi::StringBuffer>(std::move(source)),
                                   url ? url : "burrow://burrow.js");
        return true;
    } catch (const std::exception &e) {
        copyError(error, errorSize, e.what());
    } catch (...) {
        copyError(error, errorSize, "unknown exception");
    }
    return false;
}
