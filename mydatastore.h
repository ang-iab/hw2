#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include <map>
#include "datastore.h"

struct ProductComp
{
    bool operator()(const Product* p1, const Product* p2) const
    {
        return p1->getName() < p2->getName();
    }
};

class MyDataStore: public DataStore
{
public:
    virtual ~MyDataStore();
    virtual void addProduct(Product* p);
    virtual void addUser(User* u);
    virtual std::vector<Product*> search(std::vector<std::string>& terms, int type);
    virtual void dump(std::ostream& ofile);
    std::set<User*> getUser();
    void buy(User& u, Product& p);
private:
    std::map<std::string, std::set<Product*>> productMap_;
    std::set<Product*, ProductComp> product_;
    std::set<User*> user_;
};
#endif