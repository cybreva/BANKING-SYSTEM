#include <string>
class Client
{
private:
    std::string name;
    int account_number;
    std::string pin;
    int balance;

public:
    Client();

    void deposit(int amount);

    void withdraw(int amount);

    void change_pin(std::string new_pin);

    int get_balance() const;
};