#include "bank.h"
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>

Bank::Bank(std::string name)
{
	if (name.empty())
		throw std::runtime_error{"Bank Ctor name cant be empty."};
	this->name = name;
}

const std::map<unsigned, std::shared_ptr<Customer>> &Bank::get_customers() const
{
	return customers;
}
void Bank::create_customer(std::string name, std::string acc_name, int dispo, int balance, Account_Type a_type, int fee)
{
	std::shared_ptr<Customer> new_customer = std::make_shared<Customer>(name);
	new_customer->create_account(acc_name, dispo, balance, a_type, fee);
	customers[new_customer->get_id()] = new_customer;
}
std::ostream &operator<<(std::ostream &COUT, const Bank &b)
{
	COUT << '[' << b.name << ", {";
	bool first{true};
	for (auto it = b.customers.begin(); it != b.customers.end(); ++it)
	{
		if (!first)
			COUT << ", ";
		COUT << *(it->second);
		first = false;
	}
	COUT << "}]";
	return COUT;
}

