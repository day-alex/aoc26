#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <iterator>
	
void read_file(std::vector<int>& nums) {
    std::ifstream file("day1_input.txt");

    if (!file.is_open()) {
	std::cerr << "Input file failed to open :(\n";
	return;
    }

    std::string line{};
    
    while (std::getline(file, line)) {
	nums.push_back(std::stoi(line));
    }

    file.close();
}


std::pair<int, int> find_common_and_multiply(const std::vector<int>& nums) {
    std::unordered_map<int, int> counts{};

    for (auto n : nums) {
	counts[n]++;
    } 
    
    std::vector<std::pair<int, int>> sorted_counts(counts.begin(), counts.end());

    std::sort(sorted_counts.begin(), sorted_counts.end(),
        [](auto p1, auto p2) { return p1.second > p2.second; });
    
    std::pair<int, int> answer{1, 1};

    for (std::size_t i{ 0uz }; i < 3; ++i) {
		answer.first *= sorted_counts[i].first;
		answer.second *= sorted_counts[std::size(sorted_counts) - (i+1)].first;
    } 
    return answer;
}


int main() {
   std::vector<int> nums{};
   read_file(nums);
   std::pair<int, int> ans = find_common_and_multiply(nums);
   std::cout << "Most common: " << ans.first << "\n";
   std::cout << "Least common: " << ans.second << "\n";
   return 0;
}
