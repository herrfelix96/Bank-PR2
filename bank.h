#ifndef BANK_H
#define BANK_H
#include "bank_customer.h"
#include <iostream>
#include <map>
#include <memory>
#include <string>

class Bank
{
	std::string name;
	std::map<unsigned, std::shared_ptr<Customer>> customers;

  public:
	Bank(std::string name);
	const std::map<unsigned, std::shared_ptr<Customer>> &get_customers() const;
	void create_customer(std::string name, std::string acc_name, int dispo, int balance,
						 Account_Type a_type = Account_Type::STANDARD, int fee = 0);
	friend std::ostream &operator<<(std::ostream &COUT, const Bank &b);
};

#endif
