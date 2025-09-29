#ifndef MOVIE_H
#define MOVIE_H
#include "product.h"

class Movie: public Product
{ 
public:
    Movie(const std::string category, const std::string name, double price, int qty, 
        std::string genre, std::string rating);
    virtual std::set<std::string> keywords() const;
    virtual std::string displayString() const;
    virtual void dump(std::ostream& os) const;
    double getPrice() const;
    std::string getName() const;
    int getQty() const;
    void subtractQty(int num);
private:
    std::string genre_;
    std::string rating_;
};
#endif