#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

#include "set_geo_coordinate.h"

TEST(GeoCoordinateTest, ConstructorsAndGetters) {
    GeoCoordinate zero;
    EXPECT_EQ(zero.GetLatitude(), 0);
    EXPECT_EQ(zero.GetLongitude(), 0);
    GeoCoordinate point(-55.75L, 37.5L);
    EXPECT_EQ(point.GetLatitude(), -55.75L);
    EXPECT_EQ(point.GetLongitude(), 37.5L);
}

TEST(GeoCoordinateTest, ComparesLatitudeThenLongitude) {
    GeoCoordinate a(10, 80), b(20, 0), c(10, 90);
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(a < a);
    EXPECT_TRUE(a == GeoCoordinate(10, 80));
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a <= a);
    EXPECT_TRUE(a <= b);
    EXPECT_FALSE(b <= a);
}

TEST(GeoCoordinateTest, ComparisonsUseEpsilon) {
    GeoCoordinate zero(0, 0), near(EPS / 2, -EPS / 2);
    EXPECT_TRUE(zero == near);
    EXPECT_TRUE(near == zero);
    EXPECT_FALSE(zero < near);
    EXPECT_FALSE(near < zero);
    EXPECT_TRUE(zero <= near);
    EXPECT_TRUE(near <= zero);

    GeoCoordinate latitude(EPS, 0), longitude(0, EPS);
    EXPECT_FALSE(zero == latitude);
    EXPECT_FALSE(zero == longitude);
    EXPECT_TRUE(zero < latitude);
    EXPECT_TRUE(zero < longitude);
    EXPECT_FALSE(latitude <= zero);
    EXPECT_FALSE(longitude <= zero);

    GeoCoordinate first(0, 10), second(EPS / 2, 5);
    EXPECT_TRUE(second < first);
    EXPECT_FALSE(first < second);
    EXPECT_FALSE(GeoCoordinate(-100, -100) == zero);
}

TEST(GeoCoordinateTest, Output) {
    std::ostringstream out;
    out << GeoCoordinate(-10, 20);
    EXPECT_EQ(out.str(), "(-10, 20)");
}

TEST(GeoCoordinateSetTest, EmptySet) {
    const GeoCoordinateSet set;
    EXPECT_EQ(set.size(), 0u);
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.begin(), set.end());
    EXPECT_FALSE(set.contains(GeoCoordinate()));
    EXPECT_FALSE(set(GeoCoordinate()));
    EXPECT_EQ(set.GetArray(), nullptr);
}

TEST(GeoCoordinateSetTest, ArrayConstructorSortsAndRemovesDuplicates) {
    GeoCoordinate input[] = {{20, 0}, {10, 40}, {10, 20}, {20, 0}};
    const GeoCoordinateSet set(input, 4);
    ASSERT_EQ(set.size(), 3u);
    EXPECT_EQ(set.GetArray()[0], GeoCoordinate(10, 20));
    EXPECT_EQ(set.GetArray()[1], GeoCoordinate(10, 40));
    EXPECT_EQ(set.GetArray()[2], GeoCoordinate(20, 0));
    input[0] = GeoCoordinate(90, 90);
    EXPECT_TRUE(set.contains(GeoCoordinate(20, 0)));
    EXPECT_FALSE(set.contains(input[0]));
}

TEST(GeoCoordinateSetTest, ArrayConstructorHandlesEmptyAndNull) {
    EXPECT_TRUE(GeoCoordinateSet(nullptr, 0).empty());
    EXPECT_THROW(GeoCoordinateSet(nullptr, 1), std::invalid_argument);
}

