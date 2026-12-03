#include <algorithm>
#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>


void read_file(std::string& program) {
    std::ifstream file("day2_input.txt");

    if (!file.is_open()) {
		std::cerr << "Input file failed to open :(\n";
		return;
    }

    std::string line{};
    
    while (std::getline(file, line)) {
		program += line;
    }

    file.close();
}


int distance_traveled(const std::string& program) {
    // r o y g b v
    // 0 1 2 3 4 5
    // r -> o(1) -> b(3)  0 -> 1  1 -> 4  4 -> 4  4 -> 5
    char curr = 'r';
    std::unordered_map<char, int> char_idx_map {
	{'r', 0}, {'o', 1}, {'y', 2},
	{'g', 3}, {'b', 4}, {'v', 5}
    };

    int distance{};

    for (auto c{ 0 }; c < program.length(); ++c) {
		const int dest = char_idx_map[program[c]];
		if (dest > char_idx_map[curr]) {
		    distance += (dest - char_idx_map[curr]);
		} else {
		    distance += (6 - (char_idx_map[curr] - dest));
		}
		curr = program[c];
    }

    return distance;
}

int sort_waypoints(std::string program) {
	std::unordered_map<char, int> char_idx_map {
		{'r', 6}, {'o', 1}, {'y', 2},
		{'g', 3}, {'b', 4}, {'v', 5}
	};

	std::sort(program.begin(), program.end(),
				[&](char w1, char w2) { return char_idx_map[w1] > char_idx_map[w2]; }
				);

	return distance_traveled(program);
}




int main() {
    std::string program{};
    read_file(program);
    std::cout << "Distance traveled: " << distance_traveled(program) << "\n";
	std::cout << "Sorted waypoints: " << sort_waypoints(program) << "\n";
    return 0;
}
