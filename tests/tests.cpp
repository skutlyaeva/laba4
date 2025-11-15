#include <gtest/gtest.h>
#include <memory>
#include "array.h"
#include "triangle.h"
#include "square.h"
#include "rectangle.h"

// Тесты для Point
TEST(PointTest, ConstructionAndAccess) {
    Point<int> p(3, 4);
    EXPECT_EQ(p.x(), 3);
    EXPECT_EQ(p.y(), 4);
}

TEST(PointTest, Equality) {
    Point<int> p1(1, 2);
    Point<int> p2(1, 2);
    Point<int> p3(3, 4);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

// Тесты для Triangle
TEST(TriangleTest, AreaCalculation) {
    Triangle<int> triangle({0, 0}, {4, 0}, {2, 3});
    EXPECT_DOUBLE_EQ(triangle.getArea(), 6.0);
}

TEST(TriangleTest, CenterCalculation) {
    Triangle<int> triangle({0, 0}, {4, 0}, {2, 3});
    Point<int> center = triangle.getCenter();
    EXPECT_EQ(center.x(), 2);
    EXPECT_EQ(center.y(), 1);
}

// Тесты для Square
TEST(SquareTest, AreaCalculation) {
    Square<int> square({0, 0}, 5);
    EXPECT_DOUBLE_EQ(square.getArea(), 25.0);
}

TEST(SquareTest, PointsCreation) {
    Square<int> square({1, 1}, 3);
    EXPECT_EQ(square.getSize(), 4);
}

// Тесты для Rectangle
TEST(RectangleTest, AreaCalculation) {
    Rectangle<int> rectangle({0, 0}, 4, 2);
    EXPECT_DOUBLE_EQ(rectangle.getArea(), 8.0);
}

TEST(RectangleTest, CenterCalculation) {
    Rectangle<int> rectangle({0, 0}, 4, 2);
    Point<int> center = rectangle.getCenter();
    EXPECT_EQ(center.x(), 2);
    EXPECT_EQ(center.y(), 1);
}

// Тесты для Array
TEST(ArrayTest, BasicOperations) {
    Array<int> arr;
    EXPECT_EQ(arr.getSize(), 0);
    
    arr.add(1);
    arr.add(2);
    arr.add(3);
    
    EXPECT_EQ(arr.getSize(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTest, RemoveOperation) {
    Array<int> arr;
    arr.add(1);
    arr.add(2);
    arr.add(3);
    
    arr.remove(1);
    EXPECT_EQ(arr.getSize(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

TEST(ArrayTest, OutOfBoundsAccess) {
    Array<int> arr;
    arr.add(1);
    
    EXPECT_THROW(arr[5], std::out_of_range);
}

// Тесты для полиморфизма фигур
TEST(FigureTest, Polymorphism) {
    Array<std::shared_ptr<Figure<int>>> figures;
    
    figures.add(std::make_shared<Triangle<int>>(
        Point<int>(0, 0), Point<int>(4, 0), Point<int>(2, 3)));
    figures.add(std::make_shared<Square<int>>(Point<int>(0, 0), 4));
    figures.add(std::make_shared<Rectangle<int>>(Point<int>(0, 0), 4, 2));
    
    EXPECT_EQ(figures.getSize(), 3);
    
    double totalArea = 0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        totalArea += static_cast<double>(*figures[i]);
    }
    
    EXPECT_DOUBLE_EQ(totalArea, 6.0 + 16.0 + 8.0); // 6 + 16 + 8
}

TEST(FigureTest, CloneOperation) {
    Triangle<int> original({0, 0}, {4, 0}, {2, 3});
    auto clone = original.clone();
    
    EXPECT_DOUBLE_EQ(original.getArea(), clone->getArea());
    EXPECT_TRUE(original == *clone);
}