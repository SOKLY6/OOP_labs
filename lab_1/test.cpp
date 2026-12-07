#include <gtest/gtest.h>

#include "str_ops.h"

TEST(StrLenTest, ReturnsLengthOfNonEmptyString) {
    EXPECT_EQ(str_len("hello"), 5U);
}

TEST(StrLenTest, ReturnsZeroForEmptyString) {
    EXPECT_EQ(str_len(""), 0U);
}

TEST(StrAllocTest, CreatesIndependentCopy) {
    char source[] = "hello";
    char* copy = str_alloc(source);

    ASSERT_NE(copy, nullptr);
    EXPECT_STREQ(copy, "hello");

    source[0] = 'H';
    EXPECT_STREQ(copy, "hello");

    str_delete(copy);
}

TEST(StrAllocTest, CopiesEmptyString) {
    char* copy = str_alloc("");

    ASSERT_NE(copy, nullptr);
    EXPECT_STREQ(copy, "");

    str_delete(copy);
}

TEST(StrCopyTest, CopiesNonEmptyString) {
    char destination[BUFSIZ]{};

    str_copy(destination, "CMake");

    EXPECT_STREQ(destination, "CMake");
}

TEST(StrCopyTest, CopiesEmptyString) {
    char destination[BUFSIZ]{'x'};

    str_copy(destination, "");

    EXPECT_STREQ(destination, "");
}

TEST(StrDeleteTest, ReleasesMemoryAndResetsPointer) {
    char* value = str_alloc("temporary");

    str_delete(value);

    EXPECT_EQ(value, nullptr);
}

TEST(StrSubstrTest, ExtractsMiddlePart) {
    char* result = str_substr("programming", 3, 4);

    ASSERT_NE(result, nullptr);
    EXPECT_STREQ(result, "gram");

    str_delete(result);
}

TEST(StrSubstrTest, ExtractsWholeString) {
    char* result = str_substr("test", 0, 4);

    ASSERT_NE(result, nullptr);
    EXPECT_STREQ(result, "test");

    str_delete(result);
}

TEST(StrSubstrTest, ReturnsEmptyStringForZeroLength) {
    char* result = str_substr("test", 2, 0);

    ASSERT_NE(result, nullptr);
    EXPECT_STREQ(result, "");

    str_delete(result);
}

TEST(StrCompareTest, ReturnsZeroForEqualStrings) {
    EXPECT_EQ(str_compare("same", "same"), 0);
    EXPECT_EQ(str_compare("", ""), 0);
}
