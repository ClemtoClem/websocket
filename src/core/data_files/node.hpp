#ifndef DATA_FILE_NODE_HPP
#define DATA_FILE_NODE_HPP

#include "../types.hpp"
#include "../ptr.hpp"
#include "../string.hpp"
#include "../map.hpp"

namespace core::data_file {

class Node {
public:
    enum Type {
        NONE,
        ARRAY,
        NODE,
        BOOL,
        S8, U8,
        S16, U16,
        S32, U32,
        S64, U64,
        F32, F64,
        STRING
    };

    String get_name() const { return hold_.name; }
    Pointer<Node> get_parent() const { return hold_.parent; }
    Optional<Pointer<Node>> get_child(const String& name) const {
        return hold_.childs.at(name);
    }

protected:
    Node(Type type, const String& name) noexcept {
        hold_ = Pointer<HOLD>(new HOLD{});
    }

    virtual ~Node() {
        // Destruction automatique par Pointer
    };

    struct HOLD {
        Type type;
        String name;
        Pointer<Node> parent;
        Map<String, Pointer<Node>> childs;
    };

    Pointer<HOLD> hold_;

    void _copy_(const Node& other) noexcept {
        hold_ = other.hold_;
    }
};

class NodeNone: public Node {
public:
    NodeNone(const String& name) : Node(Type::NONE, name) {}
};

template<typename T>
class NodeValue: public Node {
public:
    NodeValue(Type type, const String& name, T value) : Node(type, name), value_(value) {}

    T get_value() const { return value_; }

    void set_value(T value) { value_ = value; }
protected:
    T value_;
};

class NodeBool: public NodeValue<bool> {
public:
    NodeBool(const String& name, bool value = false) : NodeValue(Node::Type::BOOL, name, value) {}
};

class NodeS8: public NodeValue<s8> {
public:
    NodeS8(const String& name, s8 value = 0) : NodeValue(Node::Type::S8, name, value) {}

};

class NodeU8: public NodeValue<u8> {
public:
    NodeU8(const String& name, u8 value = 0) : NodeValue(Node::Type::U8, name, value) {}

};

class NodeS16: public NodeValue<s16> {
public:
    NodeS16(const String& name, s16 value = 0) : NodeValue(Node::Type::S16, name, value) {}

};

class NodeU16: public NodeValue<u16> {
public:
    NodeU16(const String& name, u16 value = 0) : NodeValue(Node::Type::U16, name, value) {}

};

class NodeS32: public NodeValue<s32> {
public:
    NodeS32(const String& name, s32 value = 0) : NodeValue(Node::Type::S32, name, value) {}

};

class NodeU32: public NodeValue<u32> {
public:
    NodeU32(const String& name, u32 value = 0) : NodeValue(Node::Type::U32, name, value) {}

};

class NodeS64: public NodeValue<s64> {
public:
    NodeS64(const String& name, s64 value = 0) : NodeValue(Node::Type::S64, name, value) {}

};

class NodeU64: public NodeValue<u64> {
public:
    NodeU64(const String& name, u64 value = 0) : NodeValue(Node::Type::U64, name, value) {}

};

class NodeF32: public NodeValue<f32> {
public:
    NodeF32(const String& name, f32 value = 0.0f) : NodeValue(Node::Type::F32, name, value) {}

};

class NodeF64: public NodeValue<f64> {
public:
    NodeF64(const String& name, f64 value = 0.0) : NodeValue(Node::Type::F64, name, value) {}

};

class NodeF64: public NodeValue<String> {
public:
    NodeF64(const String& name, String value = "") : NodeValue(Node::Type::STRING, name, value) {}

};

} /* core::data_file */

#endif /* DATA_FILE_NODE_HPP */