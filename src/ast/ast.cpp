#include "ast.hpp"
using Cout = std::unique_ptr<CompileOutput<Output>>;
// pp
std::string Int::pp() const
{
    return std::to_string(value);
}

std::string Bool::pp() const
{
    if (this->value)
    {
        return "true";
    }
    else
    {
        return "false";
    }
}

std::string Var::pp() const
{
    return variable;
}

// std::string WildCard::pp() const
// {
//     return "WILDCARD";
// }

std::string Neg::pp() const
{
    return "(NEG " + value->pp() + ")";
}

std::string Paren::pp() const
{
    return "(PAREN " + value->pp() + ")";
}

std::string Add::pp() const
{
    return "(ADD " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Sub::pp() const
{
    return "(SUB " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Mul::pp() const
{
    return "(MUL " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Div::pp() const
{
    return "(DIV " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Mod::pp() const
{
    return "(MOD " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Let::pp() const
{
    return "(LET [" + variable->pp() + ", " + expr->pp() + "] " + body->pp() + ")";
}

std::string Or::pp() const
{
    return "(OR " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string And::pp() const
{
    return "(AND " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Eq::pp() const
{
    return "(EQ " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Neq::pp() const
{
    return "(NEQ " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string LessThan::pp() const
{
    return "(LESSTHAN " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string LessEq::pp() const
{
    return "(LESSEQ " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string GreaterThan::pp() const
{
    return "(GREATERTHAN " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string GreaterEq::pp() const
{
    return "(GREATEREQ " + lvalue->pp() + " " + rvalue->pp() + ")";
}

std::string Not::pp() const
{
    return "(NOT " + value->pp() + ")";
}
// interpret
Cout Int::interpret(Cout c) const
{
    c->value = Output(this->value);
    c->type = Type::Int;
    return c;
}

Cout Bool::interpret(Cout c) const
{
    c->value = Output(this->value);
    c->type = Type::Bool;
    return c;
}

Cout Var::interpret(Cout c) const
{
    std::pair<Output, Type> ret;
    if (defining)
    {
        c->variable = variable;
        c->value = ret.first;
        return c;
    }
    try
    {
        ret = c->search_let(variable);
        c->value = ret.first;
        c->type = ret.second;
        return c;
    }
    catch (const VariableException &e)
    {
        throw InterpretException(e.what());
    }
}

Cout Neg::interpret(Cout c) const
{
    try
    {
        auto ret = value->interpret(std::move(c));
        if (ret->type != Type::Int)
        {
            throw InterpretException("Type error in Neg.");
        }
        ret->value = -ret->value;
        return ret;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Not::interpret(Cout c) const
{
    try
    {
        auto ret = value->interpret(std::move(c));
        if (ret->type != Type::Bool)
        {
            throw InterpretException("Type error in Neg.");
        }
        ret->value = !ret->value;
        return ret;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Paren::interpret(Cout c) const
{
    try
    {
        return value->interpret(std::move(c));
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
}

Cout Add::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in Add.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in Add.");
        }
        r->value = r->value + lv;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Sub::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in Sub.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in Sub.");
        }
        r->value = lv - r->value;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Mul::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in Mul.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in Mul.");
        }
        r->value = lv * r->value;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Div::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in Div.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in Div.");
        }
        r->value = lv / r->value;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Mod::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in Mod.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in Mod.");
        }
        // r->value = lv - r->value;
        r->value = lv.___mod___(r->value);
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Or::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Bool)
        {
            throw InterpretException("Type error in Or.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Bool)
        {
            throw InterpretException("Type error in Or.");
        }
        r->value = lv.___or___(r->value);
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout And::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Bool)
        {
            throw InterpretException("Type error in And.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Bool)
        {
            throw InterpretException("Type error in And.");
        }
        r->value = lv.___and___(r->value);
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Eq::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        auto ltype = l->type;
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != ltype)
        {
            throw InterpretException("Type error in Eq.");
        }
        r->value = lv == r->value;
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Neq::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        auto ltype = l->type;
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != ltype)
        {
            throw InterpretException("Type error in Neq.");
        }
        r->value = lv != r->value;
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout LessThan::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in LessThan.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in LessThan.");
        }
        r->value = static_cast<bool>(lv < r->value);
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout LessEq::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in LessEq.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in LessEq.");
        }
        r->value = static_cast<bool>(lv <= r->value);
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout GreaterThan::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in GreaterThan.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in GreaterThan.");
        }
        r->value = static_cast<bool>(lv > r->value);
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout GreaterEq::interpret(Cout c) const
{
    try
    {
        auto l = lvalue->interpret(std::move(c));
        if (l->type != Type::Int)
        {
            throw InterpretException("Type error in GreaterEq.");
        }
        Output lv = l->value;
        auto r = rvalue->interpret(std::move(l));
        if (r->type != Type::Int)
        {
            throw InterpretException("Type error in GreaterEq.");
        }
        r->value = static_cast<bool>(lv >= r->value);
        r->type = Type::Bool;
        return r;
    }
    catch (const InterpretException &ie)
    {
        throw ie;
    }
    catch (const std::exception &ee)
    {
        throw InterpretException("Unexpected error in interpret.");
    }
}

Cout Let::interpret(Cout c) const
{
    auto var_conf = variable->interpret(std::move(c));
    std::string var = var_conf->variable;
    try
    {
        auto ret = expr->interpret(std::move(var_conf));
        if (!ret->try_add_let_dict(var, ret->value, ret->type))
        {
            throw VariableException("`" + var + "` is immutable.");
        }
        ret = body->interpret(std::move(ret));
        return ret;
    }
    catch (const VariableException &e)
    {
        throw InterpretException(e.what());
    }
    catch (const InterpretException &e)
    {
        throw e;
    }
}