#include "mydatastore.h"
#include "user.h"
#include "util.h"

MyDataStore::~MyDataStore()
{
    // Incomplete: deallocating pointers
    for (std::set<Product*, ProductComp>::iterator it = product_.begin(); it != product_.end(); ++it)
    {
        delete *it;
    }

    for (std::set<User*>::iterator it = user_.begin(); it != user_.end(); ++it)
    {
        delete *it;
    }
}

void MyDataStore::addProduct(Product* p)
{
    const std::set<std::string>& keywords = p->keywords();

    for (std::set<std::string>::iterator it = keywords.begin(); it != keywords.end(); ++it)
    {
        productMap_[*it].insert(p);
    }

    product_.insert(p);
}

void MyDataStore::addUser(User* u)
{
    user_.insert(u);
}

std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type)
{
    std::vector<Product*> resultVec;
    std::set<Product*> resultSet;

    if(terms.empty()) return resultVec;

    if (type) // OR Search (union)
    {
        for (std::string word: terms)
        {
            std::map<std::string, std::set<Product*>>::iterator it = productMap_.find(word);
            
            if (it != productMap_.end()) resultSet = setUnion(resultSet, it->second);
        }
    }
    else // AND Search (intersection)
    {
        std::map<std::string, std::set<Product*>>::iterator it = productMap_.find(terms[0]);
        
        if (it != productMap_.end()) resultSet = productMap_[terms[0]];

        for (std::string word: terms)
        {   
            it = productMap_.find(word);
            if (it != productMap_.end()) resultSet = setIntersection(resultSet, productMap_[word]);
            else
            {
                resultSet.clear();
                break;
            }
        }
    }

    // copy resultSet to resultVec
    for (std::set<Product*>::iterator it = resultSet.begin(); it != resultSet.end(); ++it)
    {
        resultVec.push_back(*it);
    }

    return resultVec;
}

void MyDataStore::dump(std::ostream& ofile)
{
    ofile << "<products>\n";

    for (std::set<Product*>::iterator it = product_.begin(); it != product_.end(); ++it)
    {
        (*it)->dump(ofile);
    }

    ofile << "</products>\n" << "<users>\n";

    for (std::set<User*>::iterator it = user_.begin(); it != user_.end(); ++it)
    {
        (*it)->dump(ofile);
    }

    ofile << "</users>\n";
}

std::set<User*> MyDataStore::getUser()
{
    return user_;
}

void MyDataStore::buy(User& u, Product& p)
{
    Product* pStore;

    if (product_.find(&p) != product_.end())
    {
        pStore = *(product_.find(&p));
        
        if(pStore->getQty() > 0 && pStore->getPrice() <= u.getBalance())
        {
            pStore->subtractQty(1); // In-Stock quantity -1
            u.deductAmount(pStore->getPrice()); // Deduct user's balance
        }
    }
}