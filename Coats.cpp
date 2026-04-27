#include "Coats.h"

#include <iostream>
#include <vector>
#include <sstream>
Coats::Coats(int size=0, int price=0, int quantity=0, std::string colour="", std::string photograph=""): size(size),
                                                                                                         price(price),
                                                                                                         quantity(quantity),
                                                                                                         colour(std::move(colour)),
                                                                                                         photograph(std::move(photograph)) {}
//Getters
int Coats::getSize1() const{
    return this -> size;
}

int Coats::getPrice() const {
    return this -> price;
}

int Coats::getQuantity() const {
    return this -> quantity;
}

std::string Coats::getColour() const {
    return this -> colour;
}

std::string Coats::getPhotographing() const {
    return this -> photograph;
}

//Setters
void Coats::setQuantity(int quantity) {
    this -> quantity = quantity;
}

void Coats::setSize(int size) {
    this -> size = size;
}

void Coats::setPrice(int price) {
    this -> price = price;
}

void Coats::setColour(std::string colour) {
    this -> colour = std::move(colour);
}

void Coats::setPhotographing(std::string photograph) {
    this -> photograph = std::move(photograph);
}

Coats& Coats::operator=(Coats other) {
    this -> size = other.size;
    this -> price = other.price;
    this -> quantity = other.quantity;
    this -> colour = std::move(other.colour);
    this -> photograph = std::move(other.photograph);
    return *this;
}

bool Coats::operator==(Coats const &other) const{
    return this -> size == other.size && this -> price == other.price && this ->quantity == other.quantity && this->colour == other.colour && this -> photograph == other.photograph;
}

std::ostream& operator<<(std::ostream &os, const Coats &coats) {
    os << coats.size <<","<< coats.price << "," << coats.quantity << "," << coats.colour << "," << coats.photograph;
    return os;
}

std::istream& operator>>(std::istream& in, Coats& coat) {
    std::string line;
    if (!std::getline(in, line))
        return in;

    std::stringstream ss(line);
    std::string sizeStr, priceStr, quantityStr, colour, photo;

    if (!std::getline(ss, sizeStr, ',')) return in;
    if (!std::getline(ss, priceStr, ',')) return in;
    if (!std::getline(ss, quantityStr, ',')) return in;
    if (!std::getline(ss, colour, ',')) return in;
    if (!std::getline(ss, photo)) return in;

    try {
        int size = std::stoi(sizeStr);
        int price = std::stoi(priceStr);
        int quantity = std::stoi(quantityStr);
        coat = Coats(size, price, quantity, colour, photo);
    } catch (const std::invalid_argument& e) {
        std::cerr << "Invalid argument in line: " << line << "\n";
    } catch (const std::out_of_range& e) {
        std::cerr << "Out-of-range value in line: " << line << "\n";
    }

    return in;
}

