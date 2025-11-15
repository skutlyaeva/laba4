#ifndef FIGURE_H
#define FIGURE_H

#include "point.h"
#include <memory>
#include <iostream>

template <Scalar T>
class Figure {
protected:
    std::unique_ptr<Point<T>[]> points_;
    std::size_t size_ = 0;
    
public:
    virtual ~Figure() = default;
    
    virtual double getArea() const = 0;
    virtual Point<T> getCenter() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;
    
    virtual operator double() const {
        return getArea();
    }
    
    std::size_t getSize() const {
        return size_;
    }
    
    std::shared_ptr<Point<T>[]> getPoints() const {
        if (!points_ || size_ == 0) {
            return nullptr;
        }
        
        auto copy = std::shared_ptr<Point<T>[]>(new Point<T>[size_]);
        for (std::size_t i = 0; i < size_; ++i) {
            copy[i] = points_[i];
        }
        return copy;
    }
    
    friend std::istream& operator>>(std::istream& is, Figure& figure) {
        figure.read(is);
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Figure& figure) {
        figure.print(os);
        return os;
    }
};

#endif