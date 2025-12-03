#include "interpret.hpp"

std::pair<Output, Type> Interpretter::interpret(std::unique_ptr<Expr> u)
{
    try
    {
        auto c = std::make_unique<CompileOutput<Output>>();
        auto ret = u->interpret(std::move(c));
        return std::pair<Output, Type>(ret->value, ret->type);
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
}