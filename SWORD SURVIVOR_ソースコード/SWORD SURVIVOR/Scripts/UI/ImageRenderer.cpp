#include "ImageRenderer.h"
#include "DxLib.h"

void ImageRenderer::Draw(const int _image, const Rect _rect)
{
	//Rect‚Ì’l‚É‡‚í‚¹‚Ä•`‰æ
	DrawExtendGraph(_rect.x, _rect.y, _rect.x + _rect.w, _rect.y + _rect.h, _image, TRUE);
}
