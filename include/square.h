#ifndef SQUARE_H
#define SQUARE_H

#include <cmath>
#include <iostream>
#include <memory>
#include "figure.h"

template <Scalar T>
class Square : public Figure<T> {
private:
    T side_; 
public:
    Square(const Point<T>& point, T side) : side_(side) {
        this->size_ = 4;
        this->points_ = std::make_unique<Point<T>[]>(4);

        this->points_[0] = Point<T>(point.x(), point.y());
        this->points_[1] = Point<T>(point.x() + side, point.y());
        this->points_[2] = Point<T>(point.x() + side, point.y() + side);
        this->points_[3] = Point<T>(point.x(), point.y() + side);
    }

    Square() : side_(0) {
        this->size_ = 0;
    }

    Square(const Square& other) : side_(other.side_) {
        this->size_ = other.size_;
        if (this->size_ > 0) {
            this->points_ = std::make_unique<Point<T>[]>(this->size_);
            for (size_t i = 0; i < this->size_; ++i) {
                this->points_[i] = other.points_[i];
            }
        }
    }

    Point<T> getCenter() const override {
        if (this->size_ == 0) return Point<T>();
        T cx = 0, cy = 0;
        for (size_t i = 0; i < this->size_; ++i) {
            cx += this->points_[i].x();
            cy += this->points_[i].y();
        }
        return Point<T>(cx / this->size_, cy / this->size_);
    }

    double getArea() const override {
        return side_ * side_;
    }

    void print(std::ostream& os) const override {
        os << "Square: ";
        for (size_t i = 0; i < this->size_; ++i) {
            os << this->points_[i];
            if (i < this->size_ - 1) os << " ";
        }
        os << " - Area = " << getArea();
        os << " - Center: " << getCenter() << std::endl;
    }

    void read(std::istream& is) override {
        this->size_ = 4;
        this->points_ = std::make_unique<Point<T>[]>(4);
        
        T point_x, point_y, side;
        is >> point_x >> point_y >> side;
        
        Point<T> point(point_x, point_y);
        this->side_ = side;
        
        this->points_[0] = Point<T>(point.x(), point.y());
        this->points_[1] = Point<T>(point.x() + side, point.y());
        this->points_[2] = Point<T>(point.x() + side, point.y() + side);
        this->points_[3] = Point<T>(point.x(), point.y() + side);
    }

    bool operator==(const Figure<T>& other) const override {
        auto square = dynamic_cast<const Square<T>*>(&other);
        if (!square || this->size_ != square->size_ || this->side_ != square->side_) {
            return false;
        }
        for (size_t i = 0; i < this->size_; ++i) {
            if (!(this->points_[i] == square->points_[i])) {
                return false;
            }
        }
        return true;
    }

    Square& operator=(const Square& other) {
        if (this != &other) {
            this->size_ = other.size_;
            this->side_ = other.side_;
            if (this->size_ > 0) {
                this->points_ = std::make_unique<Point<T>[]>(this->size_);
                for (size_t i = 0; i < this->size_; ++i) {
                    this->points_[i] = other.points_[i];
                }
            } else {
                this->points_.reset();
            }
        }
        return *this;
    }

    Square& operator=(Square&& other) noexcept {
        if (this != &other) {
            this->points_ = std::move(other.points_);
            this->size_ = other.size_;
            this->side_ = other.side_;
            other.size_ = 0;
            other.side_ = 0;
        }
        return *this;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Square<T>>(*this);
    }
};

#endif