#include "Scene_GameOver.h"
#include "DxLib.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Text.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"


Scene_GameOver::Scene_GameOver(GameContext& _context, SceneManager& _sceneManager)
{
	//ボタンの画像描画を行うクラス
	auto buttonRenderer = std::make_shared<ImageButtonRenderer>(_context.GetResorceManager()->
		GetImage(ImageID::Button), Color{ 0,210,0 }, Color{ 20,255,20 }, Color{ 0,160,0 });

	//ゲームオーバーテキスト
	auto gameOverText = std::make_unique<UI_Text>("GameOver", Rect{ 900,330,100,100 }, 10);

	//ゲームオーバーテキストのテキスト描画を行うクラス
	auto gameOverTextRenderer = std::make_shared<CenterTextRenderer>(_context.GetResorceManager()->
		GetFont(FontID::SoukouBig), GetColor(230, 230, 230));

	//ゲームオーバーテキストにテキスト描画クラスを渡す
	gameOverText->SetTextRenderer(gameOverTextRenderer);

	//タイトルに戻るボタン
	auto titleButton = std::make_unique<UI_Button>(Rect{ 700,700,500,100 });

	//ボタンのテキスト描画を行うクラス
	auto buttonTextRenderer = std::make_shared<CenterTextRenderer>(_context.GetResorceManager()->
		GetFont(FontID::SoukouMiddle), GetColor(230, 230, 230));

	//クリック時処理を指定
	titleButton->SetOnClick([&_sceneManager, &_context]()
		{
			//タイトルシーンに変更
			_sceneManager.RequestChangeScene(SceneType::Title);

			//効果音を鳴らす
			_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::Button));
		});
	//タイトルに戻るボタンに画像描画クラスを渡す
	titleButton->SetImageRenderer(buttonRenderer);
	//タイトルに戻るボタンにテキスト描画クラスを渡す
	titleButton->SetTextRenderer(buttonTextRenderer);
	//テキスト指定
	titleButton->SetText("ReturnTitle");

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
	exitButton->SetTextRenderer(buttonTextRenderer);
	//テキスト指定
	exitButton->SetText("Exit");

	//マネージャーにUIを渡す
	_context.GetUIManager()->RequestAddUI(std::move(gameOverText));
	_context.GetUIManager()->RequestAddUI(std::move(titleButton));
	_context.GetUIManager()->RequestAddUI(std::move(exitButton));

	auto effectManager = _context.GetEffectManager();

	//赤いエフェクトを再生
	int effectID = effectManager->Play(_context.GetResorceManager()->GetEffect(EffectID::Barrior),
		VGet(-200.0f, -400.0f, 0.0f), true);
	//エフェクトのスケールを指定
	effectManager->SetScale(effectID, VGet(150.0f, 150.0f, 150.0f));

	//ゲームオーバー効果音を鳴らす
	_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::GameOver));

	//マウス表示
	SetMouseDispFlag(true);
}

void Scene_GameOver::Update(const float _deltaTime)
{
	//カメラの座標をセット
	SetCameraPositionAndTarget_UpVecY(cameraPos, cameraLookAtPos);
}
