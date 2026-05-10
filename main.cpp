#include "bank_account.h"
#include "bank_customer.h"

#include <iostream>
#include <memory>

int main()
{
	auto felix = std::make_shared<Customer>("Felix");
	felix->create_account("Tagesgeld", 5000, 8000, Account_Type::STANDARD);
	std::cout << *felix << std::endl;

	auto grig = std::make_shared<Customer>("Grig");
	std::cout << felix->get_accounts().begin()->second->get_id() << std::endl;
	felix->share_account(0, grig);
	std::cout << *grig;
	std::cout << felix->total_balance();

	/*unsigned Customer::create_account(std::string acc_name, int dispo, int balance, Account_Type a_type, int fee)*/

	felix->create_account("ETF", 15, 80000, Account_Type::SPECIAL, 1);
	std::cout << '\n' << *felix << '\n';
	// new_account->share_account(felix);
	for (auto it = felix->get_accounts().begin(); it != felix->get_accounts().end(); ++it)
	{
		std::cout << *(it->second) << std::endl;
	}

	return 0;
}
