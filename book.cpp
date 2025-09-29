#include "book.h"
#include "util.h"

Book::Book(const std::string category, const std::string name, double price, int qty, 
    std::string ISBN, std::string author): Product(category, name, price, qty), ISBN_(ISBN), author_(author)
{

}

std::set<std::string> Book:: keywords() const
{
    std::set<std::string> keywordsSet = parseStringToWords(name_ + " " + author_);
    keywordsSet.insert(convToLower(ISBN_));
    
    return keywordsSet;
}

std::string Book:: displayString() const
{
    std::string info = name_;
    
    info += "\nAuthor: " + author_ + " ISBN: " + ISBN_;
    info += "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left.";

    return info;
}

void Book::dump(std::ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << ISBN_ << "\n" << author_ << std::endl;
}

double Book::getPrice() const
{
    return price_;
}

std::string Book::getName() const
{
    return name_;
}

int Book::getQty() const
{
    return qty_;
}

void Book::subtractQty(int num)
{
    qty_ -= num;
}