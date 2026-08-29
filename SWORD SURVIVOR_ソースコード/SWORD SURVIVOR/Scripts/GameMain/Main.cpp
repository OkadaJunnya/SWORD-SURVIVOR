#include "DxLib.h"
#include "Game.h"
#include <EffekseerForDXLib.h> 

int WindowSizeX = 1920;
int WindowSizeY = 1080;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	ChangeWindowMode(TRUE);

	//描画先を裏画面に設定
	SetDrawScreen(DX_SCREEN_BACK);

	SetGraphMode(WindowSizeX, WindowSizeY, 32);
	SetWindowSizeExtendRate(1.0f);

	SetUseDirect3DVersion(DX_DIRECT3D_11);

	if (DxLib_Init() == -1)		//ＤＸライブラリ初期化処理
	{
		return -1;			//エラーが起きたら直ちに終了
	}

	if (Effekseer_Init(8000) == -1) 
	{
		DxLib_End(); 
		return -1;
	}

	//フルスクリーンウインドウの切り替えでリソースが消えるのを防ぐ。
	SetChangeScreenModeGraphicsSystemResetFlag(FALSE);
	//DXライブラリのデバイスロストした時のコールバックを設定する。
	Effekseer_SetGraphicsDeviceLostCallbackFunctions();
	

	SetChangeScreenModeGraphicsSystemResetFlag(FALSE);

	// ScreenFlipを実行しても垂直同期信号を待たない
	SetWaitVSyncFlag(FALSE);
	//Zバッファへの書き込みを有効にする
	SetUseZBufferFlag(TRUE);
	SetWriteZBufferFlag(TRUE);
	//環境光
	SetGlobalAmbientLight(GetColorF(0.6f, 0.6f, 0.6f, 1));

	//メインライト
	SetLightDirection(VGet(-0.5f, -1.0f, -0.3f));
	SetLightDifColor(GetColorF(1, 1, 1, 1));
	
	//2つ目のライト
	int light = CreateDirLightHandle(VGet(1, 1, 1));
	SetLightDifColorHandle(light, GetColorF(1, 1, 1, 1));

	Game game;

	//ゲームの初期化
	bool succes = game.Initialize();

	//初期化ができたなら
	while (succes)
	{
		//スクリーンに描かれたものを削除
		ClearDrawScreen();

		//ゲームを更新
		game.Update();

		//DXライブラリのカメラとEffekseerのカメラを同期する。
		Effekseer_Sync3DSetting();

		//ゲームを描画
		game.Draw();

		//裏画面に描画されたものを表示
		ScreenFlip();

		//ウィンドウが終了したまたは、ゲーム終了フラグがtrueなら
		if (ProcessMessage() != 0 || game.CheckExit())
		{
			//ゲーム終了
			break;
		}
	}

	// Effekseerを終了する。
	Effkseer_End();
	DxLib_End();				//ＤＸライブラリ使用の終了処理

	return 0;				//ソフトの終了 
}