#pragma once

#include <string>
#include <vector>

enum class Difficulty {
	easy = 10,
	medium = 50,
	hard = 100,
};

enum class History {
	lose,
	win,
};

class Player {
public:
	Player(std::string playerName = "Default Name");

	std::string name;
	Difficulty difficulty = Difficulty::easy;
	std::vector<int> playerHistory;

	void getPlayerHistory() const;
	void setPlayerHistory(History score);
	void writePlayerHistory() const;
};