#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H
#include "account_type.h"
#include <iostream>
#include <map>
#include <memory>
#include <string>
class Customer;
//////////////// ENUM CLASS

std::ostream &operator<<(std::ostream &COUT, Account_Type type);
//////////////// END ENUM

class Account : public std::enable_shared_from_this<Account>
{
	unsigned id;
	std::string name;
	int dispo;
	int balance;
	std::map<unsigned, std::weak_ptr<Customer>> owners;
	static unsigned next_id; // in cpp file initialize!
	void validate_owners();

  public:
	Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner);

	virtual ~Account();
	virtual int withdraw(int x);
	int deposit(int x);
	unsigned get_id() const;
	unsigned owner_count() const;
	bool share_account(std::shared_ptr<Customer> new_owner);
	bool remove_owner(unsigned id);
	virtual std::string additional_output() const = 0;
	friend std::ostream &operator<<(std::ostream &COUT, const Account &p);

	// Custom
	int get_balance();
	int get_dispo();
	std::string &get_name();
};

/////////// STANDARD_ACCOUNT
class Standard_Account : public Account
{
  public:
	Standard_Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner);

	std::string additional_output() const;
};

/////////// SPECIAL_ACCOUNT

class Special_Account : public Account
{
	int fee;

  public:
	Special_Account(std::string name, int dispo, int balance, std::shared_ptr<Customer> owner, int fee);
	int withdraw(int x);
	std::string additional_output() const;
};

#endif

