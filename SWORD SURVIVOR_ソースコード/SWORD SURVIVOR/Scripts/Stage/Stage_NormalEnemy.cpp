#include "Stage_NormalEnemy.h"
#include "StageObject.h"
#include "../Camera/Camera.h"
#include "../CoreType/EmptyObject.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"
#include "../UI/TextRenderer.h"
#include <random>
#include <numeric>

// 乱数生成器の初期化
std::random_device wave_rd;  // 非決定的な乱数生成器
std::mt19937 wave_gen(wave_rd());  // メルセンヌ・ツイスタ法による乱数生成器

Stage_NormalEnemy::Stage_NormalEnemy(Game& _game, GameContext& _context, PlayerStatus& _playerStatus,
	InputMap& _playerInputMap)
	:game(_game), context(_context), playerStatus(_playerStatus)
{
	enemyFactory = std::make_unique<EnemyFactory>(game, context);
	enemyManager = std::make_unique<EnemyManager>();

	//ウェーブデータ
	std::vector<WaveData> waveData;
	//ウェーブデータをランダムに選択
	RandomSelectWave(waveData);

	//ウェーブマネージャーにウェーブデータやエネミーマネージャーを渡す
	waveManager = std::make_unique<WaveManager>(game, waveData, *enemyFactory,
		*context.GetEffectManager(), *context.GetResorceManager(), *enemyManager);

	//プレイヤー
	auto player = std::make_unique<Player>(game, context, _playerStatus, _playerInputMap);

	//スタート位置を調整
	player->SetPosition(VGet(-1000.0f, 0.0f, 0.0f));

	//カメラ
	auto camera = std::make_unique<Camera>(context.GetInputManager()->GetState());

	//ステージオブジェクト
	auto stageObject = std::make_unique<StageObject>(*context.GetResorceManager(), *context.GetCollisionManager());

	//それぞれのトランスフォームを渡す
	player->SetCameraTransform(&camera->GetTransform());
	camera->SetTargetTransform(&player->GetTransform());

	playerPTr = player.get();

	//ゲームにオブジェクトを追加
	game.RequestAddObject(std::move(player));
	game.RequestAddObject(std::move(camera));
	game.RequestAddObject(std::move(stageObject));

	choiceBuffGenerator = std::make_unique<ChoiceBuffGenerator>();
	choiceBuffUIFactory = std::make_unique<ChoiceBuffUIFactory>();

	//バフ選択UIの名前テキスト描画を行うクラス
	auto choiceBuffName = std::make_shared<TextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouMiddle), GetColor(230, 230, 230));
	//バフ選択UIの説明文テキスト描画を行うクラス
	auto choiceBuffDescribe = std::make_shared<CenterTextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouSmall), GetColor(230, 230, 230));
	//バフ選択UIの画像描画を行うクラス
	auto choiceButtonRenderer = std::make_shared<ImageButtonRenderer>(context.GetResorceManager()->
		GetImage(ImageID::ChoiceButton), Color{ 120,120,120 }, Color{ 160,160,160 },
		Color{ 80,80,80 });

	//バフ選択UIファクトリーにRendererクラスを渡す
	choiceBuffUIFactory->SetButtonImageRenderer(choiceButtonRenderer);
	choiceBuffUIFactory->SetNameTextRenderer(choiceBuffName);
	choiceBuffUIFactory->SetDescribeTextRenderer(choiceBuffDescribe);

	//通常敵ステージBGMを流す
	context.GetSoundManager()->PlayBGM(context.GetResorceManager()->GetSound(SoundID::NormalEnemyStageBGM));
}

void Stage_NormalEnemy::Update(const float _gameSpeed)
{
	//エネミーマネージャーを更新
	enemyManager->Update();
	//ウェーブマネージャーを更新
	waveManager->Update();

	//ウェーブをすべてクリアしたなら
	if (waveManager->GetAllWaveClear() && !isStageClear)
	{
		//ステージクリア
		isStageClear = true;

		//バフ選択データを生成
		auto datas = choiceBuffGenerator->GenerateChoices(*playerPTr, 3);

		//マウス表示
		SetMouseDispFlag(true);
		//Pause状態に変更
		context.GetStateManager()->ChangeState(GameStateManager::State::Pause);

		//バフ選択UIを生成
		context.GetUIManager()->RequestAddUI(std::move(choiceBuffUIFactory->Create(std::move(datas),
			*playerPTr, &context)));
	}

	//プレイヤーが存在していないなら
	if (playerPTr == nullptr || playerPTr->GetAlive() != true)
	{
		//ステージ失敗
		isStageFailed = true;
	}
}

void Stage_NormalEnemy::RandomSelectWave(std::vector<WaveData>& _waves)
{
	//スポナーデータを作成
	EnemySpawnerData spawnerData1{ EnemyType::Golem,1,4.0f, VGet(1400.0f,0.0f,0.0f) };
	EnemySpawnerData spawnerData2{ EnemyType::Golem,1,4.0f, VGet(30.0f,0.0f,-1200.0f) };
	EnemySpawnerData spawnerData3{ EnemyType::Golem,1,4.0f, VGet(200.0f,0.0f,600.0f) };
	EnemySpawnerData spawnerData4{ EnemyType::Golem,2,3.0f, VGet(800.0f,0.0f,0.0f) };
	EnemySpawnerData spawnerData5{ EnemyType::Golem,2,3.0f, VGet(0.0f,0.0f,800.0f) };
	EnemySpawnerData spawnerData6{ EnemyType::Golem,2,3.0f, VGet(0.0f,0.0f,-800.0f) };
	EnemySpawnerData spawnerData7{ EnemyType::Golem,2,3.0f, VGet(800.0f,0.0f,-800.0f) };
	EnemySpawnerData spawnerData8{ EnemyType::Golem,2,2.0f, VGet(1000.0f,0.0f,-1000.0f) };
	EnemySpawnerData spawnerData9{ EnemyType::Golem,3,2.0f, VGet(300.0f,0.0f,800.0f) };
	EnemySpawnerData spawnerData10{ EnemyType::Golem,3,2.0f, VGet(400.0f,0.0f,-800.0f) };

	//スポナーデータ群
	std::vector<std::vector<EnemySpawnerData>> spawnerDatas = 
	{ {spawnerData4,spawnerData2,spawnerData6,},
	{spawnerData1,spawnerData7,spawnerData5,},
	{spawnerData3,spawnerData8,spawnerData7,},
	{spawnerData4,spawnerData2,spawnerData8,},
	{spawnerData5,spawnerData3,spawnerData6,},
	{spawnerData1,spawnerData8,spawnerData4,},
	{spawnerData1,spawnerData5,spawnerData6,},
	{spawnerData7,spawnerData10,},
	{spawnerData8,spawnerData9,},
	{spawnerData5,spawnerData10,}, };

	//ウェーブデータ群
	std::vector<WaveData> waveDatas;
	
	for (int i = 0; i < 10; i++)
	{
		//ウェーブデータ群にスポナーデータを入れる
		waveDatas.emplace_back(WaveData{ spawnerDatas[i] });
	}
	
	//randWeapon配列の数字をシャッフルする
	std::shuffle(waveDatas.begin(), waveDatas.end(), wave_gen);

	//シャフル後データの先頭からカウント分結果に追加
	for (int i = 0; i < waveCount; i++)
	{
		_waves.emplace_back(waveDatas[i]);
	}
}
