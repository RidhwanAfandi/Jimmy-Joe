/******************************************************************************/
/*!
\file		GameState_Leaderboard.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/


#include <AEEngine.h>
#include <vector>

#include "GameStateManager.h"
#include "GameState_Leaderboard.h"
#include "UIButton.h"
#include "UIBox.h"

int currentScore;
bool submitScore;

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm> 

namespace {

#define MAX_HIGHSCORES 10
#define MAX_NAME_LENGTH 30

	struct Highscore {
		std::string name{};
		int score{};
		bool current{};
	};

	std::vector<Highscore> highscores{};

	bool compareHighscore(const Highscore& a, const Highscore& b) {
		return a.score > b.score; // Sorting in descending order
	}

	void ReadHighscores(const std::string& filename) {
		std::ifstream file(filename);
		Highscore hs;
		while (file >> hs.name >> hs.score) {
			hs.current = false;
			highscores.push_back(hs);
		}
		file.close();
	}

	void WriteHighscores(const std::string& filename) {
		std::ofstream file(filename);
		for (const auto& hs : highscores) {
			file << hs.name << " " << hs.score << std::endl;
		}
		file.close();
	}


	void AddHighscore(const Highscore& newHighscore) {

		highscores.push_back(newHighscore);
		// Sort after adding new high score
		std::sort(highscores.begin(), highscores.end(), [](const Highscore& a, const Highscore& b) {
			return a.score > b.score;
			});
	}

	// Define an array with all the key codes
	u8 keys[] = {
		AEVK_0, AEVK_1, AEVK_2, AEVK_3, AEVK_4, AEVK_5, AEVK_6, AEVK_7, AEVK_8, AEVK_9,
		AEVK_A, AEVK_B, AEVK_C, AEVK_D, AEVK_E, AEVK_F, AEVK_G, AEVK_H, AEVK_I, AEVK_J,
		AEVK_K, AEVK_L, AEVK_M, AEVK_N, AEVK_O, AEVK_P, AEVK_Q, AEVK_R, AEVK_S, AEVK_T,
		AEVK_U, AEVK_V, AEVK_W, AEVK_X, AEVK_Y, AEVK_Z, AEVK_BACK
	};

	char keyChars[] = {
		'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
		'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',
		'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T',
		'U', 'V', 'W', 'X', 'Y', 'Z'
	};

	char keyInText[] = "Congratulations! Please key in your name!";
	char top5Text[] = "Top 5 gets in!";
	std::string resultText;

	bool defaultName;
	bool newHighscore;
}

namespace {
	std::vector<Button> buttons;
	std::vector<Box> boxes;
	std::vector<AEGfxTexture*> textures;

	s8 textFont;

	void MainMenuOnClick() {
		gGameStateNext = GS_MAINMENU;
	}
}

bool LeaderboardLoad() {
	return true;
}

void LeaderboardStart() {

	textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	AEGfxTexture* backgroundTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/panelInset_beige.png");
	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_brown.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_brown_pressed.png");
	textures.push_back(backgroundTexture);
	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);

	Box background = InitBox(0, 0, 1300, 800, backgroundTexture);
	boxes.push_back(background);

	Button mainMenuButton = InitButton(0.f, -240.f, 240.f, 100.f, buttonTexture, MainMenuOnClick, RECTANGLE, buttonClickedTexture, "MAIN MENU", 1.2f, -0.12f, -0.55f);
	buttons.push_back(mainMenuButton);

	resultText = top5Text;
	defaultName = false;
	newHighscore = false;

	// Read highscores from txt file
	ReadHighscores("highscores.txt");

	if (submitScore) {
		// Current score
		Highscore newScore = { "YOURNAME", currentScore, true };

		// Check if score is top 5 or if there are less than 5 scores
		if (highscores.size() < 5 || newScore.score > highscores[4].score) {
			// Insert the new score
			highscores.push_back(newScore);

			// Sort the vector
			std::sort(highscores.begin(), highscores.end(), compareHighscore);

			// Remove last highscorer
			if (highscores.size() > 5) {
				highscores.pop_back();
			}

			resultText = keyInText;
			defaultName = true;
			newHighscore = true;
		}

		submitScore = false;
	}
}

void LeaderboardUpdate() {
	for (Button& button : buttons) {
		UpdateButton(&button);
	}

	for (int i = 0; i < sizeof(keys) / sizeof(u8); i++) {
		if (AEInputCheckTriggered(keys[i])) {
			for (Highscore& hs : highscores) {
				if (hs.current) {
					// delete last char
					if (keys[i] == AEVK_BACK) {
						if (!hs.name.empty()) {
							hs.name.pop_back();
						}
					}
					else {
						if (defaultName) {
							hs.name = keys[i];
							defaultName = false;
						}

						if (hs.name.length() != MAX_NAME_LENGTH) {
							hs.name += keys[i];
						}
					}
				}
			}
		}
	}
}

void LeaderboardDraw() {
	AEGfxSetBackgroundColor(98.0f / 255.0f, 220.0f / 255.0f, 208.0f / 255.0f);

	for (Box& box : boxes) {
		DrawBox(&box);
	}

	for (Button& button : buttons) {
		UpdateButton(&button);
		DrawButton(&button, textFont);
	}

	AEGfxPrint(textFont, "LEADERBOARD", -0.25f, 0.65f, 2.f, 0.f, 0.f, 0.f, 1.f);

	//
	if (newHighscore) {
		AEGfxPrint(textFont, resultText.c_str(), -0.42f, 0.55f, 1.f, 0.f, 0.f, 0.f, 1.f);
	}
	else {
		AEGfxPrint(textFont, resultText.c_str(), -0.16f, 0.55f, 1.1f, 0.f, 0.f, 0.f, 1.f);
	}

	float pixelDistance = 50; // Desired pixel distance between names
	float normalizedDistance = pixelDistance / (AEGfxGetWindowHeight() / 2.0f);

	float startX = -0.7f; // X-coordinate remains constant
	float startY = 0.35f; // Starting Y-coordinate for the first name

	for (int i = 0; i < highscores.size(); i++) {
		//std::string text = std::to_string(i + 1) + ". " + highscores[i].name + " - " + std::to_string(highscores[i].score);

		// Total width for name + space padding
		int nameWidth = 10 + MAX_NAME_LENGTH;

		// Convert rank and score to string
		std::string rank = std::to_string(i + 1) + ". ";
		std::string score = std::to_string(highscores[i].score);

		// Calculate the remaining width for the name
		int nameSpace = nameWidth - highscores[i].name.length();
		if (nameSpace < 0) nameSpace = 0; // Ensure nameSpace is not negative

		// Create the padded name with spaces
		std::string paddedName = highscores[i].name + std::string(nameSpace, ' ');

		// Construct the final text with the score clamped to the right
		std::string text = rank + paddedName + " - " + score;
		AEGfxPrint(textFont, text.c_str(), startX, startY - i * normalizedDistance, 1.2f, 1.f, 1.f, 1.f, 1.f);
	}
}

void LeaderboardExit() {
	for (Box& box : boxes) {
		FreeBox(&box);
	}

	for (Button& button : buttons) {
		FreeButton(&button);
	}

	for (AEGfxTexture*& texture : textures) {
		AEGfxTextureUnload(texture);
		texture = nullptr;
	}

	AEGfxDestroyFont(textFont);

	buttons.clear();
	boxes.clear();
	textures.clear();

	// Rewrite the file with the updated list
	WriteHighscores("highscores.txt");
	highscores.clear();
}