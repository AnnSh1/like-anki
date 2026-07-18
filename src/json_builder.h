#pragma once

#include <string>
#include <vector>
#include <optional>
#include "json.h"

namespace json {

class Builder;
class AfterKeyContext;
class DictItemsContext;
class ArrayItemsContext;

class BaseContext {
protected:
    Builder& builder_;
public:
    BaseContext(Builder& builder) : builder_(builder) {}
};

class DictItemsContext : public BaseContext {
public: 
    DictItemsContext(Builder& builder) : BaseContext(builder) {}

    AfterKeyContext Key(std::string key);
    Builder& EndDict();
};

class ArrayItemsContext : public BaseContext {
public: 
    ArrayItemsContext(Builder& builder) : BaseContext(builder) {}

    ArrayItemsContext Value(Node::Value value);
    ArrayItemsContext StartArray();
    DictItemsContext StartDict();
    Builder& EndArray();
};

class AfterKeyContext : public BaseContext {
public:
    AfterKeyContext(Builder& builder) : BaseContext(builder) {}

    DictItemsContext Value(Node::Value value);
    DictItemsContext StartDict();
    ArrayItemsContext StartArray();
};

class Builder {
private:
    Node root_;  // корень
    std::vector<Node*> nodes_stack; // стек незавершённых;
    std::optional<std::string> last_key_;

    void StartNode(Node::Value value, bool in_stack);
 public:
    Builder() = default;
    ~Builder() = default; 

    AfterKeyContext Key(std::string key);
    Builder& Value(Node::Value value);
    ArrayItemsContext StartArray();
    DictItemsContext StartDict();
    Builder& EndDict();
    Builder& EndArray();
    Node Build();
};

}
