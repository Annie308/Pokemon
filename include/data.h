#pragma once

#include <iostream>
#include <string>
#include <unordered_map>

void fetchData(std::string id);
void fetchMoves(std::string id);
void fetchLearnSet(std::string id);

extern std::unordered_map<std::string, int> learn_set;
void fetchLearnSet(std::string id);