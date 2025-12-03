#pragma once
#include "../pch.hpp"
#include "../utils/common.hpp"
#include "../type/type.hpp"

template <typename T>
class CompileOutput
{
private:
    std::unordered_map<std::string, std::pair<T, Type>> let_dict;

public:
    T value;
    std::string variable;
    Type type;
    std::pair<T, Type> search_let(std::string var) const
    {
        try
        {
            return let_dict.at(var);
        }
        catch (const std::out_of_range &e)
        {
            throw VariableException("`" + var + "` is not defined.");
        }
    }
    bool try_add_let_dict(std::string var, T value, Type t)
    {
        auto ret = let_dict.emplace(var, std::pair<T, Type>(value, t));
        return ret.second;
    }
};