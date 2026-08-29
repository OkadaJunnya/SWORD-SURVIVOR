#pragma once
#include <unordered_map>

enum class ModelID
{
	Player,
	Player_WalkAnim,
	Player_RunAnim,
	Player_Slash1Anim,
	Player_Slash2Anim,
	Player_Slash3Anim,
	Player_RollAnim,
	Player_DamagedAnim,
	Player_DeadAnim,

	Enemy_Golem,

	Enemy_Mutant,
	Enemy_Mutant_WalkAnim,
	Enemy_Mutant_Attack1Anim,
	Enemy_Mutant_Attack2Anim,
	Enemy_Mutant_Attack3Anim,
	Enemy_Mutant_JAAnim,
	Enemy_Mutant_DeadAnim,

	Stage,
};

enum class ImageID
{
	Button,
	ChoiceButton,
	Bar_Outline,
	Shadow,
};

enum class EffectID
{
	WarpCircle,
	Spawner,
	Hit,
	FireWorks,
	Aura,
	Barrior,
	SonicBoom,
};

enum class FontID
{
	SoukouSmall,
	SoukouMiddle,
	SoukouBig,
};

enum class SoundID
{
	TitleBGM,
	NormalEnemyStageBGM,
	BossEnemyStageBGM,
	Clear,
	GameOver,
	Button,
	Sword,
	GolemAttack,
	MutantAttackLeftHand,
	MutantAttackRightHand,
	MutantAttackRightLeg,
};

class ResorceManager
{
public:
	ResorceManager(){}
	~ResorceManager();

	//リソースの全ロードを行う関数
	void LoadAll();

	//リソースの全削除を行う関数
	void DeleteAll();

	//IDをもとにモデルを取得する関数
	int GetModel(const ModelID _id);
	//IDをもとに画像を取得する関数
	int GetImage(const ImageID _id);
	//IDをもとにエフェクトを取得する関数
	int GetEffect(const EffectID _id);
	//IDをもとにフォントを取得する関数
	int GetFont(const FontID _id);
	//IDをもとにサウンドを取得する関数
	int GetSound(const SoundID _id);

private:
	//モデル群
	std::unordered_map<ModelID, int> models;
	//画像群
	std::unordered_map<ImageID, int> images;
	//エフェクト群
	std::unordered_map<EffectID, int> effects;
	//フォント群
	std::unordered_map<FontID, int> fonts;
	//サウンド群
	std::unordered_map<SoundID, int> sounds;

	//モデルのロードを行う関数
	void LoadModels();
	//画像のロードを行う関数
	void LoadImages();
	//エフェクトのロードを行う関数
	void LoadEffects();
	//フォントのロードを行う関数
	void LoadFonts();
	//サウンドのロードを行う関数
	void LoadSounds();

	//モデルの削除を行う関数
	void DeleteModels();
	//画像の削除を行う関数
	void DeleteImages();
	//エフェクトの削除を行う関数
	void DeleteEffects();
	//フォントの削除を行う関数
	void DeleteFonts();
	//サウンドの削除を行う関数
	void DeleteSounds();
};