#include "parse.hpp"

const Token &Parser::peek() const
{
    if (pos < tokens.size())
    {
        return tokens[pos];
    }
    else
    {
        static Token t("EOF", TokenType::END_OF_FILE);
        return t;
    }
}

const Token &Parser::get_next_token()
{
    if (pos < tokens.size())
    {
        return tokens[pos++];
    }
    else
    {
        static Token t("EOF", TokenType::END_OF_FILE);
        return t;
    }
}

void Parser::expect_token(const Token &token)
{
    if (peek().type != token.type)
    {
        throw ParseException("Expected " + token.to_str() + ", got " + peek().to_str());
    }
    get_next_token();
}

std::string Parser::make_tmp_var()
{
    std::string tmp_var = "__tmp_" + std::to_string(tmp_count) + "__";
    tmp_count++;
    return tmp_var;
}

std::unique_ptr<Expr> Parser::integer_literal()
{
    try
    {
        long long v = std::stoll(get_next_token().value);
        return std::make_unique<Int>(v);
    }
    catch (const std::out_of_range &e)
    {
        throw ParseException("Value out of range for 64-bit Int.");
    }
    catch (const std::exception &ee)
    {
        throw ParseException("Unexpected error in integer_literal.");
    }
}

std::unique_ptr<Expr> Parser::boolean_literal()
{
    std::string var = get_next_token().value;
    bool b;
    if (var == "true")
    {
        b = true;
    }
    else
    {
        b = false;
    }
    return std::make_unique<Bool>(b);
}

std::unique_ptr<Expr> Parser::literal()
{
    if (peek().type == TokenType::INT)
        return integer_literal();
    if (peek().type == TokenType::BOOL)
        return boolean_literal();
    throw ParseException("Unexpected token in literal: " + peek().to_str());
}

std::unique_ptr<Expr> Parser::identifier()
{
    std::string str = get_next_token().value;
    return std::make_unique<Var>(str);
}

std::unique_ptr<Expr> Parser::primary_expression()
{
    if (peek().type == TokenType::LPAREN)
    {
        return paren_expression();
    }
    else if (peek().type == TokenType::VARIABLE)
    {
        return identifier();
    }
    else
    {
        return literal();
    }
    throw ParseException("Unexpected token in primary_expression: " + peek().to_str());
}

std::unique_ptr<Expr> Parser::paren_expression()
{
    get_next_token();
    auto ex = expression();
    try
    {
        expect_token(Token(")", TokenType::RPAREN));
    }
    catch (const ParseException &e)
    {
        throw e;
    }

    return std::make_unique<Paren>(std::move(ex));
}