TEST(GeoCoordinateSetTest, AddAndDuplicate) {
    GeoCoordinateSet set;
    EXPECT_TRUE(set.add(GeoCoordinate(20, 0)));
    EXPECT_TRUE(set.add(GeoCoordinate(10, 0)));
    EXPECT_TRUE(set.add(GeoCoordinate(15, 0)));
    EXPECT_TRUE(set.add(GeoCoordinate(30, 0)));
    EXPECT_FALSE(set.add(GeoCoordinate(20, 0)));
    ASSERT_EQ(set.size(), 4u);
    EXPECT_EQ(set.GetArray()[0], GeoCoordinate(10, 0));
    EXPECT_EQ(set.GetArray()[1], GeoCoordinate(15, 0));
    EXPECT_EQ(set.GetArray()[2], GeoCoordinate(20, 0));
    EXPECT_EQ(set.GetArray()[3], GeoCoordinate(30, 0));
    EXPECT_FALSE(set.add(set.GetArray()[0]));
}

TEST(GeoCoordinateSetTest, RemoveFirstMiddleLastAndMissing) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}, {30, 0}, {40, 0}};
    GeoCoordinateSet set(input, 4);
    EXPECT_FALSE(set.remove(GeoCoordinate(5, 0)));
    EXPECT_FALSE(set.remove(GeoCoordinate(25, 0)));
    EXPECT_FALSE(set.remove(GeoCoordinate(50, 0)));
    EXPECT_TRUE(set.remove(GeoCoordinate(20, 0)));
    EXPECT_TRUE(set.remove(GeoCoordinate(10, 0)));
    EXPECT_TRUE(set.remove(GeoCoordinate(40, 0)));
    ASSERT_EQ(set.size(), 1u);
    EXPECT_EQ(set.GetArray()[0], GeoCoordinate(30, 0));
    EXPECT_TRUE(set.remove(set.GetArray()[0]));
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.remove(GeoCoordinate(30, 0)));
    EXPECT_TRUE(set.add(GeoCoordinate()));
    EXPECT_EQ(set.size(), 1u);
}

TEST(GeoCoordinateSetTest, ContainsAndCallOperatorAgree) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}, {20, 30}};
    const GeoCoordinateSet set(input, 3);
    for (const GeoCoordinate& coordinate : input) {
        EXPECT_TRUE(set.contains(coordinate));
        EXPECT_TRUE(set(coordinate));
    }
    GeoCoordinate missing[] = {{0, 0}, {15, 0}, {20, 10}, {30, 0}};
    for (const GeoCoordinate& coordinate : missing) {
        EXPECT_FALSE(set.contains(coordinate));
        EXPECT_FALSE(set(coordinate));
    }
}

TEST(GeoCoordinateSetTest, CopyConstructorIsIndependent) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}};
    GeoCoordinateSet original(input, 2), copy(original);
    EXPECT_NE(copy.GetArray(), original.GetArray());
    copy.remove(input[0]);
    original.add(GeoCoordinate(30, 0));
    EXPECT_TRUE(original.contains(input[0]));
    EXPECT_FALSE(copy.contains(GeoCoordinate(30, 0)));
    EXPECT_EQ(copy.size(), 1u);
    GeoCoordinateSet empty;
    EXPECT_TRUE(GeoCoordinateSet(empty).empty());
}

TEST(GeoCoordinateSetTest, CopyAssignmentAndSelfAssignment) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}};
    GeoCoordinateSet original(input, 2), copy;
    copy.add(GeoCoordinate(90, 0));
    EXPECT_EQ(&(copy = original), &copy);
    EXPECT_EQ(copy, original);
    EXPECT_NE(copy.GetArray(), original.GetArray());
    copy.remove(input[0]);
    EXPECT_TRUE(original.contains(input[0]));
    const GeoCoordinateSet& alias = original;
    original = alias;
    EXPECT_EQ(original.size(), 2u);
    GeoCoordinateSet empty;
    copy = empty;
    EXPECT_TRUE(copy.empty());
}

TEST(GeoCoordinateSetTest, MoveConstructorTransfersOwnership) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}};
    GeoCoordinateSet source(input, 2);
    const GeoCoordinate* storage = source.GetArray();
    GeoCoordinateSet moved(std::move(source));
    EXPECT_EQ(moved.GetArray(), storage);
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.GetArray(), nullptr);
    EXPECT_EQ(source.begin(), source.end());
    EXPECT_FALSE(source.contains(input[0]));
    EXPECT_TRUE(source.add(GeoCoordinate()));
    EXPECT_FALSE(moved.contains(GeoCoordinate()));
}

