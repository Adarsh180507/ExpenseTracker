#pragma once
#include <string>
class Expense {
	private:
		double amount;
		int id;
		std::string description;
		std::string name;
	public:
		Expense(int id,int amount,const std::string& name,const std::string &description): id(id),amount(amount),name(name),description(description) {

		}
		int getAmount() const {
			return amount;
		}
		void setAmount(int amount) {
			this->amount = amount;

		}
		int getId() const {
			return id;
		}
		void setId(int id) {
			this->id = id;
		}
		std::string getName() const {
			return name;
		}
		void setName(const std::string& name){
			this->name = name;
		}	
		std::string getDescription() const {
			return description;
		}
		void setDescription(const std::string& description){
			this->description = description;
		}	 	
};




