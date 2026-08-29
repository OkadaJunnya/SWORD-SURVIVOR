#include "ChoiceBuffUIFactory.h"
#include "../UI/UI_Button.h"
#include "../UI/UI_Text.h"
#include "DxLib.h"

std::unique_ptr<UIElement> ChoiceBuffUIFactory::Create(std::vector<ChoiceData> _datas, Player& _player,
    GameContext* _context)
{
    //データを移す
    datas = std::move(_datas);
    context = _context;

    //バフ選択キャンバス
    auto choiceBuffCanvas = std::make_unique<UI_Canvas>(Rect{ 0,0,0,0 }, -1);

    choiceBuffCanvasRef = choiceBuffCanvas.get();

    //データサイズをカウントに変換
    int count = (int)datas.size();

    //カウントに応じて配置を変える
    int totalWidth = uiWidth * count + spacing * (count - 1);

    //X座標の開始位置
    int startX = centerX - totalWidth / 2;

    //サイズ分UIを生成
    for (int i = 0; i < count; i++)
    {
        //位置を調整
        int x = startX + i * (uiWidth + spacing);
        auto choiceButton = std::make_unique<UI_Button>(Rect{ x,y,uiWidth,uiHeight });

        if (imageRenderer)
        {
            //画像描画を行うクラスを指定
            choiceButton->SetImageRenderer(imageRenderer);
        }
        if (describeTextRenderer)
        {
            //テキスト描画を行うクラスを指定
            choiceButton->SetTextRenderer(describeTextRenderer);
        }

        //説明文をボタンに渡す
        choiceButton->SetText(datas[i].description);

        //選択時の処理を指定
        choiceButton->SetOnClick([this, &_player, i]()
            {
                //バフの追加
                datas[i].effect->Apply(_player);

                SetMouseDispFlag(false);

                if (choiceBuffCanvasRef)
                {
                    //バフ選択キャンバスを削除
                    choiceBuffCanvasRef->SetDestroy(true);
                    choiceBuffCanvasRef = nullptr;
                }
                if (context)
                {
                    //プレイ状態に変更
                    context->GetStateManager()->ChangeState(GameStateManager::State::Play);
                    //効果音を鳴らす
                    context->GetSoundManager()->PlaySE(context->GetResorceManager()->GetSound(SoundID::Button));
                }
            });

        //バフの名前UI
        auto buffNameText = std::make_unique<UI_Text>(datas[i].name, Rect{ x + 10,y + 20,uiWidth,uiHeight });
        if (nameTextRenderer)
        {
            //テキスト描画を行うクラスを指定
            buffNameText->SetTextRenderer(nameTextRenderer);
        }

        //キャンバスに追加
        choiceBuffCanvas->RequestAddChild(std::move(choiceButton));
        choiceBuffCanvas->RequestAddChild(std::move(buffNameText));
    }

    return std::move(choiceBuffCanvas);
}