TEST(GeoCoordinateSetTest, MoveAssignmentAndSelfMove) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}};
    GeoCoordinateSet source(input, 2), target;
    target.add(GeoCoordinate(90, 0));
    const GeoCoordinate* storage = source.GetArray();
    EXPECT_EQ(&(target = std::move(source)), &target);
    EXPECT_EQ(target.GetArray(), storage);
    EXPECT_EQ(target.size(), 2u);
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.GetArray(), nullptr);
    GeoCoordinateSet& alias = target;
    target = std::move(alias);
    EXPECT_EQ(target.GetArray(), storage);
    EXPECT_EQ(target.size(), 2u);
    EXPECT_TRUE(source.add(GeoCoordinate()));
}

TEST(GeoCoordinateSetTest, MovingEmptySet) {
    GeoCoordinateSet empty;
    GeoCoordinateSet moved(std::move(empty));
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(empty.empty());
    moved.add(GeoCoordinate());
    moved = std::move(empty);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.GetArray(), nullptr);
    EXPECT_TRUE(moved.add(GeoCoordinate(1, 2)));
}

TEST(GeoCoordinateSetTest, CompoundOperatorsReturnSameObject) {
    GeoCoordinateSet set;
    GeoCoordinate a(10, 0), b(20, 0);
    EXPECT_EQ(&(set += a), &set);
    (set += a) += b;
    EXPECT_EQ(set.size(), 2u);
    EXPECT_EQ(&(set -= a), &set);
    (set -= a) -= b;
    EXPECT_TRUE(set.empty());
}

TEST(GeoCoordinateSetTest, UnionIntersectionAndDifference) {
    GeoCoordinate ac[] = {{10, 0}, {30, 0}, {50, 0}};
    GeoCoordinate bc[] = {{20, 0}, {30, 0}, {40, 0}};
    const GeoCoordinateSet a(ac, 3), b(bc, 3);
    GeoCoordinate uc[] = {{10, 0}, {20, 0}, {30, 0}, {40, 0}, {50, 0}};
    GeoCoordinate ic[] = {{30, 0}};
    GeoCoordinate dc[] = {{10, 0}, {50, 0}};
    GeoCoordinate rc[] = {{20, 0}, {40, 0}};
    EXPECT_EQ(a | b, GeoCoordinateSet(uc, 5));
    EXPECT_EQ(a & b, GeoCoordinateSet(ic, 1));
    EXPECT_EQ(a - b, GeoCoordinateSet(dc, 2));
    EXPECT_EQ(b - a, GeoCoordinateSet(rc, 2));
    EXPECT_EQ(a | b, b | a);
    EXPECT_EQ(a & b, b & a);
    EXPECT_EQ(a, GeoCoordinateSet(ac, 3));
    EXPECT_EQ(b, GeoCoordinateSet(bc, 3));
    GeoCoordinateSet result = a | b;
    result.remove(ac[0]);
    EXPECT_TRUE(a.contains(ac[0]));
}

TEST(GeoCoordinateSetTest, SetOperationsWithEmptyAndIdenticalSets) {
    GeoCoordinate input[] = {{10, 0}, {20, 0}};
    const GeoCoordinateSet a(input, 2), empty;
    EXPECT_EQ(a | empty, a);
    EXPECT_EQ(empty | a, a);
    EXPECT_EQ(a | a, a);
    EXPECT_EQ(a & a, a);
    EXPECT_TRUE((a & empty).empty());
    EXPECT_TRUE((empty & a).empty());
    EXPECT_EQ(a - empty, a);
    EXPECT_TRUE((empty - a).empty());
    EXPECT_TRUE((a - a).empty());
    EXPECT_TRUE((empty | empty).empty());
    EXPECT_TRUE((empty & empty).empty());
    EXPECT_TRUE((empty - empty).empty());
}

