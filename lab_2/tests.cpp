#include <gtest/gtest.h>

#include "polynomial.h"

TEST(PolynomialConstructorTest, CreatesZeroPolynomial) {
    Polynomial p;
    EXPECT_EQ(p.GetDegree(), -1);
    EXPECT_EQ(p.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(p.evaluate(5), 0);
}

TEST(PolynomialConstructorTest, CreatesFromCoefficientsAndEvaluates) {
    double source[] = {1, 2, 3};
    Polynomial p(source, 2);
    ASSERT_EQ(p.GetDegree(), 2);
    ASSERT_NE(p.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[1], 2);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[2], 3);
    EXPECT_DOUBLE_EQ(p.evaluate(2), 17);
    EXPECT_DOUBLE_EQ(p.evaluate(-1), 2);
    EXPECT_DOUBLE_EQ(p.evaluate(0), 1);
}

TEST(PolynomialTrimTest, NormalizesLeadingZeros) {
    double source[] = {1, 0, 3, 0, 0};
    Polynomial p(source, 4);
    ASSERT_EQ(p.GetDegree(), 4);
    ASSERT_NE(p.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[3], 0);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[4], 0);
    p.Trim();
    ASSERT_EQ(p.GetDegree(), 2);
    ASSERT_NE(p.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[1], 0);
    EXPECT_DOUBLE_EQ(p.GetPolynom()[2], 3);
    double zeros[] = {0, 0, 0};
    Polynomial zero(zeros, 2);
    zero.Trim();
    EXPECT_EQ(zero.GetDegree(), -1);
    EXPECT_EQ(zero.GetPolynom(), nullptr);
}

TEST(PolynomialCopyTest, CreatesIndependentCopy) {
    double source[] = {1, 2};
    Polynomial original(source, 1);
    Polynomial copy(original);
    EXPECT_NE(copy.GetPolynom(), original.GetPolynom());
    original = Polynomial();
    ASSERT_EQ(copy.GetDegree(), 1);
    ASSERT_NE(copy.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(copy.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(copy.GetPolynom()[1], 2);
    EXPECT_DOUBLE_EQ(copy.evaluate(2), 5);
}

TEST(PolynomialAssignmentTest, ReplacesExistingBuffer) {
    double source[] = {1, 2, 3}, old[] = {9, 8};
    Polynomial original(source, 2), destination(old, 1);
    EXPECT_EQ(&(destination = original), &destination);
    ASSERT_EQ(destination.GetDegree(), 2);
    ASSERT_NE(destination.GetPolynom(), nullptr);
    EXPECT_NE(destination.GetPolynom(), original.GetPolynom());
    original = Polynomial();
    EXPECT_DOUBLE_EQ(destination.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(destination.GetPolynom()[1], 2);
    EXPECT_DOUBLE_EQ(destination.GetPolynom()[2], 3);
}

TEST(PolynomialAssignmentTest, HandlesSelfAssignment) {
    double source[] = {1, 2};
    Polynomial p(source, 1);
    Polynomial& alias = p;
    EXPECT_EQ(&(p = alias), &p);
    EXPECT_EQ(p.GetDegree(), 1);
    EXPECT_DOUBLE_EQ(p.evaluate(3), 7);
}

TEST(PolynomialMoveTest, TransfersBufferAndEmptiesSource) {
    double source[] = {2, 4};
    Polynomial original(source, 1);
    auto buffer = original.GetPolynom();
    Polynomial moved(std::move(original));
    EXPECT_EQ(moved.GetPolynom(), buffer);
    EXPECT_EQ(moved.GetDegree(), 1);
    EXPECT_DOUBLE_EQ(moved.evaluate(3), 14);
    EXPECT_EQ(original.GetDegree(), -1);
    EXPECT_EQ(original.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(original.evaluate(3), 0);
}

TEST(PolynomialAssignmentTest, MovesIntoExistingObject) {
    double source[] = {1, 2}, old[] = {9};
    Polynomial original(source, 1), destination(old, 0);
    auto buffer = original.GetPolynom();
    destination = std::move(original);
    EXPECT_EQ(destination.GetPolynom(), buffer);
    EXPECT_EQ(destination.GetDegree(), 1);
    EXPECT_DOUBLE_EQ(destination.evaluate(2), 5);
    EXPECT_EQ(original.GetPolynom(), nullptr);
    EXPECT_EQ(original.GetDegree(), -1);
}

TEST(PolynomialAddTest, AddsDifferentDegrees) {
    double ac[] = {1, 2}, bc[] = {0, 1, 1};
    Polynomial a(ac, 1), b(bc, 2);
    Polynomial result = a + b;
    ASSERT_EQ(result.GetDegree(), 2);
    ASSERT_NE(result.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[1], 3);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[2], 1);
    EXPECT_DOUBLE_EQ(a.evaluate(2), 5);
    EXPECT_DOUBLE_EQ(b.evaluate(2), 6);
}

TEST(PolynomialMultiplyTest, MultipliesIncludingByItself) {
    double ac[] = {1, 2}, bc[] = {0, 1, 1};
    Polynomial a(ac, 1), b(bc, 2);
    Polynomial result = a * b;
    ASSERT_EQ(result.GetDegree(), 3);
    ASSERT_NE(result.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[0], 0);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[1], 1);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[2], 3);
    EXPECT_DOUBLE_EQ(result.GetPolynom()[3], 2);
    Polynomial square = a * a;
    ASSERT_EQ(square.GetDegree(), 2);
    ASSERT_NE(square.GetPolynom(), nullptr);
    EXPECT_DOUBLE_EQ(square.GetPolynom()[0], 1);
    EXPECT_DOUBLE_EQ(square.GetPolynom()[1], 4);
    EXPECT_DOUBLE_EQ(square.GetPolynom()[2], 4);
    EXPECT_DOUBLE_EQ(a.evaluate(2), 5);
}

TEST(PolynomialIntegralTest, IntegratesXSquaredFromZeroToTwo) {
    double source[] = {0, 0, 1};
    Polynomial p(source, 2);
    EXPECT_NEAR(p.definite_integral(0, 2), 8.0 / 3.0, 1e-12);
}

TEST(PolynomialIntegralTest, IntegratesZeroPolynomial) {
    Polynomial zero;
    EXPECT_DOUBLE_EQ(zero.definite_integral(-2, 3), 0);
}

TEST(PolynomialIntegralTest, EqualBoundsGiveZero) {
    double source[] = {1, 2, 3};
    Polynomial p(source, 2);
    EXPECT_DOUBLE_EQ(p.definite_integral(2, 2), 0);
}

TEST(PolynomialIntegralTest, ReversingBoundsChangesSign) {
    double source[] = {1, 2, 3};
    Polynomial p(source, 2);
    EXPECT_NEAR(p.definite_integral(0, 2), 14, 1e-12);
    EXPECT_NEAR(p.definite_integral(2, 0), -14, 1e-12);
    EXPECT_NEAR(p.definite_integral(2, 0), -p.definite_integral(0, 2), 1e-12);
}
