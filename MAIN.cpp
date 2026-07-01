#include <iostream>
#include <vector>
#include <string>

#include "include/client.h"
#include "include/banker.h"
#include "include/database.h"
#include "include/banking.h"
#include "include/history.h"
#include "include/authentication.h"
#include "include/utils.h"

int main()
{
    show_welcome_screen();
    pause();
    clear_screen();

    std::vector<Client> clients = load_clients();
    std::vector<Banker> bankers = load_bankers();

    if (bankers.empty())
    {
        std::cout << "No banker records were found. Please add entries to data/database_bankers.csv.\n";
    }

    bool running = true;

    while (running)
    {
        clear_screen();
        show_welcome_screen();

        const int choice = show_main_menu();

        switch (choice)
        {
            case 1:  // Banker Login
            {
                int remaining_attempts = MAX_LOGIN_ATTEMPTS;
                bool logged_in = false;
                Banker banker;

                while (remaining_attempts > 0 && !logged_in)
                {
                    int banker_id = read_int("Banker ID: ", 1, 1000000);
                    std::string password = read_string("Password: ");

                    if (authenticate_banker(bankers, banker_id, password, banker))
                    {
                        logged_in = true;
                        std::cout << "\nWelcome Banker " << banker.name << "!\n";
                        pause();

                        bool banker_session = true;
                        while (banker_session)
                        {
                            clear_screen();
                            std::cout << "\n=== BANKER DASHBOARD ===\n";
                            std::cout << "1. Create New Customer\n";
                            std::cout << "2. Delete Customer\n";
                            std::cout << "3. Search Customer\n";
                            std::cout << "4. Edit Customer\n";
                            std::cout << "5. View All Customers\n";
                            std::cout << "6. Reset Customer PIN\n";
                            std::cout << "7. Deposit into Customer Account\n";
                            std::cout << "8. Withdraw from Customer Account\n";
                            std::cout << "9. Logout\n";
                            std::cout << "========================\n";

                            const int banker_choice = read_int("Choose an option: ", 1, 9);

                            switch (banker_choice)
                            {
                                case 1:
                                {
                                    std::string name = read_string("Customer Name: ");
                                    if (!is_valid_name(name))
                                    {
                                        std::cout << "Invalid customer name.\n";
                                        pause();
                                        break;
                                    }

                                    int initial_balance = read_int("Initial Balance: ", 0, 1000000000);
                                    std::string pin = read_pin("PIN (4 digits): ");

                                    Client new_client;
                                    if (create_client(clients, name, pin, initial_balance, new_client))
                                    {
                                        save_clients(clients);
                                        std::cout << "Customer created successfully. Account Number: "
                                                  << new_client.account_number << "\n";
                                    }
                                    else
                                    {
                                        std::cout << "Unable to create customer.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 2:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    if (delete_client(clients, account_number))
                                    {
                                        save_clients(clients);
                                        std::cout << "Customer deleted successfully.\n";
                                    }
                                    else
                                    {
                                        std::cout << "Customer not found.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 3:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    Client found;
                                    if (find_client(clients, account_number, found))
                                    {
                                        std::cout << "Name: " << found.name << "\n";
                                        std::cout << "Account Number: " << found.account_number << "\n";
                                        std::cout << "Balance: " << found.balance << "\n";
                                    }
                                    else
                                    {
                                        std::cout << "Customer not found.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 4:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    Client found;
                                    if (!find_client(clients, account_number, found))
                                    {
                                        std::cout << "Customer not found.\n";
                                        pause();
                                        break;
                                    }

                                    std::string new_name = read_string("New Name (leave blank to keep current): ");
                                    if (!new_name.empty())
                                    {
                                        if (!is_valid_name(new_name))
                                        {
                                            std::cout << "Invalid name.\n";
                                            pause();
                                            break;
                                        }
                                        update_client_name(clients, account_number, new_name);
                                    }

                                    int new_balance = read_int("New Balance (enter 0 to keep current): ", 0, 1000000000);
                                    if (new_balance > 0)
                                    {
                                        update_client_balance(clients, account_number, new_balance);
                                    }

                                    save_clients(clients);
                                    std::cout << "Customer updated successfully.\n";
                                    pause();
                                    break;
                                }
                                case 5:
                                {
                                    if (clients.empty())
                                    {
                                        std::cout << "No customers available.\n";
                                    }
                                    else
                                    {
                                        std::cout << "\n=== ALL CUSTOMERS ===\n";
                                        for (const auto& client : clients)
                                        {
                                            std::cout << client.account_number << " | " << client.name
                                                      << " | Balance: " << client.balance << "\n";
                                        }
                                    }
                                    pause();
                                    break;
                                }
                                case 6:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    std::string new_pin = read_pin("New PIN (4 digits): ");
                                    if (reset_client_pin(clients, account_number, new_pin))
                                    {
                                        save_clients(clients);
                                        std::cout << "PIN reset successfully.\n";
                                    }
                                    else
                                    {
                                        std::cout << "Customer not found.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 7:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    int amount = read_int("Deposit Amount: ", 1, 1000000000);
                                    if (deposit(clients, account_number, amount))
                                    {
                                        save_clients(clients);
                                        std::cout << "Deposit completed.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 8:
                                {
                                    int account_number = read_int("Account Number: ", 1, 1000000);
                                    int amount = read_int("Withdrawal Amount: ", 1, 1000000000);
                                    if (withdraw(clients, account_number, amount))
                                    {
                                        save_clients(clients);
                                        std::cout << "Withdrawal completed.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 9:
                                {
                                    banker_session = false;
                                    std::cout << "Logged out.\n";
                                    pause();
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        remaining_attempts--;
                        if (remaining_attempts > 0)
                        {
                            std::cout << "Invalid credentials.\nAttempts Remaining: " << remaining_attempts << "\n";
                        }
                        else
                        {
                            std::cout << "Too many failed attempts.\nReturning to Main Menu...\n";
                            pause();
                        }
                    }
                }
                break;
            }
            case 2:  // Customer Login
            {
                int remaining_attempts = MAX_LOGIN_ATTEMPTS;
                bool logged_in = false;
                Client current_client;

                while (remaining_attempts > 0 && !logged_in)
                {
                    int account_number = read_int("Account Number: ", 1, 1000000);
                    std::string pin = read_pin("PIN (4 digits): ");

                    if (authenticate_customer(clients, account_number, pin, current_client))
                    {
                        logged_in = true;
                        std::cout << "\nWelcome back, " << current_client.name << "!\n";
                        pause();

                        bool customer_session = true;
                        while (customer_session)
                        {
                            clear_screen();
                            std::cout << "\n=== CUSTOMER DASHBOARD ===\n";
                            std::cout << "1. Check Balance\n";
                            std::cout << "2. Deposit Money\n";
                            std::cout << "3. Withdraw Money\n";
                            std::cout << "4. Change PIN\n";
                            std::cout << "5. View Transaction History\n";
                            std::cout << "6. Transfer Money\n";
                            std::cout << "7. Logout\n";
                            std::cout << "========================\n";

                            const int customer_choice = read_int("Choose an option: ", 1, 7);

                            switch (customer_choice)
                            {
                                case 1:
                                {
                                    std::cout << "Current balance: " << check_balance(current_client) << "\n";
                                    pause();
                                    break;
                                }
                                case 2:
                                {
                                    int amount = read_int("Deposit Amount: ", 1, 1000000000);
                                    if (deposit(clients, current_client.account_number, amount))
                                    {
                                        save_clients(clients);
                                        if (find_client(clients, current_client.account_number, current_client))
                                        {
                                            std::cout << "Deposit successful.\n";
                                        }
                                    }
                                    pause();
                                    break;
                                }
                                case 3:
                                {
                                    int amount = read_int("Withdrawal Amount: ", 1, 1000000000);
                                    if (withdraw(clients, current_client.account_number, amount))
                                    {
                                        save_clients(clients);
                                        if (find_client(clients, current_client.account_number, current_client))
                                        {
                                            std::cout << "Withdrawal successful.\n";
                                        }
                                    }
                                    pause();
                                    break;
                                }
                                case 4:
                                {
                                    std::string old_pin = read_pin("Current PIN: ");
                                    std::string new_pin = read_pin("New PIN (4 digits): ");
                                    if (change_pin(clients, current_client.account_number, old_pin, new_pin))
                                    {
                                        save_clients(clients);
                                        current_client.pin = new_pin;
                                        std::cout << "PIN changed successfully.\n";
                                    }
                                    pause();
                                    break;
                                }
                                case 5:
                                {
                                    show_history(current_client.account_number);
                                    pause();
                                    break;
                                }
                                case 6:
                                {
                                    int recipient_account = read_int("Recipient Account Number: ", 1, 1000000);
                                    int amount = read_int("Transfer Amount: ", 1, 1000000000);
                                    if (transfer(clients, current_client.account_number, recipient_account, amount))
                                    {
                                        save_clients(clients);
                                        if (find_client(clients, current_client.account_number, current_client))
                                        {
                                            std::cout << "Transfer successful.\n";
                                        }
                                    }
                                    pause();
                                    break;
                                }
                                case 7:
                                {
                                    customer_session = false;
                                    std::cout << "Logged out.\n";
                                    pause();
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        remaining_attempts--;
                        if (remaining_attempts > 0)
                        {
                            std::cout << "Invalid credentials.\nAttempts Remaining: " << remaining_attempts << "\n";
                        }
                        else
                        {
                            std::cout << "Too many failed attempts.\nReturning to Main Menu...\n";
                            pause();
                        }
                    }
                }
                break;
            }
            case 3:  // Exit
            {
                save_clients(clients);
                std::cout << "Thank you for using the Bank Management System.\n";
                running = false;
                break;
            }
            default:
            {
                std::cout << "Invalid choice.\n";
                pause();
                break;
            }
        }
    }

    return 0;
}
