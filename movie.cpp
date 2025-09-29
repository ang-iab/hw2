#include "movie.h"
#include "util.h"

Movie::Movie(const std::string category, const std::string name, double price, int qty, 
    std::string genre, std::string rating): Product(category, name, price, qty), genre_(genre), rating_(rating)
{

}

std::set<std::string> Movie:: keywords() const
{
    std::set<std::string> keywordsSet = parseStringToWords(name_);
    keywordsSet.insert(convToLower(genre_));

    return keywordsSet;
}

std::string Movie:: displayString() const
{
    std::string info = name_;
    
    info += "\nGenre: " + genre_ + " Rating: " + rating_;
    info += "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left.";

    return info;
}

void Movie::dump(std::ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << genre_ << "\n" << rating_ << std::endl;
}

double Movie::getPrice() const
{
    return price_;
}

std::string Movie::getName() const
{
    return name_;
}

int Movie::getQty() const
{
    return qty_;
}

void Movie::subtractQty(int num)
{
    qty_ -= num;
}