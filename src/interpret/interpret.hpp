#pragma once
#include "../pch.hpp"
#include "../utils/common.hpp"
#include "../ast/ast.hpp"
#include "../out/out.hpp"
#include "../type/type.hpp"

class Interpretter
{
private:
public:
    Interpretter() {}
    std::pair<Output, Type> interpret(std::unique_ptr<Expr>);
};