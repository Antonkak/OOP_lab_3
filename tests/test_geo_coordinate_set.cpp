#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "geo_coordinate.h"
#include "geo_coordinate_set.h"

namespace {

std::string toString(const GeoCoordinateSet& set) {
    std::ostringstream os;
    os << set;
    return os.str();
}

}

TEST(GeoCoordinateTest, DefaultAndValidBounds) {
    const GeoCoordinate origin;
    EXPECT_DOUBLE_EQ(origin.latitude(), 0.0);
    EXPECT_DOUBLE_EQ(origin.longitude(), 0.0);

    EXPECT_NO_THROW(GeoCoordinate(-90.0, -180.0));
    EXPECT_NO_THROW(GeoCoordinate(90.0, 180.0));
}

TEST(GeoCoordinateTest, RejectsInvalidAndNonFiniteCoordinates) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    EXPECT_THROW(GeoCoordinate(90.001, 0.0), std::invalid_argument);
    EXPECT_THROW(GeoCoordinate(-90.001, 0.0), std::invalid_argument);
    EXPECT_THROW(GeoCoordinate(0.0, 180.001), std::invalid_argument);
    EXPECT_THROW(GeoCoordinate(0.0, -180.001), std::invalid_argument);
    EXPECT_THROW(GeoCoordinate(nan, 0.0), std::invalid_argument);
    EXPECT_THROW(GeoCoordinate(0.0, inf), std::invalid_argument);
}

TEST(GeoCoordinateTest, NormalizesNegativeZeroAndOrdersLexicographically) {
    const GeoCoordinate neg_zero(-0.0, -0.0);
    const GeoCoordinate pos_zero(0.0, 0.0);
    EXPECT_EQ(neg_zero, pos_zero);
    EXPECT_FALSE(neg_zero < pos_zero);
    EXPECT_FALSE(pos_zero < neg_zero);

    const GeoCoordinate a(10.0, 50.0);
    const GeoCoordinate b(10.0, 60.0);
    const GeoCoordinate c(20.0, -100.0);
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(b < c);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(b < a);
}

TEST(GeoCoordinateSetTest, EmptySetContract) {
    const GeoCoordinateSet s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.contains(GeoCoordinate(55.75, 37.61)));
    EXPECT_FALSE(s(GeoCoordinate(55.75, 37.61)));
    EXPECT_EQ(toString(s), "{}");
}

TEST(GeoCoordinateSetTest, AddMaintainsSortedOrderAndRejectsDuplicates) {
    GeoCoordinateSet s;
    EXPECT_TRUE(s.add(GeoCoordinate(59.93, 30.36)));
    EXPECT_TRUE(s.add(GeoCoordinate(35.67, 139.65)));
    EXPECT_TRUE(s.add(GeoCoordinate(55.75, 37.61)));
    EXPECT_TRUE(s.add(GeoCoordinate(55.75, 12.0)));
    EXPECT_FALSE(s.add(GeoCoordinate(55.75, 37.61)));
    EXPECT_EQ(s.size(), 4u);
    EXPECT_EQ(toString(s), "{ (35.67, 139.65), (55.75, 12), (55.75, 37.61), (59.93, 30.36) }");
}

TEST(GeoCoordinateSetTest, RemoveExistingAndMissingPreservesOrder) {
    GeoCoordinateSet s;
    const GeoCoordinate p1(1.0, 1.0);
    const GeoCoordinate p2(2.0, 2.0);
    const GeoCoordinate p3(3.0, 3.0);
    const GeoCoordinate p4(4.0, 4.0);
    s += p4;
    s += p1;
    s += p3;
    s += p2;

    EXPECT_FALSE(s.remove(GeoCoordinate(2.5, 2.5)));
    EXPECT_EQ(s.size(), 4u);

    EXPECT_TRUE(s.remove(p2));
    EXPECT_EQ(s.size(), 3u);
    EXPECT_FALSE(s.contains(p2));
    EXPECT_EQ(toString(s), "{ (1, 1), (3, 3), (4, 4) }");

    EXPECT_TRUE(s.remove(p1));
    EXPECT_TRUE(s.remove(p4));
    EXPECT_TRUE(s.remove(p3));
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.remove(p3));
}

