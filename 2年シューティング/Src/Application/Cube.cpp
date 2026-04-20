#include "Cube.h"
#include "Scene.h"

void C_Cube::Init()
{
	tex.Load("Texture/back2.jpg");

	radius = { 50,50,50 };
	InitVertex();

	for (int i = 0; i < Face_MAX; i++)
	{
		faceDepths[i] = { 0,0 };
	}

	angle = { 0,0,0 };

	for (int i = 0;i < Vertex_MAX;i++)
	{
		rot[i] = { 0,0,0 };
	}

	pos = { 0,-25,0 };

	for (int i = 0; i < Vertex_MAX; i++)
	{
		world[i] = { 0,0,0 };
	}

	for (int i = 0;i < Vertex_MAX;i++)
	{
		screen[i] = { 0,0 };
	}
}

void C_Cube::InitVertex()
{
	Vertex[0] = { -radius.x, -radius.y, -radius.z }; // 左下奥
	Vertex[1] = {  radius.x, -radius.y, -radius.z }; // 右下奥
	Vertex[2] = {  radius.x,  radius.y, -radius.z }; // 右上奥
	Vertex[3] = { -radius.x,  radius.y, -radius.z }; // 左上奥
	Vertex[4] = { -radius.x, -radius.y,  radius.z }; // 左下手前
	Vertex[5] = {  radius.x, -radius.y,  radius.z }; // 右下手前
	Vertex[6] = {  radius.x,  radius.y,  radius.z }; // 右上手前
	Vertex[7] = { -radius.x,  radius.y,  radius.z }; // 左上手前
}

void C_Cube::Update()
{
	C_Camera* camera = m_owner->GetCamera();

	// X軸回転
	if (GetAsyncKeyState('X') & 0x8000)angle.x += 1;
	// Y軸回転
	if (GetAsyncKeyState('Y') & 0x8000)angle.y += 1;
	// Z軸回転
	if (GetAsyncKeyState('Z') & 0x8000)angle.z += 1;

	// 立方体移動
	if (GetAsyncKeyState('1') & 0x8000)pos.x -= 1;
	if (GetAsyncKeyState('2') & 0x8000)pos.x += 1;
	if (GetAsyncKeyState('3') & 0x8000)pos.y -= 1;
	if (GetAsyncKeyState('4') & 0x8000)pos.y += 1;
	if (GetAsyncKeyState('5') & 0x8000)pos.z -= 1;
	if (GetAsyncKeyState('6') & 0x8000)pos.z += 1;

	// 立方体
	for (int i = 0; i < Vertex_MAX; i++)
	{
		float x = Vertex[i].x;
		float y = Vertex[i].y;
		float z = Vertex[i].z;

		// 回転行列
		// X軸回転
		float y1 = y * cos(ToRadians(angle.x)) - z * sin(ToRadians(angle.x));
		float z1 = y * sin(ToRadians(angle.x)) + z * cos(ToRadians(angle.x));
		y = y1;
		z = z1;

		// Y軸回転
		float x2 = x * cos(ToRadians(angle.y)) + z * sin(ToRadians(angle.y));
		float z2 = -x * sin(ToRadians(angle.y)) + z * cos(ToRadians(angle.y));
		x = x2;
		z = z2;

		// Z軸回転
		float x3 = x * cos(ToRadians(angle.z)) - y * sin(ToRadians(angle.z));
		float y3 = x * sin(ToRadians(angle.z)) + y * cos(ToRadians(angle.z));
		x = x3;
		y = y3;

		// 回転後の3D座標を保持
		rot[i] = { x,y,z };

		// 移動後の3D座標を保持
		world[i] = { rot[i] + pos };
	}
	
	float fov = 30.0f; // 視野角(角度)
	float focalLength = 1.0f / tan(ToRadians(fov / 2.0f)) * 100; // 投影倍率焦点距離(遠近感の強さ)

	// カメラ
	for (int i = 0; i < Vertex_MAX; i++)
	{
		// カメラ基準に変換(カメラ位置との差をとる)
		float x = world[i].x - camera->GetPos().x;
		float y = world[i].y - camera->GetPos().y;
		float z = world[i].z - camera->GetPos().z;

		// カメラ回転（逆回転を適用）
		float y1 = y * cos(ToRadians(-camera->GetAngle().x)) - z * sin(ToRadians(-camera->GetAngle().x));
		float z1 = y * sin(ToRadians(-camera->GetAngle().x)) + z * cos(ToRadians(-camera->GetAngle().x));
		y = y1;
		z = z1;

		float x2 = x * cos(ToRadians(-camera->GetAngle().y)) + z * sin(ToRadians(-camera->GetAngle().y));
		float z2 = -x * sin(ToRadians(-camera->GetAngle().y)) + z * cos(ToRadians(-camera->GetAngle().y));
		x = x2; 
		z = z2;

		// 投影
		if (z < 1.0f) z = 1.0f;	// 0の場合は計算不能になり、負の数は逆方向に投影されて画面がひっくり返るような結果になるので防止処理
		screen[i].x = (x * focalLength) / z;
		screen[i].y = (y * focalLength) / z;
	}
}

