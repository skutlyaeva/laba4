#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <cmath>
#include <iostream>
#include <memory>
#include "figure.h"

template <Scalar T>
class Rectangle : public Figure<T> {
private: 
    T width_;
    T height_;
    
public:
    Rectangle(const Point<T>& point, T width, T height) : width_(width), height_(height) {
        this->size_ = 4; 
        this->points_ = std::make_unique<Point<T>[]>(4); 
        this->points_[0] = Point<T>(point.x(), point.y());
        this->points_[1] = Point<T>(point.x() + width, point.y());
        this->points_[2] = Point<T>(point.x() + width, point.y() + height);
        this->points_[3] = Point<T>(point.x(), point.y() + height);
    }

    Rectangle() : width_(0), height_(0) {
        this->size_ = 0;
    }

    Rectangle(const Rectangle& other) : width_(other.width_), height_(other.height_) {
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
        return width_ * height_;
    }

    void print(std::ostream& os) const override {
        os << "Rectangle: ";
        for (size_t i = 0; i < this->size_; ++i) {
            os << this->points_[i];
            if (i < this->size_ - 1) os << " ";
        }
        os << " - Area = " << getArea();
        os << " - Center: " << getCenter();
    }

    void read(std::istream& is) override {
        this->size_ = 4;
        this->points_ = std::make_unique<Point<T>[]>(4);
        
        T point_x, point_y, width, height;
        is >> point_x >> point_y >> width >> height;
        
        Point<T> point(point_x, point_y);
        this->width_ = width;
        this->height_ = height;
        
        this->points_[0] = Point<T>(point.x(), point.y());
        this->points_[1] = Point<T>(point.x() + width, point.y());
        this->points_[2] = Point<T>(point.x() + width, point.y() + height);
        this->points_[3] = Point<T>(point.x(), point.y() + height);
    }

    bool operator==(const Figure<T>& other) const override {
        auto rectangle = dynamic_cast<const Rectangle<T>*>(&other);
        if (!rectangle || this->size_ != rectangle->size_ || 
            this->width_ != rectangle->width_ || this->height_ != rectangle->height_) {
            return false;
        }
        for (size_t i = 0; i < this->size_; ++i) {
            if (!(this->points_[i] == rectangle->points_[i])) {
                return false;
            }
        }
        return true;
    }

    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) {
            this->size_ = other.size_;
            this->width_ = other.width_;
            this->height_ = other.height_;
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

    Rectangle& operator=(Rectangle&& other) noexcept {
        if (this != &other) {
            this->points_ = std::move(other.points_);
            this->size_ = other.size_;
            this->width_ = other.width_;
            this->height_ = other.height_;
            other.size_ = 0;
            other.width_ = 0;
            other.height_ = 0;
        }
        return *this;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Rectangle<T>>(*this);
    }
};

#endif