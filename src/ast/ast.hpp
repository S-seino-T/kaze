#pragma once
#include "../pch.hpp"
#include "../utils/common.hpp"
#include "../out/out.hpp"
#include "../compile/compile.hpp"

using Cout = std::unique_ptr<CompileOutput<Output>>;

class Expr
{
private:
public:
    virtual std::string pp() const = 0;
    virtual ~Expr() = default;
    virtual Cout interpret(Cout c) const = 0;
};

class Int : public Expr
{
private:
    long long value;

public:
    Int(long long v) : value(v) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Bool : public Expr
{
private:
    bool value;

public:
    Bool(bool v) : value(v) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Var : public Expr
{
private:
    std::string variable;
    bool defining;

public:
    std::string get_var() const { return variable; }
    Var(std::string v, bool b = false) : variable(v), defining(b) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

// class WildCard : public Expr
// {
// public:
//     WildCard() {}
//     std::string pp() const override;
//     Output interpret() const override;
// };

class Neg : public Expr
{
private:
    std::unique_ptr<Expr> value;

public:
    Neg(std::unique_ptr<Expr> v) : value(std::move(v)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Paren : public Expr
{
private:
    std::unique_ptr<Expr> value;

public:
    Paren(std::unique_ptr<Expr> v) : value(std::move(v)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Add : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Add(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Sub : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Sub(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Let : public Expr
{
private:
    std::unique_ptr<Expr> variable;
    std::unique_ptr<Expr> expr;
    std::unique_ptr<Expr> body;

public:
    Let(std::unique_ptr<Expr> v, std::unique_ptr<Expr> e, std::unique_ptr<Expr> b) : variable(std::move(v)), expr(std::move(e)), body(std::move(b)) {};
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Mul : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Mul(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Div : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Div(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Mod : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Mod(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Or : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Or(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class And : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    And(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Eq : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Eq(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Neq : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    Neq(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class LessThan : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    LessThan(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class LessEq : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    LessEq(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class GreaterThan : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    GreaterThan(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class GreaterEq : public Expr
{
private:
    std::unique_ptr<Expr> lvalue;
    std::unique_ptr<Expr> rvalue;

public:
    GreaterEq(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) : lvalue(std::move(l)), rvalue(std::move(r)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};

class Not : public Expr
{
private:
    std::unique_ptr<Expr> value;

public:
    Not(std::unique_ptr<Expr> v) : value(std::move(v)) {}
    std::string pp() const override;
    Cout interpret(Cout c) const override;
};