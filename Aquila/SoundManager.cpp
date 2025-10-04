/******************************************************************************/
/*!
\file		SoundManager.cpp
\author 	Ernest Ho, h.yonghengernest, 2301223
\par    	email: h.yonghengernest@digipen.edu
\date   	February 25, 2024
\brief		File that holds the behaviour function of the Enemys.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include "SoundManager.h"


AEAudioGroup backgroundMusic;

// Background Music
AEAudio bg_Music;

AEAudioGroup soundEffect;

// Player sfx
AEAudio player_Shoot;
AEAudio player_Damage;

// Enemy sfx
AEAudio enemy_Shoot;
AEAudio enemy_Death;

float music_Volume = 1.f, sfx_Volume = 1.f;

// Load Audio files from Assest Folder
void LoadAudio() {
	// Change for better Music
	bg_Music = AEAudioLoadMusic("Assets/kenney_audio/impactPlank_medium_001.ogg");
	if (!AEAudioIsValidAudio(bg_Music)) {
		printf("Background Music not loaded\n");
	}

	player_Shoot = AEAudioLoadSound("Assets/kenney_audio/footstep_carpet_000.ogg");
	if (!AEAudioIsValidAudio(player_Shoot)) {
		printf("player Shoot not loaded\n");
	}
	player_Damage = AEAudioLoadSound("Assets/kenney_audio/impactGeneric_light_000.ogg");
	if (!AEAudioIsValidAudio(player_Damage)) {
		printf("player Damage Music not loaded\n");
	}

	enemy_Shoot = AEAudioLoadSound("Assets/kenney_audio/tick_001.ogg");
	if (!AEAudioIsValidAudio(enemy_Shoot)) {
		printf("enemy Shoot Music not loaded\n");
	}
	enemy_Death = AEAudioLoadSound("Assets/kenney_audio/minimize_008.ogg");
	if (!AEAudioIsValidAudio(enemy_Death)) {
		printf("enemy Damage Music not loaded\n");
	}

	backgroundMusic = AEAudioCreateGroup();
	soundEffect = AEAudioCreateGroup();
}

// Play Audio
void PlayAudio(Audio audio) {
	switch (audio) {
	case BackGround:
		AEAudioPlay(bg_Music, backgroundMusic, music_Volume, 1.f, -1);
		printf("Play bg_music\n");
		return;
	case P_Shoot:
		AEAudioPlay(player_Shoot, soundEffect, sfx_Volume, 1.f, 0);
		printf("Play player_Shoot\n");
		return;
	case P_Damage:
		AEAudioPlay(player_Damage, soundEffect, sfx_Volume, 1.f, 0);
		printf("Play player_Damage\n");
		return;
	case E_Shoot:
		AEAudioPlay(enemy_Shoot, soundEffect, sfx_Volume, 1.f, 0);
		printf("Play enemy_Shoot\n");
		return;
	case E_Death:
		AEAudioPlay(enemy_Death, soundEffect, sfx_Volume, 1.f, 0);
		printf("Play enemy_Death\n");
		return;
	};
}


void UnloadAudio() {
	AEAudioUnloadAudio(bg_Music);
	AEAudioUnloadAudio(player_Shoot);
	AEAudioUnloadAudio(player_Damage);
	AEAudioUnloadAudio(enemy_Shoot);
	AEAudioUnloadAudio(enemy_Death);

	AEAudioUnloadAudioGroup(backgroundMusic);
	AEAudioUnloadAudioGroup(soundEffect);
}