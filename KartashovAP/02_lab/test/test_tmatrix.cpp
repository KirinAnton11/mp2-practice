#include "tmatrix.h"

#include <gtest\gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
    ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
    TDynamicMatrix<int> m(5);

    ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
    m[1][0] = 4; m[1][1] = 5;
    m[2][0] = 6;
    TDynamicMatrix<int> m1(m);

    EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 10;
    TDynamicMatrix<int> m1(m);
    m1[0][0] = 50;

    EXPECT_NE(m[0][0], m1[0][0]);
}

TEST(TDynamicMatrix, can_get_size)
{
    TDynamicMatrix<int> m(4);

    EXPECT_EQ(4, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
    TDynamicMatrix<int> m(4);
    m[1][2] = 15; // строка 1, смещение 2 (математический столбец 3)

    EXPECT_EQ(15, m[1][2]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
    TDynamicMatrix<int> m(3);

    ASSERT_ANY_THROW(m.at(-1));
    ASSERT_ANY_THROW(m[0].at(-1));
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
    TDynamicMatrix<int> m(3);

    ASSERT_ANY_THROW(m.at(3));
    ASSERT_ANY_THROW(m[1].at(2)); // в строке 1 только 2 элемента (индексы 0 и 1)
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
    TDynamicMatrix<int> m(3);
    m[0][1] = 7;

    ASSERT_NO_THROW(m = m);
    EXPECT_EQ(7, m[0][1]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(2);
    m1[0][0] = 1; m1[0][1] = 2;
    m1[1][0] = 3;
    m2 = m1;

    EXPECT_EQ(m1, m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
    TDynamicMatrix<int> m1(2), m2(5);
    m1 = m2;

    EXPECT_EQ(5, m1.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
    TDynamicMatrix<int> m1(2), m2(3);
    m2[0][0] = 1; m2[0][2] = 5; m2[2][0] = 9;
    m1 = m2;

    EXPECT_EQ(m1, m2);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
    TDynamicMatrix<int> m1(3), m2(3);
    m1[0][1] = 4; m1[2][0] = 8;
    m2[0][1] = 4; m2[2][0] = 8;

    EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
    TDynamicMatrix<int> m(3);
    m[0][1] = 5;

    EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
    TDynamicMatrix<int> m1(2), m2(4);

    EXPECT_FALSE(m1 == m2);
    EXPECT_TRUE(m1 != m2);
}

TEST(TDynamicMatrix, can_add_scalar_to_matrix)
{
    TDynamicMatrix<int> m(2), exp(2);
    m[0][0] = 1; m[0][1] = 2;
    m[1][0] = 3;

    exp[0][0] = 6; exp[0][1] = 7;
    exp[1][0] = 8;

    EXPECT_EQ(exp, m + 5);
}

TEST(TDynamicMatrix, can_subtract_scalar_from_matrix)
{
    TDynamicMatrix<int> m(2), exp(2);
    m[0][0] = 10; m[0][1] = 20;
    m[1][0] = 30;

    exp[0][0] = 7; exp[0][1] = 17;
    exp[1][0] = 27;

    EXPECT_EQ(exp, m - 3);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_scalar)
{
    TDynamicMatrix<int> m(2), exp(2);
    m[0][0] = 2; m[0][1] = 3;
    m[1][0] = 4;

    exp[0][0] = 6; exp[0][1] = 9;
    exp[1][0] = 12;

    EXPECT_EQ(exp, m * 3);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(2), exp(2);
    m1[0][0] = 1; m1[0][1] = 2;
    m1[1][0] = 3;

    m2[0][0] = 4; m2[0][1] = 5;
    m2[1][0] = 6;

    exp[0][0] = 5; exp[0][1] = 7;
    exp[1][0] = 9;

    EXPECT_EQ(exp, m1 + m2);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(3);

    ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(2), exp(2);
    m1[0][0] = 10; m1[0][1] = 20;
    m1[1][0] = 30;

    m2[0][0] = 1; m2[0][1] = 2;
    m2[1][0] = 3;

    exp[0][0] = 9; exp[0][1] = 18;
    exp[1][0] = 27;

    EXPECT_EQ(exp, m1 - m2);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(3);

    ASSERT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector_with_equal_size)
{
    // [ 1  2 ]   [ 5 ]   [ 1*5 + 2*6 ]   [ 17 ]
    // [ 0  3 ] * [ 6 ] = [     3*6   ] = [ 18 ]
    TDynamicMatrix<int> m(2);
    m[0][0] = 1; m[0][1] = 2;
    m[1][0] = 3;

    TDynamicVector<int> v(2), exp(2);
    v[0] = 5; v[1] = 6;

    exp[0] = 17;
    exp[1] = 18;

    EXPECT_EQ(exp, m * v);
}

TEST(TDynamicMatrix, cant_multiply_matrix_by_vector_with_not_equal_size)
{
    TDynamicMatrix<int> m(2);
    TDynamicVector<int> v(3);

    ASSERT_ANY_THROW(m * v);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
    // [ 1  2 ]   [ 4  5 ]   [ 1*4   1*5 + 2*6 ]   [ 4  17 ]
    // [ 0  3 ] * [ 0  6 ] = [  0        3*6   ] = [ 0  18 ]
    TDynamicMatrix<int> m1(2), m2(2), exp(2);
    m1[0][0] = 1; m1[0][1] = 2;
    m1[1][0] = 3;

    m2[0][0] = 4; m2[0][1] = 5;
    m2[1][0] = 6;

    exp[0][0] = 4; exp[0][1] = 17;
    exp[1][0] = 18;

    EXPECT_EQ(exp, m1 * m2);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> m1(2), m2(3);

    ASSERT_ANY_THROW(m1 * m2);
}