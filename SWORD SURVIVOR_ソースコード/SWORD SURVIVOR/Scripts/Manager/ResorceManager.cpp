#include "ResorceManager.h"
#include "DxLib.h"
#include <EffekseerForDXLib.h>

ResorceManager::~ResorceManager()
{
	DeleteAll();
}

void ResorceManager::LoadAll()
{
	LoadModels();
	LoadImages();
	LoadEffects();
	LoadFonts();
	LoadSounds();
}

void ResorceManager::LoadModels()
{
	//使用モデルのロードを行う
	models[ModelID::Player] = MV1LoadModel("Assets/Player/Paladin.mv1");
	models[ModelID::Player_WalkAnim] = MV1LoadModel("Assets/Player/Paladin_Walk.mv1");
	models[ModelID::Player_RunAnim] = MV1LoadModel("Assets/Player/Paladin_Run.mv1");
	models[ModelID::Player_Slash1Anim] = MV1LoadModel("Assets/Player/Paladin_Slash1.mv1");
	models[ModelID::Player_Slash2Anim] = MV1LoadModel("Assets/Player/Paladin_Slash2.mv1");
	models[ModelID::Player_Slash3Anim] = MV1LoadModel("Assets/Player/Paladin_Slash3.mv1");
	models[ModelID::Player_RollAnim] = MV1LoadModel("Assets/Player/Paladin_Roll.mv1");
	models[ModelID::Player_DamagedAnim] = MV1LoadModel("Assets/Player/Paladin_Impact.mv1");
	models[ModelID::Player_DeadAnim] = MV1LoadModel("Assets/Player/Paladin_Death.mv1");

	models[ModelID::Enemy_Golem] = MV1LoadModel("Assets/Enemy/Golem.mv1");

	models[ModelID::Enemy_Mutant] = MV1LoadModel("Assets/Enemy/Mutant.mv1");
	models[ModelID::Enemy_Mutant_WalkAnim] = MV1LoadModel("Assets/Enemy/Mutant_Walking.mv1");
	models[ModelID::Enemy_Mutant_Attack1Anim] = MV1LoadModel("Assets/Enemy/Mutant_Attack1.mv1");
	models[ModelID::Enemy_Mutant_Attack2Anim] = MV1LoadModel("Assets/Enemy/Mutant_Attack2.mv1");
	models[ModelID::Enemy_Mutant_Attack3Anim] = MV1LoadModel("Assets/Enemy/Mutant_KickAttack.mv1");
	models[ModelID::Enemy_Mutant_JAAnim] = MV1LoadModel("Assets/Enemy/Mutant_JumpAttack.mv1");
	models[ModelID::Enemy_Mutant_DeadAnim] = MV1LoadModel("Assets/Enemy/Mutant_Dying.mv1");

	models[ModelID::Stage] = MV1LoadModel("Assets/Stage/dungeon.mv1");
}

void ResorceManager::LoadImages()
{
	//使用画像のロードを行う
	images[ImageID::Button] = LoadGraph("Assets/Image/Disabled Button.png");
	images[ImageID::ChoiceButton] = LoadGraph("Assets/Image/ChoiceButton.png");
	images[ImageID::Bar_Outline] = LoadGraph("Assets/Image/Bar_outline.png");
	images[ImageID::Shadow] = LoadGraph("Assets/Image/shadow.png");
}

void ResorceManager::LoadEffects()
{
	//使用エフェクトのロードを行う
	effects[EffectID::WarpCircle] = LoadEffekseerEffect("Assets/Effect/WarpCircle.efkefc");
	effects[EffectID::Spawner] = LoadEffekseerEffect("Assets/Effect/Spawner.efkefc");
	effects[EffectID::Hit] = LoadEffekseerEffect("Assets/Effect/Hit2.efkefc");
	effects[EffectID::FireWorks] = LoadEffekseerEffect("Assets/Effect/FireWorks.efkefc");
	effects[EffectID::Aura] = LoadEffekseerEffect("Assets/Effect/Aura.efkefc");
	effects[EffectID::Barrior] = LoadEffekseerEffect("Assets/Effect/Barrior.efkefc");
	effects[EffectID::SonicBoom] = LoadEffekseerEffect("Assets/Effect/SonicBoom.efkefc");
}

