#include "Player.h"
#include <iostream>
#include <fstream>

Player::Player(std::string playerName)
	: name(playerName) {
	std::cout << "Welcome " << name << ", to the number guessing machine!" << std::endl;
}

void Player::getPlayerHistory() const {
	std::cout << "Rounds Played: " << playerHistory.size() << std::endl;
	for (std::size_t i = 0; i < playerHistory.size(); i++) {
		std::cout << "Round " << i + 1 << ": " << playerHistory[i] << std::endl;
	}
}

void Player::setPlayerHistory(History score) {
	playerHistory.push_back(static_cast<int>(score));  // explicit cast - enum class doesn't implicit-convert
}

void Player::writePlayerHistory() const {
	std::ofstream playerHistoryFile{ "Josh_History.txt", std::ios::app };

	if (!playerHistoryFile) {
		std::cout << "Couldn't find the player history file!" << std::endl;
		return;
	}

	playerHistoryFile << std::endl;
	playerHistoryFile << "////////////NEW GAME///////////////" << std::endl;
	playerHistoryFile << "Player: " << name << std::endl;
	playerHistoryFile << "Rounds Played: " << playerHistory.size() << std::endl;

	for (std::size_t i = 0; i < playerHistory.size(); i++) {
		playerHistoryFile << "Round " << (i + 1) << ": " << playerHistory[i] << std::endl;
	}
}