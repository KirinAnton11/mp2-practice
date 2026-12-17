#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <utility>
#include <stdexcept>

using namespace std;

TEST(TPostfixExpression, can_create_from_simple_expression)
{
    ASSERT_NO_THROW(TPostfixExpression e("A+B"));
}

TEST(TPostfixExpression, converts_single_operand)
{
    TPostfixExpression e("A");
    ASSERT_EQ("A", e.GetPostfix());
}

TEST(TPostfixExpression, converts_addition)
{
    TPostfixExpression e("A+B");
    ASSERT_EQ("AB+", e.GetPostfix());
}

TEST(TPostfixExpression, converts_multiplication_priority_over_addition)
{
    TPostfixExpression e("A+B*C");
    ASSERT_EQ("ABC*+", e.GetPostfix());
}

TEST(TPostfixExpression, converts_multiplication_before_addition)
{
    TPostfixExpression e("A*B+C");
    ASSERT_EQ("AB*C+", e.GetPostfix());
}

TEST(TPostfixExpression, respects_left_associativity)
{
    TPostfixExpression e("A-B-C");
    ASSERT_EQ("AB-C-", e.GetPostfix());
}

TEST(TPostfixExpression, respects_parentheses)
{
    TPostfixExpression e("(A+B)*C");
    ASSERT_EQ("AB+C*", e.GetPostfix());
}

TEST(TPostfixExpression, respects_nested_parentheses)
{
    TPostfixExpression e("((A+B))");
    ASSERT_EQ("AB+", e.GetPostfix());
}

TEST(TPostfixExpression, ignores_spaces)
{
    TPostfixExpression e("  A +  B  ");
    ASSERT_EQ("AB+", e.GetPostfix());
}

TEST(TPostfixExpression, empty_expression_produces_empty_postfix)
{
    TPostfixExpression e("");
    ASSERT_EQ("", e.GetPostfix());
}

TEST(TPostfixExpression, whitespace_only_expression_produces_empty_postfix)
{
    TPostfixExpression e("   ");
    ASSERT_EQ("", e.GetPostfix());
}

TEST(TPostfixExpression, copied_expression_has_same_postfix)
{
    TPostfixExpression e1("(A+B)*C");
    TPostfixExpression e2(e1);
    ASSERT_EQ(e1.GetPostfix(), e2.GetPostfix());
}

TEST(TPostfixExpression, throws_on_extra_closing_bracket)
{
    ASSERT_THROW(TPostfixExpression e("A+B)"), runtime_error);
}

TEST(TPostfixExpression, throws_on_missing_closing_bracket)
{
    ASSERT_THROW(TPostfixExpression e("A+(B"), runtime_error);
}

TEST(TPostfixExpression, throws_on_only_opening_bracket)
{
    ASSERT_THROW(TPostfixExpression e("("), runtime_error);
}

TEST(TPostfixExpression, throws_on_only_closing_bracket)
{
    ASSERT_THROW(TPostfixExpression e(")"), runtime_error);
}

TEST(TPostfixExpression, throws_on_lowercase_letter)
{
    ASSERT_THROW(TPostfixExpression e("a+b"), runtime_error);
}

TEST(TPostfixExpression, throws_on_digit)
{
    ASSERT_THROW(TPostfixExpression e("A+1"), runtime_error);
}

TEST(TPostfixExpression, throws_on_special_character)
{
    ASSERT_THROW(TPostfixExpression e("A$B"), runtime_error);
}

TEST(TPostfixExpression, calculate_addition)
{
    TPostfixExpression e("A+B");
    vector<pair<char, double>> ops = { {'A', 2.0}, {'B', 3.0} };
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_subtraction)
{
    TPostfixExpression e("A-B");
    vector<pair<char, double>> ops = { {'A', 2.0}, {'B', 3.0} };
    ASSERT_DOUBLE_EQ(-1.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_multiplication)
{
    TPostfixExpression e("A*B");
    vector<pair<char, double>> ops = { {'A', 2.0}, {'B', 3.0} };
    ASSERT_DOUBLE_EQ(6.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_division)
{
    TPostfixExpression e("A/B");
    vector<pair<char, double>> ops = { {'A', 6.0}, {'B', 3.0} };
    ASSERT_DOUBLE_EQ(2.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_single_operand)
{
    TPostfixExpression e("A");
    vector<pair<char, double>> ops = { {'A', 42.0} };
    ASSERT_DOUBLE_EQ(42.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_respects_priority)
{
    TPostfixExpression e("A+B*C");
    vector<pair<char, double>> ops = { {'A', 1.0}, {'B', 2.0}, {'C', 3.0} };
    ASSERT_DOUBLE_EQ(7.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_respects_parentheses)
{
    TPostfixExpression e("(A+B)*C");
    vector<pair<char, double>> ops = { {'A', 1.0}, {'B', 2.0}, {'C', 3.0} };
    ASSERT_DOUBLE_EQ(9.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_throws_on_empty_expression)
{
    TPostfixExpression e("");
    vector<pair<char, double>> ops;
    ASSERT_THROW(e.Calculate(ops), runtime_error);
}

TEST(TPostfixExpression, calculate_throws_on_division_by_zero)
{
    TPostfixExpression e("A/B");
    vector<pair<char, double>> ops = { {'A', 1.0}, {'B', 0.0} };
    ASSERT_THROW(e.Calculate(ops), runtime_error);
}

TEST(TPostfixExpression, calculate_throws_when_too_few_operands)
{
    TPostfixExpression e("A+");
    vector<pair<char, double>> ops = { {'A', 1.0} };
    ASSERT_THROW(e.Calculate(ops), runtime_error);
}

TEST(TPostfixExpression, calculate_throws_when_extra_numbers_left_in_stack)
{
    TPostfixExpression e("AB");
    vector<pair<char, double>> ops = { {'A', 1.0}, {'B', 2.0} };
    ASSERT_THROW(e.Calculate(ops), runtime_error);
}

TEST(TPostfixExpression, converts_complex_expression_1)
{
    TPostfixExpression e("A+(B-C)*D-F/(G+H)");
    ASSERT_EQ("ABC-D*+FGH+/-", e.GetPostfix());
}

TEST(TPostfixExpression, converts_complex_expression_2)
{
    TPostfixExpression e("A+(B-C)*D-F/(G+H)*A");
    ASSERT_EQ("ABC-D*+FGH+/A*-", e.GetPostfix());
}

TEST(TPostfixExpression, calculate_complex_expression_1)
{
    TPostfixExpression e("A+(B-C)*D-F/(G+H)");
    vector<pair<char, double>> ops = {
        {'A', 10.0}, {'B', 8.0}, {'C', 3.0}, {'D', 2.0},
        {'F', 12.0}, {'G', 1.0}, {'H', 3.0}
    };
    ASSERT_DOUBLE_EQ(17.0, e.Calculate(ops));
}

TEST(TPostfixExpression, calculate_complex_expression_2)
{
    TPostfixExpression e("A+(B-C)*D-F/(G+H)*A");
    vector<pair<char, double>> ops = {
        {'A', 10.0}, {'B', 8.0}, {'C', 3.0}, {'D', 2.0},
        {'F', 12.0}, {'G', 1.0}, {'H', 3.0}
    };
    ASSERT_DOUBLE_EQ(-10.0, e.Calculate(ops));
}