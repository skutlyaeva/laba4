#include <iostream>
#include <memory>
#include "array.h"
#include "triangle.h"
#include "square.h"
#include "rectangle.h"

int main() {
    Triangle<int> triangle({0, 0}, {4, 0}, {2, 3});
    Square<int> square({1, 1}, 3);
    Rectangle<int> rectangle({2, 2}, 4, 2);

    std::cout << "Triangle: ";
    triangle.print(std::cout);
    std::cout << std::endl;

    std::cout << "Square: ";
    square.print(std::cout);
    std::cout << std::endl;

    std::cout << "Rectangle: ";
    rectangle.print(std::cout);
    std::cout << std::endl;

    std::cout << std::endl;

    Array<std::shared_ptr<Figure<int>>> array;
    array.add(std::make_shared<Triangle<int>>(triangle));
    array.add(std::make_shared<Square<int>>(square));
    array.add(std::make_shared<Rectangle<int>>(rectangle));

    std::cout << "All figures in array:" << std::endl;
    for (size_t i = 0; i < array.getSize(); ++i) {
        std::cout << "Figure " << i + 1 << ": ";
        array[i]->print(std::cout);
        std::cout << std::endl;
    }

    double totalArea = 0;
    for (size_t i = 0; i < array.getSize(); ++i) {
        totalArea += static_cast<double>(*array[i]);
    }
    std::cout << "Total area: " << totalArea << std::endl;

    std::cout << std::endl;

    std::shared_ptr<Figure<int>> figure = array[1];
    std::cout << "Figure at index 1: ";
    figure->print(std::cout);
    std::cout << std::endl;
    std::cout << "Area: " << static_cast<double>(*figure) << std::endl;

    std::cout << std::endl;

    std::cout << "Removing figure at index 0..." << std::endl;
    array.remove(0);
    std::cout << "Array size after removal: " << array.getSize() << std::endl;
    
    std::cout << "Remaining figures:" << std::endl;
    for (size_t i = 0; i < array.getSize(); ++i) {
        std::cout << "Figure " << i + 1 << ": ";
        array[i]->print(std::cout);
        std::cout << std::endl;
    }

    totalArea = 0;
    for (size_t i = 0; i < array.getSize(); ++i) {
        totalArea += static_cast<double>(*array[i]);
    }
    std::cout << "Total area after removal: " << totalArea << std::endl;

    std::cout << std::endl;

    std::cout << "=== Array<Square<int>> demonstration ===" << std::endl;
    Array<Square<int>> squareArray;
    squareArray.add(Square<int>({0, 0}, 2));
    squareArray.add(Square<int>({5, 5}, 3));
    squareArray.add(Square<int>({10, 10}, 4));

    std::cout << "Squares in array:" << std::endl;
    for (size_t i = 0; i < squareArray.getSize(); ++i) {
        std::cout << "Square " << i + 1 << ": ";
        squareArray[i].print(std::cout);
        std::cout << std::endl;
    }

    double squareArea = 0;
    for (size_t i = 0; i < squareArray.getSize(); ++i) {
        squareArea += static_cast<double>(squareArray[i]);
    }
    std::cout << "Total squares area: " << squareArea << std::endl;

    return 0;
}