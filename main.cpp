#include <iostream>
#include <random>
#include <vector>

int getRandom() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 999999999);
    return dist(gen);
}
int randomIndex(int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, max - 1);
    return dist(gen);
}


class Account{
    public:
    std::string name;
    private:
    int account_num=getRandom();
    public:
    float balance;
    Account(std::string n, float b) {
        name=n;
        balance=b;
    }
    void get_money(float amount){
        balance+=amount;
    }
    float show_money(){
        return balance;
    }
    void give_money_to(Account&other, float amount){
        if (balance>=amount){
            balance-=amount;
            other.get_money(amount);
        }
        else {
            std::cout<<"Not enough money :( \n";
        }
    }
};


int main() {
    Account joey("Joey", 15.0);
    Account ross("Ross", 500.0);
    Account chandler("Chandler", 250.0);
    Account rachel("Rachel", 100.0);
    Account phoebe("Phoebe", 100.0);
    Account monica("Monica", 100.0);

    std::vector<Account*> accounts = {
        &joey, &ross, &chandler, &rachel, &phoebe, &monica
    };

    for (int i = 0; i < 100; i++) {
        int idx = randomIndex(accounts.size());
        Account* selected = accounts[idx];

        bool giveMoney = randomIndex(2) == 0;

        if (giveMoney) {
            selected->get_money(10);
        } else {
            int otherIdx = randomIndex(accounts.size());
            while (otherIdx == idx) {
                otherIdx = randomIndex(accounts.size());
            }
            Account* other = accounts[otherIdx];
            selected->give_money_to(*other, 10);
        }
    }

    for (auto acc : accounts) {
        std::cout << acc->name << " has $" << acc->show_money() << "\n";
    }

    return 0;
}
