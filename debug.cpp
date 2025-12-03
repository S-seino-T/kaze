#include "pch.hpp"
#include "test/test.hpp"

int main()
{
    Tester t;

    // Test 1 Lexer
    std::cout << std::endl;
    std::cout << "## Lex Test." << std::endl;
    t.test_lex("2;", "INT(2), ;");
    t.test_lex("-1", "-, INT(1)");
    t.test_lex("1+2", "INT(1), +, INT(2)");
    t.test_lex("1+2+3+4+5", "INT(1), +, INT(2), +, INT(3), +, INT(4), +, INT(5)");
    t.test_lex("1+(2+3)", "INT(1), +, (, INT(2), +, INT(3), )");
    t.test_lex("- - 1", "-, -, INT(1)");
    t.test_lex("my_var", "VAR(my_var)");
    t.test_lex("-(x+1)", "-, (, VAR(x), +, INT(1), )");
    t.test_lex("_ + 1", "WILDCARD, +, INT(1)");
    t.test_lex("1 * 1", "INT(1), *, INT(1)");
    t.test_lex("2 / 1", "INT(2), /, INT(1)");
    t.test_lex("3 % 2", "INT(3), %, INT(2)");
    t.test_lex("let x = 3;", "LET, VAR(x), =, INT(3), ;");
    t.test_lex("true;", "BOOL(true), ;");
    t.test_lex("func(false);", "VAR(func), (, BOOL(false), ), ;");
    t.test_lex("1 < 3", "INT(1), <, INT(3)");
    t.test_lex("if x == 1", "VAR(if), VAR(x), ==, INT(1)");
    t.test_lex("true <= false", "BOOL(true), <=, BOOL(false)");

    // Test 2 Parser
    std::cout
        << std::endl;
    std::cout << "## Parse Test." << std::endl;
    t.test_parse("1;", "1");
    t.test_parse("-1;", "(NEG 1)");
    t.test_parse("-23;", "(NEG 23)");
    t.test_parse("-(-(-1));", "(NEG (PAREN (NEG (PAREN (NEG 1)))))");
    t.test_parse("9223372036854775807;", "9223372036854775807");
    t.test_parse("-9223372036854775807;", "(NEG 9223372036854775807)");
    t.test_parse("1+2+3+4+5;", "(ADD (ADD (ADD (ADD 1 2) 3) 4) 5)");
    t.test_parse("-1+2-3+4-5;", "(SUB (ADD (SUB (ADD (NEG 1) 2) 3) 4) 5)");
    t.test_parse("1+(2+3);", "(ADD 1 (PAREN (ADD 2 3)))");
    t.test_parse("let x = 3; x + 3;", "(LET [x, 3] (ADD x 3))");
    t.test_parse("let a = 1; let b = a + 1; a + b + 1;", "(LET [a, 1] (LET [b, (ADD a 1)] (ADD (ADD a b) 1)))");
    t.test_parse("let x = true; x;", "(LET [x, true] x)");
    t.test_parse("true && false;", "(AND true false)");
    t.test_parse("true || false;", "(OR true false)");
    t.test_parse("true && false || true;", "(OR (AND true false) true)");
    t.test_parse("true && false && true;", "(AND (AND true false) true)");
    t.test_parse("true || false && true;", "(OR true (AND false true))");
    t.test_parse("true && false || true && false || true && false;", "(OR (OR (AND true false) (AND true false)) (AND true false))");
    t.test_parse("true || false && true || true && false;", "(OR (OR true (AND false true)) (AND true false))");
    t.test_parse("true && false || true && false || true && false || true;", "(OR (OR (OR (AND true false) (AND true false)) (AND true false)) true)");
    t.test_parse("true && false || true && false || true && false || true && false || true;", "(OR (OR (OR (OR (AND true false) (AND true false)) (AND true false)) (AND true false)) true)");
    t.test_parse("3 == 3;", "(EQ 3 3)");
    t.test_parse("3 != 3;", "(NEQ 3 3)");
    t.test_parse("3 < 3;", "(LESSTHAN 3 3)");
    t.test_parse("3 <= 3;", "(LESSEQ 3 3)");
    t.test_parse("3 > 3;", "(GREATERTHAN 3 3)");
    t.test_parse("3 >= 3;", "(GREATEREQ 3 3)");
    t.test_parse("true == true;", "(EQ true true)");
    t.test_parse("true != true;", "(NEQ true true)");
    t.test_parse("!true;", "(NOT true)");
    t.test_parse("!false;", "(NOT false)");
    t.test_parse("!true && false;", "(AND (NOT true) false)");
    t.test_parse("!false && true;", "(AND (NOT false) true)");
    t.test_parse("!true || false;", "(OR (NOT true) false)");
    t.test_parse("!false || true;", "(OR (NOT false) true)");
    t.test_parse("!true && false || true;", "(OR (AND (NOT true) false) true)");
    t.test_parse("!false && true || !true && false;", "(OR (AND (NOT false) true) (AND (NOT true) false))");
    t.test_parse("!true && false || true && !false || !true && false;", "(OR (OR (AND (NOT true) false) (AND true (NOT false))) (AND (NOT true) false))");
    t.test_parse("let x = 3; x + 3 > 5;", "(LET [x, 3] (GREATERTHAN (ADD x 3) 5))");
    // Test 3 Interpretter
    std::cout
        << std::endl;
    std::cout << "## Interpret Test." << std::endl;
    t.test_interpret("2;", 2ll);
    t.test_interpret("-(2);", -2ll);
    t.test_interpret("-(-(-(-42)));", 42ll);
    t.test_interpret("-9223372036854775807;", -9223372036854775807ll);
    t.test_interpret("1+2+3+4+5;", 15ll);
    t.test_interpret("(1+2)-3;", 0ll);
    t.test_interpret("-1+2-3+4-5;", -3ll);
    t.test_interpret("-9223372036854775807-1;", -9223372036854775807ll - 1ll);
    t.test_interpret("1+(2+3);", 6ll);
    t.test_interpret("3*2+4;", 10ll);
    t.test_interpret("3*(2+4);", 18ll);
    t.test_interpret("3/2;", 1ll);
    t.test_interpret("5%3;", 2ll);
    t.test_interpret("let x = 3; x + 3;", 6ll);
    t.test_interpret("let a = 1; let b = a + 1; a + b + 1;", 4ll);
    t.test_interpret("let a = 1; let b = a + 1; a + b * 2;", 5ll);
    // std::cout << "## Bool Test." << std::endl;
    t.test_interpret("let x = true; x;", true);
    t.test_interpret("let x = false; x;", false);
    t.test_interpret("!true && false || true && !false || !true && false;", true);
    t.test_interpret("!false && true || !true && false;", true);
    t.test_interpret("!true && false || true && !false || !true && false;", true);
    t.test_interpret("!false && true || !true && false;", true);
    t.test_interpret("!(3>2);", false);
    t.test_interpret("!(3<2);", true);
    t.test_interpret("!(3>=2);", false);
    t.test_interpret("!(3<=2);", true);
    t.test_interpret("!(3==2);", true);
    t.test_interpret("!(3!=2);", false);
    t.test_interpret("!(3==3);", false);
    t.test_interpret("!(3!=3);", true);
    t.test_interpret("!(3<3);", true);
    t.test_interpret("3>2&&3<4;", true);
    t.test_interpret("3>2&&3>4;", false);
    t.test_interpret("3<2&&3>4;", false);
    t.test_interpret("3<2&&3<4;", false);
    t.test_interpret("3==3&&3!=3;", false);
    t.test_interpret("3==3&&3==3;", true);
    t.test_interpret("3!=3&&3!=3;", false);
    t.test_interpret("3!=3&&3==3;", false);
    t.test_interpret("3==3&&3<3;", false);
    t.test_interpret("3>2||3<4;", true);
    t.test_interpret("3>2||3>4;", true);
    t.test_interpret("3<2||3>4;", false);
    t.test_interpret("3<2||3<4;", true);
    t.test_interpret("3==3||3!=3;", true);
    t.test_interpret("3==3||3==3;", true);
    t.test_interpret("3!=3||3!=3;", false);
    t.test_interpret("3!=3||3==3;", true);
    t.test_interpret("3==3||3<3;", true);
    t.test_interpret("true||false||false;", true);
    t.test_interpret("false||true||false;", true);
    t.test_interpret("true && true || false && false;", true);
    t.test_interpret("let x = true; x || false;", true);
    t.test_interpret("let x = false; x && true;", false);
    t.test_interpret("let x = 3; x + 3 > 5;", true);
    t.test_interpret("let x = 3; x + 3 > 5 || false;", true);
    // Test Error case
    std::cout
        << std::endl;
    std::cout << "## Error Test." << std::endl;
    t.test_error("2 @ 3;");
    t.test_error("- - - 3;");
    t.test_error("--3;");
    // t.test_error("1+-2;");
    t.test_error("9223372036854775808;");
    t.test_error("9223372036854775807 + 1;");
    t.test_error("-9223372036854775807 - 2;");
    t.test_error("let a = 1;");
    t.test_error("1 + true;");
    t.test_error("let x = true; x + 3 > 5;");
    t.test_error("true == 1;");
    t.test_error("true != 1;");
    t.test_error("1 && false;");
    t.test_error("1 || false;");
    t.test_error("1 < true;");
    t.test_error("1 > true;");
    t.test_error("1 <= true;");
    t.test_error("1 >= true;");
    t.test_error("1 == true;");
    t.test_error("1 != true;");
    t.test_error("1 < false;");
    t.test_error("1 > false;");

    // t.test_error("1+(2+3);");
    // t.test_error("-(-(-9223372036854775807))");
    return 0;
}