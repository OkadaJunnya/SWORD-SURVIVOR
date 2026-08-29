#include "Scene_Test.h"
#include "../Player/Player.h"
#include "../Camera/Camera.h"
#include "../Stage/StageObject.h"
#include "../UI/UI_Text.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Slider.h"
#include "../UI/UI_Image.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"
#include "../UI/TextRenderer.h"
#include "../Buff/OnHitHealBuff.h"
#include "../Buff/ModifierBuff.h"

Scene_Test::Scene_Test(Game& _game, GameContext& _context, SceneManager& _sceneManager)
	:context(_context)
{
	playerInputMap = std::make_unique<InputMap>();

	//プレイヤーインプットマップ作成
	playerInputMap->AddKeyAxis(Action::MoveX, KEY_INPUT_W, KEY_INPUT_S);
	playerInputMap->AddKeyAxis(Action::MoveZ, KEY_INPUT_D, KEY_INPUT_A);
	playerInputMap->AddMouseButton(Action::Attack, MOUSE_INPUT_LEFT);
	playerInputMap->AddKey(Action::Attack, KEY_INPUT_J);
	playerInputMap->AddKey(Action::Dodge, KEY_INPUT_SPACE);
	playerInputMap->AddKey(Action::Run, KEY_INPUT_LSHIFT);

	//プレイヤー
	auto player = std::make_unique<Player>(_game, context, playerStatus, *playerInputMap);

	//座標を指定
	player->SetPosition(VGet(0.0f, 0.0f, 0.0f));

	//カメラ
	auto camera = std::make_unique<Camera>(context.GetInputManager()->GetState());

	//ステージオブジェクト
	auto stageObject = std::make_unique<StageObject>(*context.GetResorceManager(), *context.GetCollisionManager());

	//それぞれのトランスフォームを渡す
	player->SetCameraTransform(&camera->GetTransform());
	camera->SetTargetTransform(&player->GetTransform());

	//HPのテキスト描画を行うクラス
	auto hpTextRenderer = std::make_shared<CenterTextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouSmall), GetColor(210, 210, 210));

	//HPキャンバス
	auto hpCanvas = std::make_unique<UI_Canvas>(Rect{ 0,0,0,0 }, 1);

	//HPテキスト
	auto hpText = std::make_unique<UI_Text>("PlayerHP", Rect{ 125, 87, 100, 20 }, 5);

	//HPテキストにテキスト描画クラスを渡す
	hpText->SetTextRenderer(hpTextRenderer);

	//テキスト関数を指定
	hpText->SetTextFunc([this]()
		{
			//現在のHPと最大HPを表示
			return std::to_string(playerStatus.hp) + "/" + std::to_string(playerStatus.maxHP);
		});

	//HPスライダー
	auto hpSlider = std::make_unique<UI_Slider>(context.GetResorceManager()->GetImage(ImageID::Button),
		Rect{ 10,80,320,35 }, 1);

	//スライダー関数を指定
	hpSlider->SetSliderFunc([this]()
		{
			//現在HPの割合を返す
			float scale = (float)playerStatus.hp / (float)playerStatus.maxHP;
			return scale;
		});

	//色を指定
	hpSlider->SetColor(Color{ 52,255,52 });

	//HPスライダーの背景画像
	auto hpBackImage = std::make_unique<UI_Image>(context.GetResorceManager()->GetImage(ImageID::ChoiceButton),
		Rect{ 5,78,330,39 });

	//色を指定
	hpBackImage->SetColor(Color{ 75,75,75 });

	//HPスライダーの外枠画像
	auto hpOutLineImage = std::make_unique<UI_Image>(context.GetResorceManager()->GetImage(ImageID::Bar_Outline),
		Rect{ 5,76,330,40 }, 2);

	//色を指定
	hpOutLineImage->SetColor(Color{ 192,192,192 });

	//HPキャンバスにHP関連UIを追加
	hpCanvas->RequestAddChild(std::move(hpText));
	hpCanvas->RequestAddChild(std::move(hpSlider));
	hpCanvas->RequestAddChild(std::move(hpBackImage));
	hpCanvas->RequestAddChild(std::move(hpOutLineImage));

	//ボタンの画像描画を行うクラス
	auto buttonRenderer = std::make_shared<ImageButtonRenderer>(context.GetResorceManager()->
		GetImage(ImageID::Button), Color{ 0,210,0 }, Color{ 20,255,20 }, Color{ 0,160,0 });

	//タイトルに戻るボタン
	auto titleButton = std::make_unique<UI_Button>(Rect{ 700,400,500,100 });

	//ボタンのテキスト描画を行うクラス
	auto buttonTextRenderer = std::make_shared<CenterTextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouMiddle), GetColor(230, 230, 230));

	//クリック時処理を指定
	titleButton->SetOnClick([&_sceneManager, &_context]()
		{
			//タイトルシーンに変更
			_sceneManager.RequestChangeScene(SceneType::Title);
			//プレイ状態に変更
			_context.GetStateManager()->ChangeState(GameStateManager::State::Play);

			//効果音を鳴らす
			_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::Button));
		});
	//タイトルに戻るボタンに画像描画クラスを渡す
	titleButton->SetImageRenderer(buttonRenderer);
	//タイトルに戻るボタンにテキスト描画クラスを渡す
	titleButton->SetTextRenderer(buttonTextRenderer);
	//テキスト指定
	titleButton->SetText("ReturnTitle");

	//ゲームに戻るボタン
	auto backButton = std::make_unique<UI_Button>(Rect{ 700,600,500,100 });

	//クリック時処理を指定
	backButton->SetOnClick([this]()
		{
			//ポーズキャンバス非表示
			pauseCanvasPtr->SetVisible(false);
			//マウス非表示
			SetMouseDispFlag(false);
			//プレイ状態に変更
			context.GetStateManager()->ChangeState(GameStateManager::State::Play);

			//効果音を鳴らす
			context.GetSoundManager()->PlaySE(context.GetResorceManager()->GetSound(SoundID::Button));
		});
	//ゲームに戻るボタンに画像描画クラスを渡す
	backButton->SetImageRenderer(buttonRenderer);
	//ゲームに戻るボタンにテキスト描画クラスを渡す
	backButton->SetTextRenderer(buttonTextRenderer);
	//テキスト指定
	backButton->SetText("Back");

	//ポーズキャンバス
	auto pauseCanvas = std::make_unique<UI_Canvas>(Rect{ 0,0,0,0 });

	//ポーズキャンバスに関連UIを追加
	pauseCanvas->RequestAddChild(std::move(titleButton));
	pauseCanvas->RequestAddChild(std::move(backButton));
	pauseCanvas->SetVisible(false);

	pauseCanvasPtr = pauseCanvas.get();

	//マネージャーにUIを渡す
	context.GetUIManager()->RequestAddUI(std::move(pauseCanvas));
	context.GetUIManager()->RequestAddUI(std::move(hpCanvas));

	playerPtr = player.get();

	//ゲームにオブジェクトを追加
	_game.RequestAddObject(std::move(player));
	_game.RequestAddObject(std::move(camera));
	_game.RequestAddObject(std::move(stageObject));

	enemyFactory = std::make_unique<EnemyFactory>(_game, context);
	choiceBuffGenerator = std::make_unique<ChoiceBuffGenerator>();
	choiceBuffUIFactory = std::make_unique<ChoiceBuffUIFactory>();

	//バフ選択UIの名前テキスト描画を行うクラス
	auto choiceBuffNameRenderer = std::make_shared<TextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouMiddle), GetColor(230, 230, 230));
	//バフ選択UIの説明文テキスト描画を行うクラス
	auto choiceBuffDescribeRenderer = std::make_shared<CenterTextRenderer>(context.GetResorceManager()->
		GetFont(FontID::SoukouSmall), GetColor(230, 230, 230));
	//バフ選択UIの画像描画を行うクラス
	auto choiceButtonRenderer = std::make_shared<ImageButtonRenderer>(context.GetResorceManager()->
		GetImage(ImageID::ChoiceButton), Color{ 120,120,120 }, Color{ 160,160,160 },
		Color{ 80,80,80 });
	//バフ選択UIファクトリーにRendererクラスを渡す
	choiceBuffUIFactory->SetButtonImageRenderer(choiceButtonRenderer);
	choiceBuffUIFactory->SetNameTextRenderer(choiceBuffNameRenderer);
	choiceBuffUIFactory->SetDescribeTextRenderer(choiceBuffDescribeRenderer);

	//ボス敵
	auto mutant = enemyFactory->Create(EnemyType::Mutant);
	//雑魚敵
	auto golem = enemyFactory->Create(EnemyType::Golem);
	bossPtr = mutant.get();

	_game.RequestAddObject(std::move(mutant));
	_game.RequestAddObject(std::move(golem));

	//デバッグ用に敵のHPを表示
	auto enemyHpText = std::make_unique<UI_Text>("EnemyHP", Rect{ 10, 50, 100, 20 });
	enemyHpText->SetTextRenderer(hpTextRenderer);
	enemyHpText->SetTextFunc([this]()
		{
			return "HP：" + std::to_string(bossPtr->GetHP());
		});
	//マネージャーにUIを渡す
	context.GetUIManager()->RequestAddUI(std::move(enemyHpText));

	//マウス非表示
	SetMouseDispFlag(false);
}

