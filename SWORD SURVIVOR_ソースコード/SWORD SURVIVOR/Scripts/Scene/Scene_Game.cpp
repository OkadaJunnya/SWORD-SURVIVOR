#include "Scene_Game.h"
#include "DxLib.h"
#include "../Player/Player.h"
#include "../Camera/Camera.h"
#include "../Enemy/Enemy_Golem.h"
#include "../Enemy/EnemySpawner.h"
#include "../Stage/Stage_NormalEnemy.h"
#include "../UI/UI_Text.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Slider.h"
#include "../UI/UI_Image.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"
#include "../UI/TextRenderer.h"

Scene_Game::Scene_Game(Game& _game, GameContext& _context, SceneManager& _sceneManager)
	:game(_game), context(_context)
{
	playerInputMap = std::make_unique<InputMap>();

	//プレイヤーインプットマップ作成
	playerInputMap->AddKeyAxis(Action::MoveX, KEY_INPUT_W, KEY_INPUT_S);
	playerInputMap->AddKeyAxis(Action::MoveZ, KEY_INPUT_D, KEY_INPUT_A);
	playerInputMap->AddMouseButton(Action::Attack, MOUSE_INPUT_LEFT);
	playerInputMap->AddKey(Action::Attack, KEY_INPUT_J);
	playerInputMap->AddKey(Action::Dodge, KEY_INPUT_SPACE);
	playerInputMap->AddKey(Action::Run, KEY_INPUT_LSHIFT);

	//ステージタイプ内容
	std::vector<StageType> stageTypes;

	//ステージ指定
	stageTypes.emplace_back(StageType::NormalEnemy);
	stageTypes.emplace_back(StageType::NormalEnemy);
	stageTypes.emplace_back(StageType::BossEnemy);
	stageTypes.emplace_back(StageType::AllStageClear);

	//ステージデータ
	StageData stageData{ stageTypes };

	//ステージマネージャーにステージデータを渡す
	stageManager = std::make_unique<StageManager>(game, context, _sceneManager, stageData, playerStatus,
		*playerInputMap);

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
	auto textMiddleRenderer = std::make_shared<CenterTextRenderer>(context.GetResorceManager()->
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
	titleButton->SetTextRenderer(textMiddleRenderer);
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
	backButton->SetTextRenderer(textMiddleRenderer);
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
	context.GetUIManager()->RequestAddUI(std::move(hpCanvas));
	context.GetUIManager()->RequestAddUI(std::move(pauseCanvas));

	//マウス非表示
	SetMouseDispFlag(false);
}

void Scene_Game::Update(const float _gameSpeed)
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

	//プレイヤーインプットマップ更新
	playerInputMap->Update(context.GetInputManager()->GetState());

	//ステージの更新
	stageManager->Update(_gameSpeed);
}