TEST(GeoCoordinateSetTest, ContainsAndCallOperatorAgree) {
    GeoCoordinateSet s;
    const GeoCoordinate moscow(55.75, 37.61);
    const GeoCoordinate tokyo(35.67, 139.65);
    s += moscow;

    EXPECT_EQ(s.contains(moscow), s(moscow));
    EXPECT_EQ(s.contains(tokyo), s(tokyo));
    EXPECT_TRUE(s(moscow));
    EXPECT_FALSE(s(tokyo));
}

TEST(GeoCoordinateSetTest, PlusMinusChaining) {
    GeoCoordinateSet s;
    const GeoCoordinate a(1.0, 2.0);
    const GeoCoordinate b(3.0, 4.0);
    const GeoCoordinate c(5.0, 6.0);

    (s += a) += b;
    s += c;
    EXPECT_EQ(s.size(), 3u);
    (s -= a) -= c;
    EXPECT_EQ(s.size(), 1u);
    EXPECT_TRUE(s(b));
}

TEST(GeoCoordinateSetTest, CopyConstructorAndCopyAssignmentAreDeep) {
    GeoCoordinateSet original;
    original += GeoCoordinate(10.0, 20.0);
    original += GeoCoordinate(20.0, 30.0);

    GeoCoordinateSet copy(original);
    copy.add(GeoCoordinate(30.0, 40.0));
    copy.remove(GeoCoordinate(10.0, 20.0));

    EXPECT_EQ(original.size(), 2u);
    EXPECT_TRUE(original.contains(GeoCoordinate(10.0, 20.0)));
    EXPECT_FALSE(original.contains(GeoCoordinate(30.0, 40.0)));

    GeoCoordinateSet assigned;
    assigned += GeoCoordinate(1.0, 1.0);
    assigned = original;
    EXPECT_EQ(assigned, original);

    GeoCoordinateSet* alias = &assigned;
    assigned = *alias; // self-assignment
    EXPECT_EQ(assigned, original);
}

TEST(GeoCoordinateSetTest, MoveSemanticsLeaveSourceEmpty) {
    GeoCoordinateSet source;
    source += GeoCoordinate(10.0, 10.0);
    source += GeoCoordinate(20.0, 20.0);

    GeoCoordinateSet moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_TRUE(moved.contains(GeoCoordinate(10.0, 10.0)));

    // Source remains usable after move
    source.add(GeoCoordinate(5.0, 5.0));
    EXPECT_EQ(source.size(), 1u);

    GeoCoordinateSet target;
    target += GeoCoordinate(9.0, 9.0);
    target = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(target.size(), 2u);

    GeoCoordinateSet* self = &target;
    target = std::move(*self); // self-move
    EXPECT_EQ(target.size(), 2u);

    GeoCoordinateSet empty_src;
    GeoCoordinateSet moved_from_empty(std::move(empty_src));
    EXPECT_TRUE(empty_src.empty());
    EXPECT_TRUE(moved_from_empty.empty());
}

TEST(GeoCoordinateSetTest, UnionIntersectionAndDifference) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    a += GeoCoordinate(2.0, 2.0);
    a += GeoCoordinate(4.0, 4.0);

    GeoCoordinateSet b;
    b += GeoCoordinate(2.0, 2.0);
    b += GeoCoordinate(3.0, 3.0);
    b += GeoCoordinate(4.0, 4.0);
    b += GeoCoordinate(5.0, 5.0);

    const GeoCoordinateSet u = a | b;
    const GeoCoordinateSet i = a & b;
    const GeoCoordinateSet d = a - b;

    EXPECT_EQ(toString(u), "{ (1, 1), (2, 2), (3, 3), (4, 4), (5, 5) }");
    EXPECT_EQ(toString(i), "{ (2, 2), (4, 4) }");
    EXPECT_EQ(toString(d), "{ (1, 1) }");

    // Empty operand cases
    const GeoCoordinateSet empty_set;
    EXPECT_EQ(a | empty_set, a);
    EXPECT_EQ(empty_set | a, a);
    EXPECT_EQ(a & empty_set, empty_set);
    EXPECT_EQ(a - empty_set, a);
    EXPECT_EQ(empty_set - a, empty_set);
}

