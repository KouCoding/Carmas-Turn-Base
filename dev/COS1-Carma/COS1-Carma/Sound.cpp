#include "Sound.h"
#include "GrandHelper.h"
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void Sound::PlayHitSound() {

	PlaySound(TEXT("sounds/betterhit.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayGetHitSound() {

	PlaySound(TEXT("sounds/gettinghit.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayHealSound() {

	PlaySound(TEXT("sounds/heal.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayGameOver() {

	PlaySound(TEXT("sounds/gameover.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayPurchasedSound() {

	PlaySound(TEXT("sounds/purchased.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayBombSound() {

	PlaySound(TEXT("sounds/bomb.wav"), NULL, SND_FILENAME | SND_ASYNC);

}

void Sound::PlayTrapSound() {

	PlaySound(TEXT("sounds/trap.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayAtkBoostSound() {

	PlaySound(TEXT("sounds/atkboost.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayDefBoostSound() {

	PlaySound(TEXT("sounds/defboost.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayVictorySound() {

	PlaySound(TEXT("sounds/victory.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void Sound::PlayInventorySound() {

	PlaySound(TEXT("sounds/inventory.wav"), NULL, SND_FILENAME | SND_ASYNC);
}