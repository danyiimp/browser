// Copyright (C) 2023-2026  Lightpanda (Selecy SAS)
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// v8::ObjectTemplate::SetAccessCheckCallbackAndHandler is in the prebuilt
// archive, but the shared library's version script does not export it (only
// v8__*). This translation unit is the missing C binding. A static link
// resolves the hidden C++ symbol from the archive; a dev_fast link uses a
// libc_v8.so relinked with this file (see build.zig).

namespace v8 {

template <class T>
class Local {
public:
    T* val_;
    T* operator*() const { return val_; }
    T* operator->() const { return val_; }
};

class Value;
class Context;
class Object;
class ObjectTemplate;

using AccessCheckCallback = bool (*)(Local<Context>, Local<Object>, Local<Value>);

struct NamedPropertyHandlerConfiguration;
struct IndexedPropertyHandlerConfiguration;

class ObjectTemplate {
public:
    void SetAccessCheckCallbackAndHandler(
        AccessCheckCallback callback,
        const NamedPropertyHandlerConfiguration& named_handler,
        const IndexedPropertyHandlerConfiguration& indexed_handler,
        Local<Value> data);
};

} // namespace v8

static v8::Local<v8::Value> localFromPtr(const v8::Value* ptr) {
    // Same representation as zig-v8's ptr_to_local: Local<T> is one pointer.
    return *reinterpret_cast<const v8::Local<v8::Value>*>(&ptr);
}

extern "C" __attribute__((visibility("default"))) void v8__ObjectTemplate__SetAccessCheckCallbackAndHandler(
    const v8::ObjectTemplate* self,
    v8::AccessCheckCallback callback,
    const v8::NamedPropertyHandlerConfiguration* named,
    const v8::IndexedPropertyHandlerConfiguration* indexed,
    const v8::Value* data_or_null) {
    const v8::ObjectTemplate* ptr = self;
    const auto local = *reinterpret_cast<const v8::Local<v8::ObjectTemplate>*>(&ptr);
    const v8::Local<v8::Value> data = data_or_null ? localFromPtr(data_or_null) : v8::Local<v8::Value>{};
    local->SetAccessCheckCallbackAndHandler(callback, *named, *indexed, data);
}
