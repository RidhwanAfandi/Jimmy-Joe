/******************************************************************************/
/*!
\file		SoundManager.h
\author 	Ernest Ho, h.yonghengernest, 2301223
\par    	email: h.yonghengernest@digipen.edu
\date   	February 25, 2024
\brief		File that holds the behaviour function of the Enemys.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#pragma once

#include <AEEngine.h>

enum Audio {
	BackGround,
	P_Shoot,
	P_Damage,
	E_Shoot,
	E_Death
};

//extern AEAudioGroup soundEffect;
//extern AEAudioGroup backgroundMusic;
//
//// Background Music
//extern AEAudio bg_Music;
//
//// Player sfx
//extern AEAudio player_Shoot;
//extern AEAudio player_Damage;
//
//// Enemy sfx
//extern AEAudio enemy_Damage;
//extern AEAudio enemy_Shoot; 

extern float music_Volume, sfx_Volume;

// Load Audio files from Assest Folder
void LoadAudio();

// Play Audio
void PlayAudio(Audio);

// Unload Audio sources.
void UnloadAudio();