std::unique_ptr<Expr> Parser::call_access_expression()
{
    try
    {
        return primary_expression(); /* code */
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::unary_expression()
{
    try
    {
        if (peek().type == TokenType::MINUS)
        {
            get_next_token();
            auto ex = call_access_expression();
            return std::make_unique<Neg>(std::move(ex));
        }
        else if (peek().type == TokenType::NOT)
        {
            get_next_token();
            auto ex = unary_expression();
            return std::make_unique<Not>(std::move(ex));
        }
        else
        {
            return call_access_expression();
        }
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::multiplicative_expression()
{
    try
    {
        auto lexpr = unary_expression();
        while (peek().type == TokenType::MULTIPLE || peek().type == TokenType::DIVIDE || peek().type == TokenType::MODULO)
        {
            if (peek().type == TokenType::MULTIPLE)
            {
                get_next_token();
                auto rexpr = unary_expression();
                lexpr = std::make_unique<Mul>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::DIVIDE)
            {
                get_next_token();
                auto rexpr = unary_expression();
                lexpr = std::make_unique<Div>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::MODULO)
            {
                get_next_token();
                auto rexpr = unary_expression();
                lexpr = std::make_unique<Mod>(std::move(lexpr), std::move(rexpr));
            }
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::additive_expression()
{
    try
    {
        auto lexpr = multiplicative_expression();
        while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS)
        {
            if (peek().type == TokenType::PLUS)
            {
                get_next_token();
                auto rexpr = multiplicative_expression();
                lexpr = std::make_unique<Add>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::MINUS)
            {
                get_next_token();
                auto rexpr = multiplicative_expression();
                lexpr = std::make_unique<Sub>(std::move(lexpr), std::move(rexpr));
            }
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::comparison_expression()
{
    try
    {
        auto lexpr = additive_expression();
        while (peek().type == TokenType::LESSTHAN || peek().type == TokenType::LESSEQ || peek().type == TokenType::GREATERTHAN || peek().type == TokenType::GREATEREQ)
        {
            if (peek().type == TokenType::LESSTHAN)
            {
                get_next_token();
                auto rexpr = additive_expression();
                lexpr = std::make_unique<LessThan>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::LESSEQ)
            {
                get_next_token();
                auto rexpr = additive_expression();
                lexpr = std::make_unique<LessEq>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::GREATERTHAN)
            {
                get_next_token();
                auto rexpr = additive_expression();
                lexpr = std::make_unique<GreaterThan>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::GREATEREQ)
            {
                get_next_token();
                auto rexpr = additive_expression();
                lexpr = std::make_unique<GreaterEq>(std::move(lexpr), std::move(rexpr));
            }
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::equality_expression()
{
    try
    {
        auto lexpr = comparison_expression();
        while (peek().type == TokenType::EQEQ || peek().type == TokenType::NEQ)
        {
            if (peek().type == TokenType::EQEQ)
            {
                get_next_token();
                auto rexpr = comparison_expression();
                lexpr = std::make_unique<Eq>(std::move(lexpr), std::move(rexpr));
            }
            else if (peek().type == TokenType::NEQ)
            {
                get_next_token();
                auto rexpr = comparison_expression();
                lexpr = std::make_unique<Neq>(std::move(lexpr), std::move(rexpr));
            }
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::logical_and_expression()
{
    try
    {
        auto lexpr = equality_expression();
        while (peek().type == TokenType::AND)
        {
            get_next_token();
            auto rexpr = equality_expression();
            lexpr = std::make_unique<And>(std::move(lexpr), std::move(rexpr));
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::logical_or_expression()
{
    try
    {
        auto lexpr = logical_and_expression();
        while (peek().type == TokenType::OR)
        {
            get_next_token();
            auto rexpr = logical_and_expression();
            lexpr = std::make_unique<Or>(std::move(lexpr), std::move(rexpr));
        }
        return lexpr;
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::expression()
{
    try
    {
        return logical_or_expression();
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::let_block()
{
    if (peek().type == TokenType::VARIABLE)
    {
        std::string str = get_next_token().value;
        return std::make_unique<Var>(str, true);
    }
    else
    {
        throw ParseException("Unexpected token in let_block: " + peek().to_str());
    }
}

std::unique_ptr<Expr> Parser::variable_declaration()
{
    try
    {
        get_next_token();
        auto var = let_block();
        expect_token(Token("=", TokenType::EQUAL));
        auto ret = expression();
        expect_token(Token(";", TokenType::SEMI));
        auto body = statement();
        return std::make_unique<Let>(std::move(var), std::move(ret), std::move(body));
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::expression_statement()
{
    try
    {
        auto ret = expression();
        expect_token(Token(";", TokenType::SEMI));
        return ret;
    }
    catch (const ProjectException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::statement()
{
    try
    {
        if (peek().type == TokenType::LET)
        {
            return variable_declaration();
        }
        else
        {
            return expression_statement();
        }
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::program()
{
    try
    {
        return statement();
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}

std::unique_ptr<Expr> Parser::parse(const std::vector<Token> &t)
{
    this->tokens = t;
    this->pos = 0;

    try
    {
        return program();
    }
    catch (const ParseException &e)
    {
        throw e;
    }
}