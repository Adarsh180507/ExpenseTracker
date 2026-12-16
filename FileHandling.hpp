#pragma once
#include <fstream>
#include <sstream>
#include "Expense.hpp"
#include <vector>

void saveFile(const std::vector<Expense>& list){
std::ofstream fi("enpense.csv");

if(fi.is_open()) {

for(const Expense& e : list){
fi << e.getId() << ',' << e.getAmount() << ',' << e.getName() << ',' << e.getDescription() << '\n';
}
}
}

void loadFile(std::vector<Expense>& list){
 std::ifstream fi("enpense.csv");
std::string line;

while(std::getline(fi,line)){

std::stringstream ss(line);
std::string id,amount;
std::string name,description;

std::getline(ss,id,',');
std::getline(ss,amount,',');
std::getline(ss,name,',');
std::getline(ss,description);
list.emplace_back(std::stoi(id),std::stod(amount),name,description);
}
 


}
