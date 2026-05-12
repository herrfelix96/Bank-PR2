#include "bank_owner.h"
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>

Bank_Owner::Bank_Owner(std::string name)
{
	if (name.empty())
		throw std::runtime_error{"Bank_Owner Ctor name cant be empty."};
	this->name = name;
}

bool Bank_Owner::create_bank(std::string name)
{
	if (bank)
		return false;
	bank = std::make_unique<Bank>(name);
	return true;
}

bool Bank_Owner::transfer_bank(Bank_Owner &target)
{
	if (!(bank) || target.has_bank())
		return false;
	return target.add_bank(bank);
}
const std::map<unsigned, std::shared_ptr<Customer>> &Bank_Owner::get_customers() const
{
	if (!bank)
		throw std::runtime_error{"Bank_Owner get_customer() failed."};
	return bank->get_customers();
}
void Bank_Owner::create_customer(std::string name, std::string acc_name, int dispo, int balance, Account_Type a_type,
								 int fee)
{
	if (!bank)
		throw std::runtime_error{"Bank_Owner create_cusomter() failed. No bank exists."};
	bank->create_customer(name, acc_name, dispo, balance, a_type, fee);
}
std::ostream &operator<<(std::ostream &COUT, const Bank_Owner &bo)
{
	COUT << '[' << bo.name;
	if (bo.bank)
		COUT << ", " << *(bo.bank);
	COUT << ']';
	return COUT;
}

// Custom

bool Bank_Owner::has_bank() const
{
	return bank != nullptr;
}
bool Bank_Owner::add_bank(std::unique_ptr<Bank> &new_bank)
{
	if (!bank)
	{
		bank = std::move(new_bank);
		return true;
	}
	return false;
}
