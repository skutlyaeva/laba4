#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <concepts>
#include <type_traits>

template <typename T>
concept Scalar = std::is_arithmetic_v<T>;

template <Scalar T>
class Point {
private:
    T x_, y_;
    
public:
    Point(T x = 0, T y = 0) : x_(x), y_(y) {}
    T x() const { return x_; }
    T y() const { return y_; }
    void set_x(T x) { x_ = x; }
    void set_y(T y) { y_ = y; }
    
    bool operator==(const Point& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }
    
    friend std::istream& operator>>(std::istream& is, Point& point) {
        return is >> point.x_ >> point.y_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Point& point) {
        return os << "(" << point.x_ << ", " << point.y_ << ")";
    }
};

#endif