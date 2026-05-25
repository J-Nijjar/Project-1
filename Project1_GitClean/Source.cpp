#include "Player.h"
#include <iostream>
#include <random>


enum class State {
	Menu,
	Playing,
	GameOver
};


int main() {
	const std::size_t MAX_ROUNDS = 5;
	Player Josh{ "Josh" };
	State game = State::Menu;

	std::random_device rd;
	std::mt19937 gen(rd());

	while (game != State::GameOver) {

		std::uniform_int_distribution<int> range(1, static_cast<int>(Josh.difficulty));

		if (game == State::Menu) {
			int choice;
			std::cout << "(1) Play" << std::endl;
			std::cout << "(2) Difficulty = " << static_cast<int>(Josh.difficulty) << std::endl;
			std::cout << "(3) Quit Game" << std::endl;
			std::cout << "Enter Choice: " << std::endl;
			std::cin >> choice;


			if (choice == 1) {
				game = State::Playing;
			}
			else if (choice == 2) {
				int tuneDifficulty;
				std::cout << "What do you want to change the difficulty to?" << std::endl;
				std::cout << "(1) Easy, (2) Medium, (3) Hard, Enter the number: " << std::endl;
				std::cin >> tuneDifficulty;

				if (tuneDifficulty == 1) {
					Josh.difficulty = Difficulty::easy;
				}
				else if (tuneDifficulty == 2) {
					Josh.difficulty = Difficulty::medium;
				}
				else if (tuneDifficulty == 3) {
					Josh.difficulty = Difficulty::hard;
				}
				else {
					std::cout << "Invalid choice";
				}

			}
			else if (choice == 3) {
				game = State::GameOver;
				
			}
		}
		else if (game == State::Playing) {
			int randomNum = range(gen);
			int playerGuess;
			History correctness;
			char continuePlaying;

			std::cout << "Guess the random number between " << "1 and " << static_cast<int>(Josh.difficulty) << ": " << std::endl;
			std::cin >> playerGuess;
			std::cout << "You guessed: " << playerGuess << "..........." << std::endl;

			if (playerGuess == randomNum) {
				std::cout << Josh.name << " was correct!" << std::endl;
				correctness = History::win;

			}
			else {
				std::cout << Josh.name << " was wrong!" << std::endl;
				correctness = History::lose;
			}
			std::cout << "The random number was " << randomNum << std::endl;
			Josh.setPlayerHistory(correctness);

			
			if (Josh.playerHistory.size() >= MAX_ROUNDS) {
				game = State::GameOver;
			}

			//while (continuePlaying != 'Y' && continuePlaying != 'N') {
			//	std::cout << "Invalid Choice! Quit? (Y/N): ";
			//	std::cin >> continuePlaying;
			//}
		}
	}

	std::cout << "Thanks for playing!" << std::endl;
	Josh.writePlayerHistory();
	Josh.getPlayerHistory();
	
	return 0;
}

/*
when an enum class touches any operation that previously relied on implicit int conversion 
printing, arithmetic, comparison with ints, passing to int parameters 
the compiler will refuse, and the fix is static_cast<int>(...). The cast, forces you to acknowledge "I'm crossing the type boundary on purpose."
*/