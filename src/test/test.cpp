#include "test.hpp"

void Tester::test_lex(const std::string &ex, const std::string &ac)
{
    try
    {
        std::vector<Token> ex_tokens = lex.tokenize(ex);
        std::string expected = "";

        for (size_t i = 0; i < ex_tokens.size(); ++i)
        {
            if (i > 0 && i <= ex_tokens.size())
                expected += ", ";
            expected += ex_tokens[i].to_str();
        }
        if (expected == ac)
        {
            std::cout << "Success!" << std::endl;
        }
        else
        {
            std::cout << "Failure..." << std::endl;
            std::cout << "Expected:" << std::endl;
            std::cout << ac << std::endl;
            std::cout << "But Actual:" << std::endl;
            std::cout << expected << std::endl;
        }
    }
    catch (const ProjectException &e)
    {
        std::cout << "Failure..." << std::endl;
        std::cerr << e.what() << '\n';
    }
}

void Tester::test_parse(const std::string &ex, const std::string &ac)
{
    // std::vector<Token> ex_tokens = lex.tokenize(ex);
    try
    {
        auto expr = parse.parse(lex.tokenize(ex));
        std::string expected = expr->pp();

        if (expected == ac)
        {
            std::cout << "Success!" << std::endl;
        }
        else
        {
            std::cout << "Failure..." << std::endl;
            std::cout << "Expected:" << std::endl;
            std::cout << ac << std::endl;
            std::cout << "But Actual:" << std::endl;
            std::cout << expected << std::endl;
        }
    }
    catch (const ProjectException &e)
    {
        std::cout << "Failure..." << std::endl;
        std::cerr << e.what() << '\n';
    }
}

void Tester::test_interpret(const std::string &ex, const long long &ac)
{
    try
    {
        auto output = ip.interpret(parse.parse(lex.tokenize(ex)));
        if (output.second == Type::Int && output.first.output == ac)
        {
            std::cout << "Success!" << std::endl;
        }
        else
        {
            std::cout << "Failure..." << std::endl;
            std::cout << "Expected:" << std::endl;
            std::cout << ac << std::endl;
            std::cout << "But Actual:" << std::endl;
            if (output.second == Type::Bool)
            {
                std::cout << std::boolalpha << static_cast<bool>(output.first.output) << std::noboolalpha << std::endl;
            }
            else
            {
                std::cout << output.first.output << std::endl;
            }
        }
    }
    catch (const ProjectException &e)
    {
        std::cout << "Failure..." << std::endl;
        std::cerr << e.what() << '\n';
    }
}

void Tester::test_interpret(const std::string &ex, const bool &ac)
{
    try
    {
        auto output = ip.interpret(parse.parse(lex.tokenize(ex)));
        if (output.second == Type::Bool && output.first.output == ac)
        {
            std::cout << "Success!" << std::endl;
        }
        else
        {
            std::cout << "Failure..." << std::endl;
            std::cout << "Expected:" << std::endl;
            std::cout << std::boolalpha << static_cast<bool>(ac) << std::noboolalpha << std::endl;
            std::cout << "But Actual:" << std::endl;
            if (output.second == Type::Int)
            {
                std::cout << output.first.output << std::endl;
            }
            else
            {
                std::cout << std::boolalpha << static_cast<bool>(output.first.output) << std::noboolalpha << std::endl;
            }
        }
    }
    catch (const ProjectException &e)
    {
        std::cout << "Failure..." << std::endl;
        std::cerr << e.what() << '\n';
    }
}

void Tester::test_error(const std::string &ex)
{
    long long expected;
    Type type;
    try
    {
        auto tried = ip.interpret(parse.parse(lex.tokenize(ex)));
        expected = tried.first.output;
        type = tried.second;
    }
    catch (const ProjectException &e)
    {
        std::cout << "Success!" << std::endl;
        std::cout << e.what() << std::endl;
        return;
    }
    std::cout << "Failure..." << std::endl;
    std::cout << "Expected to failure." << std::endl;
    std::cout << "But Actual:" << std::endl;
    if (type == Type::Bool)
    {
        std::cout << std::boolalpha << static_cast<bool>(expected) << std::noboolalpha << std::endl;
    }
    else
    {
        std::cout << expected << std::endl;
    }
}