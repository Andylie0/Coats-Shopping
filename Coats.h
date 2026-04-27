

#ifndef COATS_H
#define COATS_H
#include <string>


class Coats {
private:
    int size, price, quantity;
    std::string colour, photograph;
public:
    Coats() = default;
    Coats(int size, int price, int quantity, std::string colour, std::string photograph);
    int getSize1() const;
    int getPrice() const;
    int getQuantity() const;
    std::string getColour() const;
    std::string getPhotographing() const;

    void setSize(int size) ;
    void setPrice(int price) ;
    void setQuantity(int quantity) ;
    void setColour(std::string colour);
    void setPhotographing(std::string photograph);

    Coats& operator=(Coats other);
    bool operator==(Coats const &other ) const;
    bool operator<(Coats const &other) const;
    friend std::ostream& operator<<(std::ostream &os, const Coats &coats);
    friend std::istream& operator>>(std::istream &is, Coats &coats);

};

#endif //COATS_H
