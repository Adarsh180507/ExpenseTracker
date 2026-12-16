#include <iostream>
#include "Expense.hpp"
#include "FileHandling.hpp"
#include <map>

int main(int argc,char* argv[])
{
	std::vector<Expense> list;

	if(argc < 2) std::cout  << "Please enter sufficient information about the expense." << std::endl;
	else {
		std::string command = argv[1];
		loadFile(list);
		if(command=="add"){
			if(argc == 5) {
				int id;
				if(list.size() == 0) id = 1;
				else id = list.back().getId() + 1;
				int amount = std::stoi(argv[2]);
				std::string name = argv[3];
				std::string description = argv[4];
				list.emplace_back(id,amount,name,description);
				saveFile(list);
			}
			else std::cout << "Please Enter valid command" << std::endl;
		}
		else if(command == "list"){
			if(list.size() == 0) std::cout << "You have no expense right now . Congrats 👌🏻"<< std::endl;
			else {
				for(const Expense& e : list){
					std::cout << "You have a expense with Id " << e.getId() << " for " << e.getName() << " with amount " << e.getAmount() << " with a description of the expense " << e.getDescription() << std::endl;
				}
			}
		}
		else if(command == "delete"){
			std::cout << "Enter the id of the expense you want to delete " << std::endl;
			int input;
			std::cin >> input;
			bool f = false;
			for(int i = 0 ; i < list.size();i++){
				if(list[i].getId() == input) {
					list.erase(list.begin()+i);
					saveFile(list);
					f = true;
					break;
				}
			}
			if(!f) std::cout << "Please enter a valid Id. Use list command to see the expenses and thier corresponding Ids." << std::endl;
		}
		else if(command == "modify"){
			if(argc == 3){
				bool f = false;
				int index = std::stoi(argv[2]);
				for(int i = 0;i<list.size();i++){
					if(list[i].getId() == index){
						f = true;
						std::cout << "Press 1 to change the name . 2 to change the expense amount Or 3 to change the description of the expense" << std::endl;
						int inp;
						std::cin >> inp;
						std::cin.ignore();
						std::cout << "Enter the modification: " << std::endl;
						if(inp == 1){
							std::string name;
							std::getline(std::cin,name);
							list[i].setName(name);
						}
						else if(inp == 2){
							int amount;

							std::cin >> amount;
							list[i].setAmount(amount);
						}
						else if(inp == 3){
							std::string des;
							std::getline(std::cin,des);
							list[i].setDescription(des);
						}
						else{
							std::cout << "Not a valid option." << std::endl;
						}
						saveFile(list);
					}
				}	
				if(!f) std::cout << "Enter a valid expense id . Use list option to see the expense Ids." << std::endl;
			}
			else {
				std::cout << "Please enter a valid command instructtion." << std::endl;
			}
		}
		else if(command == "help"){

			std::cout << "Following are the commands available in out CLI application: " << std::endl;
			std::cout << "1. add : use add <amount> <name> <description> for adding a expense" << std::endl;
			std::cout << "2. list : use list for viewing all all your expense." << std::endl;
			std::cout << "3. delete : use delete for deleting an expense from the list." << std::endl;
			std::cout << "4. modify : use modify <id> for modifying an expense." << std::endl;
			std::cout << "5. summary : use summary for getting summary of your all expenses." << std::endl;
			std:: cout << "6. help : use help for any information about the commands" << std::endl;
		}
		else if(command == "summary"){
		int total = 0;
		std::map<std::string,int> totals;
		for(const Expense& e : list){
     totals[e.getName()] += e.getAmount();
       total += e.getAmount();
	 }
      for(const auto& [name,amount] : totals) std::cout << "You have to pay a total of " << amount << " for " << name << std::endl;
	  std::cout << "The grand total of your expenses is: " << total << std::endl;
		}

		else {
			std::cout << "Invalid command . Please use help command for information" << std::endl;
		}
	}
	return 0;
}
