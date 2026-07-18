#include "json_builder.h"
namespace json {

//DictItemsContext
AfterKeyContext DictItemsContext::Key(std::string key) {
    return builder_.Key(std::move(key));
}

Builder& DictItemsContext::EndDict() {
    return builder_.EndDict();
}
//ArrayItemsContext
ArrayItemsContext ArrayItemsContext::Value(Node::Value value) {
    builder_.Value(std::move(value));
    return ArrayItemsContext(builder_);
}

ArrayItemsContext ArrayItemsContext::StartArray() {
    builder_.StartArray();
    return ArrayItemsContext(builder_);
}

DictItemsContext ArrayItemsContext::StartDict() {
    return builder_.StartDict();
}

Builder& ArrayItemsContext::EndArray() {
    return builder_.EndArray();
}

//AfterKeyContext
ArrayItemsContext AfterKeyContext::StartArray() {
    builder_.StartArray();
    return ArrayItemsContext(builder_);
}

DictItemsContext AfterKeyContext::Value(Node::Value value) {
    builder_.Value(std::move(value));
    return DictItemsContext(builder_);
}

DictItemsContext AfterKeyContext::StartDict() {
    return builder_.StartDict();
}

AfterKeyContext Builder::Key(std::string key) {
    if (last_key_.has_value()) {
        throw std::logic_error("last key without value");
    }
    if (nodes_stack.empty() || !nodes_stack.back()->IsDict()) {
        throw std::logic_error("nodes_stack is null");
    }
    last_key_ = std::move(key); //запоминаем ключ
    return AfterKeyContext(*this);
}

Builder& Builder::Value(Node::Value value) {
    StartNode(std::move(value), false);
    return *this;
} 

void Builder::StartNode(Node::Value value, bool in_stack) {
    Node node(std::move(value));
    if (nodes_stack.empty()) {
        if (!root_.IsNull()) {
            throw std::logic_error("root is not null");
        }
        root_ = std::move(node);
        if (in_stack) {
            nodes_stack.push_back(&root_);
        }
    } else if ((nodes_stack.back())->IsArray()) {
        Array& arr = std::get<Array>(nodes_stack.back()->GetValue());
        arr.push_back(std::move(node));
        if (in_stack) {
            nodes_stack.push_back(&arr.back());
        }
    } else if ((nodes_stack.back())->IsDict()) {
        if (last_key_.has_value()) {
            Dict& dict = std::get<Dict>(nodes_stack.back()->GetValue());
            dict[last_key_.value()] = std::move(node);
            if (in_stack) {
                nodes_stack.push_back(&dict[last_key_.value()]);
            }
            last_key_.reset();
        }  else {
            throw std::logic_error("value without key");
        }
    } else {
        throw std::logic_error("StartNode() error");
    }
}

ArrayItemsContext Builder::StartArray() {
    StartNode(Array{}, true);
    return ArrayItemsContext(*this);
}

DictItemsContext Builder::StartDict() { 
    StartNode(Dict{}, true);
    return DictItemsContext(*this);
}

Builder& Builder::EndDict() {
    if (nodes_stack.empty()) {
        throw std::logic_error("stack is empty");
    }
    if (!nodes_stack.back()->IsDict()) {
        throw std::logic_error("stack.back() isn't Dict()");
    }
    nodes_stack.pop_back();
    return *this;
    
}

Builder& Builder::EndArray() {
    if (nodes_stack.empty()) {
        throw std::logic_error("stack is empty");
    }
    if (!nodes_stack.back()->IsArray()) {
        throw std::logic_error("stack.back() isn't Array()");
    }
    nodes_stack.pop_back();
    return *this;
}

Node Builder::Build() {
    if (root_.IsNull()) {
        throw std::logic_error("root is null");
    }
    if (last_key_.has_value()) {
        throw std::logic_error("last_key_ isn't empty");
    }
    
    if (!nodes_stack.empty()) {
        throw std::logic_error("stack isn't empty");
    }
    return std::move(root_);
}


}