#include "bank_account.h"
#include "bank_customer.h"
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

unsigned Account::next_id = 0;

//////////////// ENUM CLASS

std::ostream &operator<<(std::ostream &COUT, Account_Type type)
{
	if (type == Account_Type::STANDARD)
		COUT << "Standard";
	if (type == Account_Type::SPECIAL)
		COUT << "Special";
	return COUT;
}
//////////////// END ENUM

void Account::validate_owners()
{
	for (auto it = owners.begin(); it != owners.end();)
	{
		if ((it->second).expired())
			it = owners.erase(it);
		else
			++it;
	}
}

Account::Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner)
{
	if (name.empty())
		throw std::runtime_error{"ctor error. name cant be empty"};
	if (dispo <= 0 || dispo >= 10000)
		throw std::runtime_error{"ctor error. invalid dispo range"};
	if (balance < -dispo)
		throw std::runtime_error{"ctor error. invalid balance"};
	if (!owner)
		throw std::runtime_error{"ctor error. no owner is passed"};
	this->name = name;
	this->dispo = dispo;
	this->balance = balance;
	this->owners[id] = owner;
	id = next_id++;
}

Account::~Account()
{
}
int Account::withdraw(int x)
{
	if (x < 0 || balance - x < -dispo)
		throw std::runtime_error{"withdraw amount exceeds dispo limit."};
	balance = balance - x;
	return balance;
}
int Account::deposit(int x)
{
	if (x < 0)
		throw std::runtime_error{"cant deposit negative sum."};
	balance = balance + x;
	return balance;
}
unsigned Account::get_id() const
{
	return id;
}
unsigned Account::owner_count() const
{
	unsigned count{0};
	for (auto it = owners.begin(); it != owners.end(); ++it)
	{
		if ((it->second).expired() == false)
			++count;
	}
	return count;
}
bool Account::share_account(std::shared_ptr<Customer> new_owner)
{
	if (new_owner == nullptr)
		return false;
	auto found = owners.find(new_owner->get_id());
	if (found != owners.end())
		return false;
	owners[new_owner->get_id()] = new_owner;
	return new_owner->add_account(get_id(), shared_from_this());
}
bool Account::remove_owner(unsigned id)
{
	if (owners.size() == 1)
		return false;
	auto owner = owners.find(id);
	if (owner == owners.end())
		return false;
	owners.erase(owner);
	return true;
	// TODO delete this object from id_customer list
}

std::ostream &operator<<(std::ostream &COUT, const Account &p)
{
	COUT << '[' << p.name << ", " << p.additional_output() << ", " << p.balance << ", " << p.dispo << ", {";
	bool first = true;
	for (auto it = p.owners.begin(); it != p.owners.end(); ++it)
	{

		if (auto valid_customer = it->second.lock())
		{
			if (!first)
				COUT << ", ";
			COUT << '[' << valid_customer->get_name() << ", " << valid_customer->total_balance() << ']';
			first = false;
		}
	}
	COUT << "}, " << p.owner_count() << ']';
	return COUT;
}
// Custom
int Account::get_balance()
{
	return balance;
}
int Account::get_dispo()
{
	return dispo;
}
std::string &Account::get_name()
{
	return name;
}
/////////// STANDARD_ACCOUNT
Standard_Account::Standard_Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner)
	: Account(name, dispo, balance, owner)
{
}

std::string Standard_Account::additional_output() const
{
	return "Standard";
}
/////////// SPECIAL_ACCOUNT
Special_Account::Special_Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner, int fee)
	: Account(name, dispo, balance, owner)
{
	if (fee <= 0)
		throw std::runtime_error{"special_account: fee cant be <= 0."};
	this->fee = fee;
}

int Special_Account::withdraw(int x)
{
	int withdraw_amount = x + fee;
	if (get_balance() - withdraw_amount < -get_dispo())
		throw std::runtime_error{"special_account withdraw failed."};
	Account::withdraw(withdraw_amount);
	return get_balance();
}
std::string Special_Account::additional_output() const
{
	return "Special";
}

