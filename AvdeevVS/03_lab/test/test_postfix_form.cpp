#include "postfix_form.h"

#include <gtest/gtest.h>

string PostfixToString(const vector<const Token*>& pf) {
  string result;
  for (int i = 0; i < pf.size();i++) {
    result += pf[i]->GetText();
  }
  return result;
}


TEST(ArExpression, can_create_expression_with_positive_string)
{
    string s = "A+B-C";
    ASSERT_NO_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_negative_front_or_back)
{
    string s = "+A+";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_unfinished_parentheses_sequence)
{
    string s = "(A+B))";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_incorrect_parentheses_sequence)
{
    string s = "(a+(b)";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_missing_operator_between_brackets)
{
    string s = "(a+b)(c+d)";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_operation_before_bracket)
{
    string s = "(A+B/)";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_several_operations_in_a_row)
{
    string s = "A+-B";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_when_create_expression_with_unknown_charecters)
{
    string s = "A~B";
    ASSERT_ANY_THROW(ArExpression ae(s));
}

TEST(ArExpression, can_create_expression_with_two_letters_in_a_row)
{
    string s = "AC+B";
    ASSERT_NO_THROW(ArExpression ae(s));
}

TEST(ArExpression, throws_on_unknown_character) {
  ASSERT_ANY_THROW(ArExpression ae("var_A @ sum_1"));
}

TEST(ArExpression, throws_on_invalid_constant_with_two_dots) {
  ASSERT_ANY_THROW(ArExpression ae("3.14.15 + var_1"));
}

TEST(ArExpression, throws_on_invalid_identifier_with_dot) {
  ASSERT_ANY_THROW(ArExpression ae("var.1 + 2"));
}

TEST(ArExpression, throws_on_number_with_letter_inside) {
  ASSERT_ANY_THROW(ArExpression ae("3x + _alpha_2"));
}

TEST(ArExpression, throws_on_identifier_starting_with_digit) {
  ASSERT_ANY_THROW(ArExpression ae("1var + _sum_2"));
}

TEST(ArExpression, can_tokenize_complex_identifiers) {
  ArExpression ae("sum_1 + var_2_alpha + _tmp_x1");
  ASSERT_NO_THROW(ae.GetPostfix());
}

TEST(ArExpression, can_tokenize_floating_point_constants) {
  ArExpression ae("3.14 + 2.0 * val_1");
  ASSERT_NO_THROW(ae.GetPostfix());
}

TEST(ArExpression, throws_on_empty_string) {
  ASSERT_ANY_THROW(ArExpression ae(""));
}

TEST(ArExpression, throws_on_front_operation) {
  ASSERT_ANY_THROW(ArExpression ae("+var_1+_A2"));
}

TEST(ArExpression, throws_on_back_operation) {
  ASSERT_ANY_THROW(ArExpression ae("var_x+_B3*"));
}

TEST(ArExpression, throws_on_unbalanced_brackets) {
  ASSERT_ANY_THROW(ArExpression ae("(var_A+sum_1"));
}

TEST(ArExpression, throws_on_empty_brackets) {
  ASSERT_ANY_THROW(ArExpression ae("()"));
}

TEST(ArExpression, throws_on_two_constants_in_a_row) {
  ASSERT_ANY_THROW(ArExpression ae("3.14 2.5"));
}

TEST(ArExpression, throws_on_operand_before_open_bracket) {
  ASSERT_ANY_THROW(ArExpression ae("var_1(_A2+B3)"));
}

TEST(ArExpression, throws_on_operand_after_close_bracket) {
  ASSERT_ANY_THROW(ArExpression ae("(var_A+sum_1)_B3"));
}

TEST(ArExpression, throws_on_two_operations_in_a_row) {
  ASSERT_ANY_THROW(ArExpression ae("var_1 + * _A2"));
}

TEST(ArExpression, throws_on_binary_operation_after_open_bracket) {
  ASSERT_ANY_THROW(ArExpression ae("( * var_1)"));
}

TEST(ArExpression, simple_postfix_form_is_correect) {
  ArExpression ae("var_A+_sum_1-varB2");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "var_A_sum_1+varB2-");
}

TEST(ArExpression, unary_minus_postfix_form_is_correect) {
  ArExpression ae("-var_x1");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "var_x1-");
}

TEST(ArExpression, postfix_form_with_brackets_is_correect) {
  ArExpression ae("(var_1+_A2)*sum_B/alpha_3");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "var_1_A2+sum_B*alpha_3/");
}

TEST(ArExpression, postfix_form_with_constants_is_correect) {
  ArExpression ae("var_1 - _B2 * (var_A - const_C) / 2.5");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "var_1_B2var_Aconst_C-*2.5/-");
}

TEST(ArExpression, hard_postfix_with_unary_minus_is_correect) {
  ArExpression ae("-var_1+_A2/(sum_B-val_C)*alpha_3+I4*(-_E5-R6)");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "var_1-_A2sum_Bval_C-/alpha_3*+I4_E5-R6-*+");
}

TEST(ArExpression, constant_hard_postfix_is_correct) {
  ArExpression ae("2.5 + 3.5 * 2");
  ASSERT_EQ(PostfixToString(ae.GetPostfix()), "2.53.52*+");
}

TEST(ArExpression, can_print_postfix) {
  ArExpression ae("var_1+_A2/(sum_B-const_C)");
  ASSERT_NO_THROW(ae.PrintPostfix());
}

TEST(ArExpression, can_get_postfix_form)
{
    string s = "A+B-C";
    ArExpression ae(s);
    ASSERT_NO_THROW(ae.GetPostfix());
}

TEST(ArExpression, postfix_form1_is_correct)
{
    string s = "A+B-C";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "AB+C-");
}

TEST(ArExpression, postfix_form2_is_correct)
{
    string s = "-A";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "A-");
}

TEST(ArExpression, postfix_form3_is_correct)
{
    string s = "(A+B)*C/A";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "AB+C*A/");
}

TEST(ArExpression, postfix_form4_is_correct)
{
    string s = "A-B*(A-C)/(F-K)*S";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "ABAC-*FK-/S*-");
}

TEST(ArExpression, postfix_form5_is_correct)
{
    string s = "-A+B/(C-E)*R+I*(-E-R)";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "A-BCE-/R*+IE-R-*+");
}

TEST(ArExpression, postfix_form6_is_correct)
{
    string s = "(A*B+C)-(A/(F-G))-((A+B)*C)";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "AB*C+AFG-/-AB+C*-");
}

TEST(ArExpression, postfix_form7_is_correct)
{
    string s = "A+B/(-C*D)";
    ArExpression ae(s);
    ASSERT_EQ(PostfixToString(ae.GetPostfix()), "ABC-D*/+");
}

