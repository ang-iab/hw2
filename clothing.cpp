#include "clothing.h"
#include "util.h"

Clothing::Clothing(const std::string category, const std::string name, double price, int qty, 
    std::string size, std::string brand): Product(category, name, price, qty), size_(size), brand_(brand)
{

}

std::set<std::string> Clothing:: keywords() const
{
    std::set<std::string> keywordsSet = parseStringToWords(name_ + " " + brand_);
    keywordsSet.insert(convToLower(size_));
    
    return keywordsSet;
}

std::string Clothing:: displayString() const
{
    std::string info = name_;
    
    info += "\nSize: " + size_ + " Brand: " + brand_;
    info += "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left.";

    return info;
}

void Clothing::dump(std::ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << size_ << "\n" << brand_ << std::endl;
}

double Clothing::getPrice() const
{
    return price_;
}

std::string Clothing::getName() const
{
    return name_;
}

int Clothing::getQty() const
{
    return qty_;
}

void Clothing::subtractQty(int num)
{
    qty_ -= num;
}