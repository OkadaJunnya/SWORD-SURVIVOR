#include "Scene_Clear.h"
#include "DxLib.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Text.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/CenterTextRenderer.h"

Scene_Clear::Scene_Clear(GameContext& _context, SceneManager& _sceneManager)
{
	//ボタンの画像描画を行うクラス
	auto buttonRenderer = std::make_shared<ImageButtonRenderer>(_context.GetResorceManager()->
		GetImage(ImageID::Button), Color{ 0,210,0 }, Color{ 20,255,20 }, Color{ 0,160,0 });

	//クリアテキスト
	auto clearText = std::make_unique<UI_Text>("Clear", Rect{ 900,330,100,100 }, 10);

	//クリアテキストのテキスト描画を行うクラス
	auto clearTextRenderer = std::make_shared<CenterTextRenderer>(_context.GetResorceManager()->
		GetFont(FontID::SoukouBig), GetColor(230, 230, 230));

	//クリアテキストにテキスト描画クラスを渡す
	clearText->SetTextRenderer(clearTextRenderer);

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
	_context.GetUIManager()->RequestAddUI(std::move(clearText));
	_context.GetUIManager()->RequestAddUI(std::move(titleButton));
	_context.GetUIManager()->RequestAddUI(std::move(exitButton));

	auto effectManager = _context.GetEffectManager();
	
	//花火エフェクトを再生
	int effectID = effectManager->Play(_context.GetResorceManager()->GetEffect(EffectID::FireWorks),
		VGet(0.0f, -900.0f, 0.0f), true);
	//エフェクトのスケールを指定
	effectManager->SetScale(effectID, VGet(40.0f, 40.0f, 40.0f));

	//クリア効果音を鳴らす
	_context.GetSoundManager()->PlaySE(_context.GetResorceManager()->GetSound(SoundID::Clear));

	//マウス表示
	SetMouseDispFlag(true);
}

void Scene_Clear::Update(const float _deltaTime)
{
	//カメラの座標をセット
	SetCameraPositionAndTarget_UpVecY(cameraPos, cameraLookAtPos);
}