#include "bank_account.h"
#include "bank_customer.h"
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>

unsigned Customer::next_id = 0;

Customer::Customer(std::string name)
{
	if (name.empty())
		throw std::runtime_error{"Customer Ctor: name is empty."};
	this->name = name;
	id = next_id++;
}
unsigned Customer::create_account(std::string acc_name, int dispo, int balance, Account_Type a_type, int fee)
{
	std::shared_ptr<Account> new_account;
	if (a_type == Account_Type::STANDARD)
		new_account = std::make_shared<Standard_Account>(acc_name, dispo, balance, shared_from_this());
	else if (a_type == Account_Type::SPECIAL)
		new_account = std::make_shared<Special_Account>(acc_name, dispo, balance, shared_from_this(), fee);
	accounts[new_account->get_id()] = new_account;
	return new_account->get_id();
}
int Customer::total_balance() const
{
	return std::accumulate(accounts.begin(), accounts.end(), 0,
						   [](int sum, const auto &account) { return sum + account.second->get_balance(); });
}
unsigned Customer::get_id() const
{
	return id;
}
const std::string &Customer::get_name() const
{
	return name;
}
const std::map<unsigned, std::shared_ptr<Account>> &Customer::get_accounts() const
{
	return accounts;
}
bool Customer::share_account(unsigned aid, std::shared_ptr<Customer> new_owner)
{
	auto found = accounts.find(aid);
	if (found != accounts.end())
		return found->second->share_account(new_owner);
	return false;
}
bool Customer::transfer(int amount, unsigned source_id, std::shared_ptr<Customer> target, unsigned target_id)
{
	if (source_id == target_id)
		throw std::runtime_error{"transfer method failed. same ID."};
	auto found_source = accounts.find(source_id);
	auto found_target = target->get_accounts().find(target_id);
	
	if (found_source != accounts.end() && found_target != target->get_accounts().end())
	{
		if (amount > found_source->second->get_balance() + found_source->second->get_dispo() || amount <= 0) //Dispo is a negative number, so -(-) == +
			return false;
		found_source->second->withdraw(amount);
		found_target->second->deposit(amount);
		return true;
	}
	return false;
}
std::ostream &operator<<(std::ostream &COUT, const Customer &p)
{
	COUT << '[' << p.get_name() << ", {";
	auto accounts = p.get_accounts();
	bool first = true;
	for (auto it = accounts.begin(); it != accounts.end(); ++it)
	{
		if (!first)
			COUT << ", ";
		COUT << '[' << it->second->get_name() << ", " << it->second->owner_count() << ']';
		first = false;
	}
	COUT << "}, " << p.total_balance() << ']';
	return COUT;
}

// Custom

bool Customer::add_account(unsigned new_id, std::shared_ptr<Account> new_account)
{
	auto found = accounts.find(new_id);
	if (found != accounts.end())
		return false;
	accounts[new_id] = new_account;
	return true;
}
bool Customer::delete_account(unsigned account_id)
{
	auto found_account = accounts.find(account_id);
	if (found_account == accounts.end())
		return false;
	accounts.erase(found_account);
	return true;
}

//////////////// ENUM OVERLOAD

std::ostream &operator<<(std::ostream &COUT, Account_Type type)
{
	if (type == Account_Type::STANDARD)
		COUT << "Standard";
	if (type == Account_Type::SPECIAL)
		COUT << "Special";
	return COUT;
}
//////////////// END ENUM
