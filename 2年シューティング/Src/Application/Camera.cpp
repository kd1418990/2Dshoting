#include "Camera.h"

void C_Camera::Init()
{
	pos = { 0,0,0 };
	movepos = { 0,0,0 };
	angle = { 0,0,0 };
	jumpflg = false;
}

void C_Camera::Update()
{
	movepos = { 0,0,0 };

	if (GetAsyncKeyState(VK_LEFT) & 0x8000)  angle.y -= 1;
	if (GetAsyncKeyState(VK_RIGHT) & 0x8000) angle.y += 1;
	if (GetAsyncKeyState(VK_UP) & 0x8000)    angle.x -= 1;
	if (GetAsyncKeyState(VK_DOWN) & 0x8000)  angle.x += 1;

	float rad = angle.y * 3.141592f / 180.0f;
	float gravity = -1.0f;

	// 前後移動
	if (GetAsyncKeyState('W') & 0x8000) {
		movepos.x += sinf(rad) * 0.5f;
		movepos.z += cosf(rad) * 0.5f;
	}
	if (GetAsyncKeyState('S') & 0x8000) {
		movepos.x -= sinf(rad) * 0.5f;
		movepos.z -= cosf(rad) * 0.5f;
	}

	// 左右移動（ストレイフ）
	if (GetAsyncKeyState('A') & 0x8000) {
		movepos.x -= cosf(rad) * 0.5f;
		movepos.z += sinf(rad) * 0.5f;
	}
	if (GetAsyncKeyState('D') & 0x8000) {
		movepos.x += cosf(rad) * 0.5f;
		movepos.z -= sinf(rad) * 0.5f;
	}

	if (!jumpflg)
	{
		if (GetAsyncKeyState(VK_SPACE) & 0x8000)
		{
			movepos.y += 20;
			jumpflg = true;
		}
	}

	if (pos.y > 0)
	{
		movepos.y += gravity;
	}
	
	pos += movepos;

	if (pos.y <= 0)
	{
		pos.y = 0;
		jumpflg = false;
	}
}