void C_Cube::Draw()
{
	Sort();

	// ソート順に描画
	for (int k = 0; k < Face_MAX; k++)
	{
		int f = faceDepths[k].idx;
		int v0 = faces[f][0];
		int v1 = faces[f][1];
		int v2 = faces[f][2];
		int v3 = faces[f][3];

		// 投影後の2D座標で描画する
		SHADER.m_spriteShader.DrawTriangle(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &colors[f], true);
		SHADER.m_spriteShader.DrawTriangle(screen[v0].x, screen[v0].y, screen[v2].x, screen[v2].y, screen[v3].x, screen[v3].y, &colors[f], true);
		Math::Color edgeColor = { 0, 0, 0, 1.0f };
		SHADER.m_spriteShader.DrawLine(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, &edgeColor);
		SHADER.m_spriteShader.DrawLine(screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &edgeColor);
		SHADER.m_spriteShader.DrawLine(screen[v2].x, screen[v2].y, screen[v3].x, screen[v3].y, &edgeColor);
		SHADER.m_spriteShader.DrawLine(screen[v3].x, screen[v3].y, screen[v0].x, screen[v0].y, &edgeColor);
	}
}

void C_Cube::DrawT()
{
	Sort();

	// ソート順に描画
	for (int k = 0; k < Face_MAX; k++)
	{
		int f = faceDepths[k].idx;
		int v0 = faces[f][0];
		int v1 = faces[f][1];
		int v2 = faces[f][2];
		int v3 = faces[f][3];

		//Math::Rectangle rec = { 0,0,1000,1000 };
		Math::Rectangle rec = { 0,0,2250,2250 };
		//Math::Rectangle rec = { 0,0,64,64 };

		// 投影後の2D座標で描画する
		SHADER.m_spriteShader.DrawTex4(&tex, screen[v1], screen[v2], screen[v0], screen[v3], &rec);
	}
}

void C_Cube::Sort()
{
	C_Camera* camera = m_owner->GetCamera();

	for (int f = 0; f < Face_MAX; f++)
	{
		float avgX = 0, avgY = 0, avgZ = 0;
		for (int v = 0; v < FaceVer_MAX; v++)
		{
			int fv = faces[f][v];
			avgX += world[fv].x;
			avgY += world[fv].y;
			avgZ += world[fv].z;
		}
		avgX /= (float)FaceVer_MAX;
		avgY /= (float)FaceVer_MAX;
		avgZ /= (float)FaceVer_MAX;

		// カメラ基準に変換(カメラ位置との差をとる)
		float x = avgX - camera->GetPos().x;
		float y = avgY - camera->GetPos().y;
		float z = avgZ - camera->GetPos().z;

		// カメラの逆回転を適用(Updateと同じ)
		// X軸
		float y1 = y * cos(ToRadians(-camera->GetAngle().x)) - z * sin(ToRadians(-camera->GetAngle().x));
		float z1 = y * sin(ToRadians(-camera->GetAngle().x)) + z * cos(ToRadians(-camera->GetAngle().x));
		y = y1;
		z = z1;

		// Y軸
		float x2 = x * cos(ToRadians(-camera->GetAngle().y)) + z * sin(ToRadians(-camera->GetAngle().y));
		float z2 = -x * sin(ToRadians(-camera->GetAngle().y)) + z * cos(ToRadians(-camera->GetAngle().y));
		x = x2;
		z = z2;

		// 深度を距離で算出(カメラから面の中心までの距離)
		float dist = sqrtf(x * x + y * y + z * z);

		faceDepths[f].idx = f;
		faceDepths[f].depth = dist;
	}

	// ソート（奥→手前）
	for (int i = 0; i < Face_MAX; i++)
	{
		for (int j = i + 1; j < Face_MAX; j++)
		{
			if (faceDepths[i].depth < faceDepths[j].depth)
			{
				FaceDepthCube tmp = faceDepths[i];
				faceDepths[i] = faceDepths[j];
				faceDepths[j] = tmp;
			}
		}
	}
}

void C_Cube::SetRadius(Math::Vector3 Radius)
{
	radius = Radius;
	InitVertex();
}
