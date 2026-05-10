#ifndef BANK_CUSTOMER_H
#define BANK_CUSTOMER_H
#include "account_type.h"
#include <iostream>
#include <map>
#include <memory>
class Account;

class Customer : public std::enable_shared_from_this<Customer>
{
	unsigned id;
	std::string name;
	std::map<unsigned, std::shared_ptr<Account>> accounts;
	static unsigned next_id;

  public:
	Customer(std::string name);
	unsigned create_account(std::string acc_name, int dispo, int balance, Account_Type a_type = Account_Type::STANDARD,
							int fee = 0);
	int total_balance() const;
	unsigned get_id() const;
	const std::string &get_name() const;
	const std::map<unsigned, std::shared_ptr<Account>> &get_accounts() const;
	bool share_account(unsigned aid, std::shared_ptr<Customer> new_owner);
	bool transfer(int amount, unsigned source_id, std::shared_ptr<Customer> target, unsigned target_id);
	friend std::ostream &operator<<(std::ostream &COUT, const Customer &p);
	// Custom
	bool add_account(unsigned new_id, std::shared_ptr<Account> new_account);
};

#endif
