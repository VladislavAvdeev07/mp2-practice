#include "token.h"

#include <gtest/gtest.h>

TEST(TokenOperation, can_create_and_get_properties) {
  TokenOperation op('*', High);
  ASSERT_EQ(op.GetText(), "*");
}

TEST(TokenOperation, unary_minus_has_correct_priority) {
  TokenOperation op('-', Unary);
  ASSERT_EQ(op.priority, Unary);
}

TEST(TokenOperand, can_create_with_complex_identifier) {
  TokenOperand var("_var_1_alpha");
  ASSERT_EQ(var.GetText(), "_var_1_alpha");
}

TEST(TokenOperand, operand_sets_correct_flag) {
  TokenOperand var("sum_2");
  EXPECT_TRUE(var.isOperand());
}

TEST(TokenConstant, can_create_integer_constant) {
  TokenConstant num(42.0);
  ASSERT_EQ(num.GetText(), "42");
}

TEST(TokenConstant, can_create_floating_point_constant) {
  TokenConstant num(3.14159);
  ASSERT_EQ(num.GetText(), "3.14159");
}

TEST(TokenConstant, constant_with_zero_fraction_prints_without_dot) {
  TokenConstant num(2.0);
  ASSERT_EQ(num.GetText(), "2");
}

TEST(TokenConstant, constant_sets_correct_flag) {
  TokenConstant num(0.5);
  EXPECT_TRUE(num.isConstant());
}

TEST(TokenOpenBracket, open_bracket_properties) {
  TokenOpenBracket open;
  ASSERT_TRUE(open.isOpenBracket());
}

TEST(TokenCloseBracket, close_bracket_properties) {
  TokenCloseBracket close;
  ASSERT_TRUE(close.isCloseBracket());
}

TEST(TokenOpenBracket, open_bracket_text_is_correct) {
  TokenOpenBracket open;
  ASSERT_EQ(open.GetText(), "(");
}

TEST(TokenCloseBracket, close_bracket_text_is_correct) {
  TokenCloseBracket close;
  ASSERT_EQ(close.GetText(), ")");
}

TEST(TokenOpenBracket, brackets_flag_is_correct) {
  TokenOpenBracket open;
  EXPECT_TRUE(open.isOpenBracket());
}

TEST(TokenCloseBracket, brackets_flag_is_correct) {
  TokenCloseBracket close;
  EXPECT_TRUE(close.isCloseBracket());
}