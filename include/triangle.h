#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <cmath>
#include <iostream>
#include <memory>
#include "figure.h"

template <Scalar T>
class Triangle : public Figure<T> {
public:
    Triangle(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3) {
        this->size_ = 3;
        this->points_ = std::make_unique<Point<T>[]>(3);
        this->points_[0] = point1;
        this->points_[1] = point2;
        this->points_[2] = point3;
    }

    Triangle() {
        this->size_ = 0;
    }

    Triangle(const Triangle& other) {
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
        if (this->size_ < 3) return 0.0;
        const Point<T>& p1 = this->points_[0];
        const Point<T>& p2 = this->points_[1];
        const Point<T>& p3 = this->points_[2];
        
        return std::abs((p1.x() * (p2.y() - p3.y()) + 
                         p2.x() * (p3.y() - p1.y()) + 
                         p3.x() * (p1.y() - p2.y())) / 2.0);
    }

    void print(std::ostream& os) const override {
        os << "Triangle: ";
        for (size_t i = 0; i < this->size_; ++i) {
            os << this->points_[i];
            if (i < this->size_ - 1) os << " ";
        }
        os << " - Area = " << getArea();
        os << " - Center: " << getCenter() << std::endl;
    }

    void read(std::istream& is) override {
        this->size_ = 3;
        this->points_ = std::make_unique<Point<T>[]>(3);
        
        for (size_t i = 0; i < this->size_; ++i) {
            T x, y;
            is >> x >> y;
            this->points_[i] = Point<T>(x, y);
        }
    }

    bool operator==(const Figure<T>& other) const override {
        auto triangle = dynamic_cast<const Triangle<T>*>(&other);
        if (!triangle || this->size_ != triangle->size_) {
            return false;
        }
        for (size_t i = 0; i < this->size_; ++i) {
            if (!(this->points_[i] == triangle->points_[i])) {
                return false;
            }
        }
        return true;
    }

    Triangle& operator=(const Triangle& other) {
        if (this != &other) {
            this->size_ = other.size_;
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

    Triangle& operator=(Triangle&& other) noexcept {
        if (this != &other) {
            this->points_ = std::move(other.points_);
            this->size_ = other.size_;
            other.size_ = 0;
        }
        return *this;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Triangle<T>>(*this);
    }
};

#endif