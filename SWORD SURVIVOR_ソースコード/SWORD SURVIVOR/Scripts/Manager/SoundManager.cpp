#include "SoundManager.h"
#include "DxLib.h"

SoundManager::SoundManager()
{
	masterVolume = 70;
}

void SoundManager::PlaySE(const int _handle)
{
	//計算後のボリューム
	int volume = CalculateVolume(seVolume);
	ChangeVolumeSoundMem(volume, _handle);

	//単発再生
	PlaySoundMem(_handle, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayBGM(const int _handle)
{
	//BGMが再生されているなら
	if (CheckSoundMem(currentBGM))
	{
		//BGM停止
		StopSoundMem(currentBGM);
	}

	//計算後のボリューム
	int volume = CalculateVolume(bgmVolume);
	ChangeVolumeSoundMem(volume, _handle);

	//ループ再生
	PlaySoundMem(_handle, DX_PLAYTYPE_LOOP);

	//現在のBGMを変更
	currentBGM = _handle;
}

void SoundManager::StopCurrentBGM()
{
	//BGMが再生されているなら
	if (CheckSoundMem(currentBGM))
	{
		//BGM停止
		StopSoundMem(currentBGM);
	}
}

void SoundManager::SetMasterVolume(const int _volume)
{
	ClampVolume(_volume);

	masterVolume = _volume;

	//BGM再生中なら
	if (CheckSoundMem(currentBGM))
	{
		//BGM音量を変える
		int volume = CalculateVolume(bgmVolume);
		ChangeVolumeSoundMem(volume, currentBGM);
	}
}

void SoundManager::SetBGMVolume(const int _volume)
{
	ClampVolume(_volume);

	bgmVolume = _volume;

	//BGM再生中なら
	if (CheckSoundMem(currentBGM))
	{
		//BGM音量を変える
		int volume = CalculateVolume(bgmVolume);
		ChangeVolumeSoundMem(volume, currentBGM);
	}
}

void SoundManager::SetSEVolume(const int _volume)
{
	ClampVolume(_volume);

	seVolume = _volume;
}

int SoundManager::CalculateVolume(const int _volume) const
{
	//マスターボリュームとの計算を行う
	return (int)(255 * ((float)masterVolume / 100.0f * (float)_volume / 100.0f));
}

int SoundManager::ClampVolume(const int _volume)
{
	int volume = _volume;

	//ボリュームは0～100に制限する
	if (volume < 0)
	{
		volume = 0;
	}
	else if (volume > 100)
	{
		volume = 100;
	}

	return volume;
}
