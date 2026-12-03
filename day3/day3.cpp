#include <fstream>
#include <vector>
#include <iostream>
#include <set>
#include <filesystem>

// I think we can loop through each row and check all the way until the end of the row for a tree,
// if we hit a tree, we take the distance between the curr and the discovered tree, and travel down,
// if we hit a tree, we travel distance to the left, and if we end on a tree we tally 1.
// Then continue incrementing distance from curr until the end of that row because a top left can be
// the top left of multiple squares


void build_forest(std::vector<std::vector<char>>& trees, const std::string& path) {
	std::ifstream file(path);

	if (!file.is_open()) {
		std::cerr << "Unable to open file\n";
	}

	std::string tree_row{};
	while (std::getline(file, tree_row)) {
		std::vector<char> tree_row_vec;
		for (auto c : tree_row) {
			tree_row_vec.push_back(c);
		}
		trees.push_back(tree_row_vec);
	}
}

std::vector<std::size_t> tree_spots_in_row(std::vector<char>& tree_row) {
	std::vector<std::size_t> spots{};
	for (auto i{ 0uz }; i < tree_row.size(); ++i) {
		if (tree_row[i] == '#') {
			spots.push_back(i);
		}
	}
	return spots;
}

int count_non_rotated_squares(std::vector<std::vector<char>>& trees) {
	int squares{};
	for (auto row{ 0uz }; row < trees.size() - 1; ++row) {
		std::vector<std::size_t> spots = tree_spots_in_row(trees[row]);
		for (int i = spots.size() - 1; i > 0; i--) {
			for (int j = i - 1; j >= 0; j--) {
				const std::size_t side_len{ spots[i] - spots[j] };
				if (row + side_len < trees.size()) {
					char bottom_right = trees[row + side_len][spots[i]];
					char bottom_left = trees[row + side_len][spots[j]];
					squares += (bottom_right == bottom_left && bottom_left == '#' && bottom_right == '#') ? 1 : 0;
				}
			}
		}
	}

	return squares;
}

using TREE = std::pair<std::size_t, std::size_t>;

int coords_make_square(std::vector<TREE>& tree_spots, std::set<TREE>& unique_trees, TREE t1, TREE t2, size_t rows) {
	if (t1.second < t2.second && t1.first <= t2.first) {
		const int delta_x = t2.second - t1.second;
		const int delta_y = t2.first - t1.first;

		if (t2.first + delta_x > rows || t1.second - delta_y < 0) {
			return 0;
		}

		TREE other_corner1{ t1.first + delta_x, t1.second - delta_y };
		TREE other_corner2{ t2.first + delta_x, t2.second - delta_y };

		if (unique_trees.contains(other_corner1) && unique_trees.contains(other_corner2)) {
			return 1;
		}
	}

	return 0;
}

int count_rotated_squares(std::vector<std::vector<char>>& trees) {
	int squares{};

	std::vector<TREE> tree_spots{};
	std::set<TREE> unique_trees{};

	for (auto row{ 0uz }; row < trees.size(); ++row) {
		for (auto col{ 0uz }; col < trees[0].size(); ++col) {
			if (trees[row][col] == '#') {
				tree_spots.push_back(std::make_pair(row, col));
				unique_trees.insert(std::make_pair(row, col));
			}
		}
	}

	// std::sort(tree_spots.begin(), tree_spots.end(),
	// 		[&](TREE t1, TREE t2) {
	// 			if (t1.first == t2.first) {
	// 				return t1.second > t2.second;
	// 			} else {
	// 				return t1.first < t2.first;
	// 			}
	// 		});

	for (std::size_t i{ 0uz }; i < tree_spots.size(); ++i) {
		for (std::size_t j{ i + 1 }; j < tree_spots.size(); ++j) {
			if (tree_spots[j].second >= tree_spots[i].second) {
				squares += coords_make_square(tree_spots, unique_trees, tree_spots[i], tree_spots[j], trees.size());
			}
		}
	}

	return squares;
}

namespace fs = std::filesystem;

int main() {
	for (const auto& entry : fs::directory_iterator("tests/")) {
		std::vector<std::vector<char>> trees;
		build_forest(trees, entry.path().string());
		// std::cout << "No rotation tree squares: " << count_non_rotated_squares(trees) << '\n';
		std::cout << entry.path().filename() << ": Rotation tree squares: " << count_rotated_squares(trees) << '\n';
	}

	return 0;
}