TEST(GeoCoordinateSetTest, DisjointSets) {
    GeoCoordinate ac[] = {{10, 0}, {30, 0}};
    GeoCoordinate bc[] = {{20, 0}, {40, 0}};
    const GeoCoordinateSet a(ac, 2), b(bc, 2);
    EXPECT_TRUE((a & b).empty());
    EXPECT_EQ(a - b, a);
    EXPECT_EQ(b - a, b);
    EXPECT_EQ((a | b).size(), 4u);
}

TEST(GeoCoordinateSetTest, EqualityIgnoresInsertionOrderAndCapacity) {
    GeoCoordinate input[] = {{20, 0}, {10, 0}, {20, 0}};
    GeoCoordinateSet a(input, 3), b;
    b.add(GeoCoordinate(10, 0));
    b.add(GeoCoordinate(20, 0));
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b.remove(GeoCoordinate(20, 0));
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    b.add(GeoCoordinate(30, 0));
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(GeoCoordinateSet() == GeoCoordinateSet());
}

TEST(GeoCoordinateSetTest, SubsetUsesBothCoordinates) {
    GeoCoordinate all[] = {{10, 0}, {20, 0}, {20, 30}, {40, 0}};
    GeoCoordinate part[] = {{20, 0}, {40, 0}};
    const GeoCoordinateSet full(all, 4), subset(part, 2), empty;
    EXPECT_TRUE(subset <= full);
    EXPECT_TRUE(full <= full);
    EXPECT_TRUE(empty <= full);
    EXPECT_TRUE(empty <= empty);
    EXPECT_FALSE(full <= subset);
    EXPECT_FALSE(full <= empty);
    GeoCoordinateSet missing;
    missing.add(GeoCoordinate(20, 10));
    EXPECT_FALSE(missing <= full);
    missing = GeoCoordinateSet();
    missing.add(GeoCoordinate(50, 0));
    EXPECT_FALSE(missing <= full);
}

TEST(GeoCoordinateSetTest, RangeLoopIsSortedAndSkipsUnusedCapacity) {
    GeoCoordinate input[] = {{30, 0}, {10, 0}, {20, 0}};
    GeoCoordinateSet set(input, 3);
    set.remove(GeoCoordinate(20, 0));
    const GeoCoordinateSet& view = set;
    std::size_t count = 0;
    for (const GeoCoordinate& coordinate : view) {
        EXPECT_EQ(coordinate, input[count == 0 ? 1 : 0]);
        ++count;
    }
    EXPECT_EQ(count, 2u);
    set.remove(GeoCoordinate(10, 0));
    set.remove(GeoCoordinate(30, 0));
    EXPECT_EQ(set.begin(), set.end());
    for (const GeoCoordinate& coordinate : set) {
        (void)coordinate;
        ADD_FAILURE() << "Empty set must not yield elements";
    }
}

TEST(GeoCoordinateSetTest, OutputHasSortedElementsAndSeparators) {
    GeoCoordinate input[] = {{30, 40}, {10, 20}, {30, 40}};
    const GeoCoordinateSet set(input, 3);
    std::ostringstream out;
    EXPECT_EQ(&(out << set), &out);
    EXPECT_EQ(out.str(), "{ (10, 20), (30, 40) }");
    std::ostringstream empty;
    empty << GeoCoordinateSet();
    EXPECT_EQ(empty.str(), "{}");
}

TEST(GeoCoordinateSetTest, StressThousandElements) {
    GeoCoordinateSet set;
    for (int i = 999; i >= 0; --i) {
        EXPECT_TRUE(set.add(GeoCoordinate(0, i / 10.0L)));
    }
    ASSERT_EQ(set.size(), 1000u);
    for (int i = 0; i < 1000; ++i) {
        GeoCoordinate coordinate(0, i / 10.0L);
        EXPECT_TRUE(set.contains(coordinate));
        EXPECT_TRUE(set(coordinate));
        EXPECT_FALSE(set.add(coordinate));
        EXPECT_EQ(set.GetArray()[i], coordinate);
    }
    EXPECT_EQ(set.size(), 1000u);
    for (int i = 0; i < 1000; ++i) {
        EXPECT_TRUE(set.remove(GeoCoordinate(0, i / 10.0L)));
    }
    EXPECT_TRUE(set.empty());
}