TEST(GeoCoordinateSetTest, SubsetOperator) {
    GeoCoordinateSet empty_set;
    GeoCoordinateSet sub;
    sub += GeoCoordinate(2.0, 2.0);
    sub += GeoCoordinate(4.0, 4.0);

    GeoCoordinateSet sup;
    sup += GeoCoordinate(1.0, 1.0);
    sup += GeoCoordinate(2.0, 2.0);
    sup += GeoCoordinate(3.0, 3.0);
    sup += GeoCoordinate(4.0, 4.0);

    EXPECT_TRUE(empty_set <= empty_set);
    EXPECT_TRUE(empty_set <= sup);
    EXPECT_TRUE(sup <= sup);
    EXPECT_TRUE(sub <= sup);
    EXPECT_FALSE(sup <= sub);

    GeoCoordinateSet not_sub;
    not_sub += GeoCoordinate(2.0, 2.0);
    not_sub += GeoCoordinate(5.0, 5.0);
    EXPECT_FALSE(not_sub <= sup);

    GeoCoordinateSet earlier_missing;
    earlier_missing += GeoCoordinate(0.5, 0.5);
    EXPECT_FALSE(earlier_missing <= sup);
}

TEST(GeoCoordinateSetTest, EqualityAndInequalityConsistent) {
    GeoCoordinateSet a;
    a += GeoCoordinate(2.0, 2.0);
    a += GeoCoordinate(1.0, 1.0);

    GeoCoordinateSet b;
    b += GeoCoordinate(1.0, 1.0);
    b += GeoCoordinate(2.0, 2.0);

    GeoCoordinateSet c;
    c += GeoCoordinate(1.0, 1.0);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);
}

TEST(GeoCoordinateSetTest, CapacityDoublesOnGrowth) {
    GeoCoordinateSet s;
    EXPECT_EQ(s.capacity(), 0u);
    s.add(GeoCoordinate(1.0, 0.0));
    EXPECT_EQ(s.capacity(), 1u);
    s.add(GeoCoordinate(2.0, 0.0));
    EXPECT_EQ(s.capacity(), 2u);
    s.add(GeoCoordinate(3.0, 0.0));
    EXPECT_EQ(s.capacity(), 4u);
    s.add(GeoCoordinate(4.0, 0.0));
    EXPECT_EQ(s.capacity(), 4u);
    s.add(GeoCoordinate(5.0, 0.0));
    EXPECT_EQ(s.capacity(), 8u);
}

TEST(GeoCoordinateSetTest, StressTestThousandInsertionsNoDuplicates) {
    GeoCoordinateSet s;
    // Insert 1000 unique points in reverse/interleaved order
    for (int i = 999; i >= 0; --i) {
        const double lat = -80.0 + static_cast<double>(i) * 0.16;
        const double lon = -170.0 + static_cast<double>((i * 37) % 1000) * 0.34;
        EXPECT_TRUE(s.add(GeoCoordinate(lat, lon)));
    }
    EXPECT_EQ(s.size(), 1000u);

    // Re-insert duplicates: none must increase size
    for (int i = 0; i < 1000; ++i) {
        const double lat = -80.0 + static_cast<double>(i) * 0.16;
        const double lon = -170.0 + static_cast<double>((i * 37) % 1000) * 0.34;
        EXPECT_FALSE(s.add(GeoCoordinate(lat, lon)));
        EXPECT_TRUE(s.contains(GeoCoordinate(lat, lon)));
        EXPECT_TRUE(s(GeoCoordinate(lat, lon)));
    }
    EXPECT_EQ(s.size(), 1000u);

    // Remove half and verify exact remaining count
    for (int i = 0; i < 1000; i += 2) {
        const double lat = -80.0 + static_cast<double>(i) * 0.16;
        const double lon = -170.0 + static_cast<double>((i * 37) % 1000) * 0.34;
        EXPECT_TRUE(s.remove(GeoCoordinate(lat, lon)));
    }
    EXPECT_EQ(s.size(), 500u);
    for (int i = 0; i < 1000; ++i) {
        const double lat = -80.0 + static_cast<double>(i) * 0.16;
        const double lon = -170.0 + static_cast<double>((i * 37) % 1000) * 0.34;
        EXPECT_EQ(s.contains(GeoCoordinate(lat, lon)), (i % 2) == 1);
    }
}