void Scene_Test::Update(const float _deltaTime)
{
	//ESCキーを押したなら
	if (context.GetInputManager()->GetState().IsKeyTriggerd(KEY_INPUT_ESCAPE))
	{
		//ポーズキャンバスを表示
		pauseCanvasPtr->SetVisible(true);

		//Pause状態に変更
		context.GetStateManager()->ChangeState(GameStateManager::State::Pause);

		//マウス表示
		SetMouseDispFlag(true);
	}

	//マウスの右クリックが押されたかつ、Pause状態でないなら
	if (context.GetInputManager()->GetState().IsMouseTriggerd(2) && !(context.GetStateManager()->GetState() == GameStateManager::State::Pause))
	{
		//バフ選択データを生成
		auto datas = choiceBuffGenerator->GenerateChoices(*playerPtr, 3);

		//マウス表示
		SetMouseDispFlag(true);
		//Pause状態に変更
		context.GetStateManager()->ChangeState(GameStateManager::State::Pause);

		//バフ選択UIを生成
		context.GetUIManager()->RequestAddUI(std::move(choiceBuffUIFactory->Create(std::move(datas),
			*playerPtr, &context)));
	}

	//プレイヤーインプットマップ更新
	playerInputMap->Update(context.GetInputManager()->GetState());
}
