#include <iostream>
#include <string>
class Account {
protected: std::string id; double balance;
public:
    explicit Account(const std::string& s):id(s),balance(0) {}
    virtual ~Account() {}
    virtual void deposit(double amount)=0;
    virtual void withdraw(double amount)=0;
    virtual void show() const { std::cout << id << " balance=" << balance; }
};
class SavingsAccount : public Account {
public:
    explicit SavingsAccount(const std::string& s):Account(s) {}
    void deposit(double a) override { if (a>0) balance+=a; }
    void withdraw(double a) override { if (a>0 && a<=balance) balance-=a; }
};
class CreditAccount : public Account {
    double credit;
public:
    CreditAccount(const std::string& s,double limit):Account(s),credit(limit) {}
    void deposit(double a) override { if (a>0) balance+=a; }
    void withdraw(double a) override { if (a>0 && a<=balance+credit) balance-=a; }
    void show() const override { Account::show(); std::cout << " available=" << balance+credit; }
};
int main() {
    SavingsAccount s("S001"); CreditAccount c("C001",10000);
    Account* accounts[]={&s,&c}; accounts[0]->deposit(5000); accounts[1]->withdraw(2000);
    for (Account* account:accounts) { account->show(); std::cout << '\n'; }
}
