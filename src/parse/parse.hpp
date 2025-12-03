#pragma once
#include "../pch.hpp"
#include "../lex/lex.hpp"
#include "../token/token.hpp"
#include "../ast/ast.hpp"
#include "../utils/common.hpp"

class Parser
{
private:
    size_t pos = 0;
    size_t tmp_count = 0;
    std::vector<Token> tokens;

    const Token &peek() const;
    const Token &get_next_token();
    void expect_token(const Token &);
    std::string make_tmp_var();

    std::unique_ptr<Expr> integer_literal();
    std::unique_ptr<Expr> boolean_literal();

    std::unique_ptr<Expr> literal();
    std::unique_ptr<Expr> identifier();

    std::unique_ptr<Expr> primary_expression();
    std::unique_ptr<Expr> paren_expression();

    std::unique_ptr<Expr> call_access_expression();

    std::unique_ptr<Expr> unary_expression();
    std::unique_ptr<Expr> multiplicative_expression();
    std::unique_ptr<Expr> additive_expression();
    std::unique_ptr<Expr> comparison_expression();
    std::unique_ptr<Expr> equality_expression();
    std::unique_ptr<Expr> logical_and_expression();
    std::unique_ptr<Expr> logical_or_expression();

    std::unique_ptr<Expr> expression();
    std::unique_ptr<Expr> let_block();

    std::unique_ptr<Expr> variable_declaration();
    std::unique_ptr<Expr> expression_statement();

    std::unique_ptr<Expr> statement();

    std::unique_ptr<Expr> program();

public:
    Parser() {}
    std::unique_ptr<Expr> parse(const std::vector<Token> &);
};