void ResorceManager::LoadFonts()
{
	//使用フォントのロードを行う
	AddFontResourceExA("Assets/Font/SoukouMincho.ttf", FR_PRIVATE, NULL);
	fonts[FontID::SoukouSmall] = CreateFontToHandle("装甲明朝", 22, 4, DX_FONTTYPE_ANTIALIASING);
	fonts[FontID::SoukouMiddle] = CreateFontToHandle("装甲明朝", 45, 4, DX_FONTTYPE_ANTIALIASING);
	fonts[FontID::SoukouBig] = CreateFontToHandle("装甲明朝", 75, 4, DX_FONTTYPE_ANTIALIASING);
}

void ResorceManager::LoadSounds()
{
	//使用サウンドのロードを行う
	sounds[SoundID::TitleBGM] = LoadSoundMem("Assets/Sound/maou_game_field03.mp3");
	sounds[SoundID::NormalEnemyStageBGM] = LoadSoundMem("Assets/Sound/maou_game_dangeon19.mp3");
	sounds[SoundID::BossEnemyStageBGM] = LoadSoundMem("Assets/Sound/maou_game_lastboss02.mp3");
	sounds[SoundID::Clear] = LoadSoundMem("Assets/Sound/maou_game_jingle06.mp3");
	sounds[SoundID::GameOver] = LoadSoundMem("Assets/Sound/maou_game_jingle07.mp3");
	sounds[SoundID::Button] = LoadSoundMem("Assets/Sound/maou_se_system26.mp3");
	sounds[SoundID::Sword] = LoadSoundMem("Assets/Sound/maou_se_battle01.mp3");
	sounds[SoundID::GolemAttack] = LoadSoundMem("Assets/Sound/パンチの素振り3.mp3");
	sounds[SoundID::MutantAttackLeftHand] = LoadSoundMem("Assets/Sound/キックの素振り2.mp3");
	sounds[SoundID::MutantAttackRightHand] = LoadSoundMem("Assets/Sound/パンチの風切り音（スローモーション）2.mp3");
	sounds[SoundID::MutantAttackRightLeg] = LoadSoundMem("Assets/Sound/キックの素振り1.mp3");
}

int ResorceManager::GetModel(const ModelID _id)
{
	return MV1DuplicateModel(models[_id]);
}

int ResorceManager::GetImage(const ImageID _id)
{
	return images[_id];
}

int ResorceManager::GetEffect(const EffectID _id)
{
	return effects[_id];
}

int ResorceManager::GetFont(const FontID _id)
{
	return fonts[_id];
}

int ResorceManager::GetSound(const SoundID _id)
{
	return sounds[_id];
}

void ResorceManager::DeleteAll()
{
	DeleteModels();
	DeleteImages();
	DeleteEffects();
	DeleteFonts();
	DeleteSounds();
}

void ResorceManager::DeleteModels()
{
	//モデルの削除を行う
	for (auto& handle : models)
	{
		MV1DeleteModel(handle.second);
	}
	models.clear();
}

void ResorceManager::DeleteImages()
{
	//画像の削除を行う
	for (auto& handle : images)
	{
		DeleteGraph(handle.second);
	}
	images.clear();
}

void ResorceManager::DeleteEffects()
{
	//エフェクトの削除を行う
	for (auto& handle : effects)
	{
		DeleteEffekseerEffect(handle.second);
	}
	effects.clear();
}

void ResorceManager::DeleteFonts()
{
	//フォントの削除を行う
	for (auto& handle : fonts)
	{
		DeleteFontToHandle(handle.second);
	}
	fonts.clear();
}

void ResorceManager::DeleteSounds()
{
	//サウンドの削除を行う
	for (auto& handle : sounds)
	{
		DeleteSoundMem(handle.second);
	}
	sounds.clear();
}
