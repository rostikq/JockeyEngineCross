//
// Created by rostikq on 8/21/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#ifndef JOCKEYENGINECROSS_SERIALISATION_H
#define JOCKEYENGINECROSS_SERIALISATION_H
#include <string>
#include <vector>

#include "Vector.h"


enum class VariableType {
    DOUBLE,
    INTEGER,
    STRING,
    VECTOR3,
    VECTOR2,
    BOOL,
};

class ISerializable {
public:
    virtual const std::string GetClassName() = 0;

    virtual const void PrintData() = 0;
};

struct SerializeVariable {
    VariableType type;
    std::string name;
    void* value;

    SerializeVariable() = default;

    SerializeVariable(VariableType type, std::string name, void* value) : type(type), name(name), value(value) {};
};


#define REGISTER_CLASS(name) public: \
static constexpr std::string ClassName = #name; \
virtual const std::string GetClassName() override  { return ClassName; }   \                                                         \
private:

#define BEGIN_DATADESC() \
    private: \
    std::vector<SerializeVariable> m_dataDesc{

#define REGISTER_VARIABLE(variable, name, type) SerializeVariable(type, #name, variable),

#define END_DATADESC() }; \
    public: \
    std::vector<SerializeVariable>& GetDataDesc(){ return m_dataDesc; } \
    void PrintData() { \
    std::printf("--%s data--\n", GetClassName().c_str()); \
    PrintObjectData(m_dataDesc); } \
    private: \


inline void PrintObjectData(const std::vector<SerializeVariable>& dataDesc) {
    if (dataDesc.empty()) return;
    std::printf("|- %llu Data members\n", dataDesc.size());
    for (auto& var : dataDesc) {
        std::string value{};
        std::string type{};
        switch (var.type) {
                case VariableType::DOUBLE: {
                type = "Double";
                value = std::to_string(*static_cast<double*>(var.value));
                }
                break;
                case VariableType::INTEGER: {
                    type = "Integer";
                    value = std::to_string(*static_cast<int*>(var.value));
                }
                break;
                case VariableType::STRING: {
                    type = "String";
                    value = *static_cast<std::string*>(var.value);
                }
                break;
                case VariableType::VECTOR3: {
                    type = "Vector3";
                    Vector3 vec = *static_cast<Vector3*>(var.value);
                    value = std::to_string(vec.x) + ", " + std::to_string(vec.y) + ", " + std::to_string(vec.z);
                }
                break;
                case VariableType::VECTOR2: {
                    type = "Vector2";
                    Vector2 vec = *static_cast<Vector2*>(var.value);
                    value = std::to_string(vec.x) + ", " + std::to_string(vec.y);
                }
                break;
            case VariableType::BOOL: {
                type = "Boolean";
                value = (*static_cast<bool*>(var.value)) ? "true" : "false";
            }
                break;
        }
        std::printf("|-%s %s: %s\n", type.c_str(), var.name.c_str(), value.c_str());
    }
}

#endif //JOCKEYENGINECROSS_SERIALISATION_H