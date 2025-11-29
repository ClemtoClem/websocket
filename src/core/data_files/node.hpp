#ifndef DATA_FILE_NODE_HPP
#define DATA_FILE_NODE_HPP

#include "../types.hpp"
#include "../ptr.hpp"
#include "../string.hpp"
#include "../map.hpp"

namespace core::data_file {

class node_t {
public:
    enum Type {
        NONE,
        ARRAY,
        OBJECT,
        BOOL,
        S8, U8,
        S16, U16,
        S32, U32,
        S64, U64,
        F32, F64,
        STRING
    };

    string_t get_name() const { return name_; }
    ptr_t<node_t> get_parent() const { return parent_; }
    optional_t<ptr_t<node_t>> get_child(const string_t& name) const {
        return childs_.at(name);
    }

protected:
    node_t(Type type, const string_t& name) : type_(type), name_(name) {}

    virtual ~node_t() {};

    struct OBJECT {
        Type type_;
        string_t name_;
        ptr_t<node_t> parent_;
        map_t<string_t, ptr_t<node_t>> childs_;
    };

    ptr_t<OBJECT> obj;

    void _copy_(const node_t& other) noexcept {
        obj = other.obj;
    }
};

class node_none_t: public node_t {
public:
    node_none_t(const string_t& name) : node_t(Type::NONE, name) {}
};

template<typename T>
class node_value_t: public node_t {
public:
    node_value_t(Type type, const string_t& name, T value) : node_t(type, name), value_(value) {}

    T get_value() const { return value_; }

    void set_value(T value) { value_ = value; }
protected:
    T value_;
};

class node_bool_t: public node_value_t<bool> {
public:
    node_bool_t(const string_t& name, bool value = false) : node_value_t(node_t::Type::BOOL, name, value) {}
};

class node_s8_t: public node_value_t<s8> {
public:
    node_s8_t(const string_t& name, s8 value = 0) : node_value_t(node_t::Type::S8, name, value) {}

};

class node_u8_t: public node_value_t<u8> {
public:
    node_u8_t(const string_t& name, u8 value = 0) : node_value_t(node_t::Type::U8, name, value) {}

};

class node_s16_t: public node_value_t<s16> {
public:
    node_s16_t(const string_t& name, s16 value = 0) : node_value_t(node_t::Type::S16, name, value) {}

};

class node_u16_t: public node_value_t<u16> {
public:
    node_u16_t(const string_t& name, u16 value = 0) : node_value_t(node_t::Type::U16, name, value) {}

};

class node_s32_t: public node_value_t<s32> {
public:
    node_s32_t(const string_t& name, s32 value = 0) : node_value_t(node_t::Type::S32, name, value) {}

};

class node_u32_t: public node_value_t<u32> {
public:
    node_u32_t(const string_t& name, u32 value = 0) : node_value_t(node_t::Type::U32, name, value) {}

};

class node_s64_t: public node_value_t<s64> {
public:
    node_s64_t(const string_t& name, s64 value = 0) : node_value_t(node_t::Type::S64, name, value) {}

};

class node_u64_t: public node_value_t<u64> {
public:
    node_u64_t(const string_t& name, u64 value = 0) : node_value_t(node_t::Type::U64, name, value) {}

};

class node_f32_t: public node_value_t<f32> {
public:
    node_f32_t(const string_t& name, f32 value = 0.0f) : node_value_t(node_t::Type::F32, name, value) {}

};

class node_f64_t: public node_value_t<f64> {
public:
    node_f64_t(const string_t& name, f64 value = 0.0) : node_value_t(node_t::Type::F64, name, value) {}

};

} /* core::data_file */

#endif /* DATA_FILE_NODE_HPP */