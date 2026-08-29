#pragma once

class SoundManager
{
public:
	SoundManager();

	//SEを鳴らす関数
	void PlaySE(const int _handle);
	//BGMを鳴らす関数
	void PlayBGM(const int _handle);
	//現在のBGMを止める関数
	void StopCurrentBGM();

	//マスター音量を指定する関数
	void SetMasterVolume(const int _volume);
	//BGM音量を指定する関数
	void SetBGMVolume(const int _volume);
	//SE音量を指定する関数
	void SetSEVolume(const int _volume);

private:
	//現在のBGM
	int currentBGM = -1;

	//マスター音量
	int masterVolume = 100;
	//BGM音量
	int bgmVolume = 100;
	//SE音量
	int seVolume = 100;

	//音量を計算する関数
	int CalculateVolume(const int _volume) const;
	//音量を制限する関数
	int ClampVolume(const int _volume);
};