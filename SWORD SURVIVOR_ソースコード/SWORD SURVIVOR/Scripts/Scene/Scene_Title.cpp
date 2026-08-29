#include "Scene_Title.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Text.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"

Scene_Title::Scene_Title(GameContext& _context, SceneManager& _sceneManager)
{
	//ボタンの画像描画を行うクラス
	auto buttonRenderer = std::make_shared<ImageButtonRenderer>(_context.GetResorceManager()->
		GetImage(ImageID::Button), Color{ 0,210,0 }, Color{ 20,255,20 }, Color{ 0,160,0 });

	//タイトルテキスト
	auto titleText = std::make_unique<UI_Text>("SWORD SURVIVOR", Rect{ 900,330,100,100 }, 10);

	//タイトルテキストのテキスト描画を行うクラス
	auto titleTextRenderer = std::make_shared<CenterTextRenderer>(_context.GetResorceManager()->
		GetFont(FontID::SoukouBig), GetColor(230, 230, 230));

	//タイトルテキストのテキスト描画クラスを渡す
	titleText->SetTextRenderer(titleTextRenderer);

	//ゲームスタートボタン
	auto startButton = std::make_unique<UI_Button>(Rect{ 700,700,500,100 });

	//ボタンのテキスト描画を行うクラス
	auto textRenderer = std::make_shared<CenterTextRenderer>(_context.GetResorceManager()->
		GetFont(FontID::SoukouMiddle), GetColor(230, 230, 230));

	//クリック時処理を指定
	startButton->SetOnClick([&_sceneManager, &_context]()
		{
			//ゲームシーンに変更
			_sceneManager.RequestChangeScene(SceneType::Game);

			//効果音を鳴らす
			_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::Button));
		});
	//ゲームスタートボタンに画像描画クラスを渡す
	startButton->SetImageRenderer(buttonRenderer);
	//ゲームスタートボタンにテキスト描画クラスを渡す
	startButton->SetTextRenderer(textRenderer);
	//テキスト指定
	startButton->SetText("Start");

	//ゲーム終了ボタン
	auto exitButton = std::make_unique<UI_Button>(Rect{ 700,850,500,100 });

	//クリック時処理を指定
	exitButton->SetOnClick([&_context]()
		{
			//Exit状態に変更
			_context.GetStateManager()->ChangeState(GameStateManager::State::Exit);

			//効果音を鳴らす
			_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::Button));
		});
	//ゲーム終了ボタンに画像描画クラスを渡す
	exitButton->SetImageRenderer(buttonRenderer);
	//ゲーム終了ボタンにテキスト描画クラスを渡す
	exitButton->SetTextRenderer(textRenderer);
	//テキスト指定
	exitButton->SetText("Exit");

	//マネージャーにUIを渡す
	_context.GetUIManager()->RequestAddUI(std::move(titleText));
	_context.GetUIManager()->RequestAddUI(std::move(startButton));
	_context.GetUIManager()->RequestAddUI(std::move(exitButton));

	auto effectManager = _context.GetEffectManager();

	//青いエフェクトを再生
	int effectID = effectManager->Play(_context.GetResorceManager()->GetEffect(EffectID::Aura),
		VGet(0.0f, 0.0f, 0.0f), false);
	//エフェクトのスケールを指定
	effectManager->SetScale(effectID, VGet(300.0f, 300.0f, 300.0f));

	//タイトルBGMを流す
	_context.GetSoundManager()->PlayBGM(_context.GetResorceManager()->GetSound(SoundID::TitleBGM));

	//マウス表示
	SetMouseDispFlag(true);
}

void Scene_Title::Update(const float _deltaTime)
{
	//カメラの座標をセット
	SetCameraPositionAndTarget_UpVecY(cameraPos, cameraLookAtPos);
}
