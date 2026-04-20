#include "TriPrism.h"
#include "Scene.h"

void C_TriPrism::Init()
{
	radius = { 50,30,50 };
	InitVertex();

	for (int i = 0; i < Face_MAX; i++)
	{
		faceDepths[i] = { 0,0 };
	}

	angle = { 0,0,0 };
	
	for (int i = 0; i < Vertex_MAX; i++)
	{
		rot[i] = { 0,0,0 };
	}

	pos = { 0,0,0 };

	for (int i = 0; i < Vertex_MAX; i++)
	{
		world[i] = { 0,0,0 };
	}

	for (int i = 0; i < Vertex_MAX; i++)
	{
		screen[i] = { 0,0 };
	}
}

void C_TriPrism::InitVertex()
{
	// ã‚ÌŽOŠp
	Vertex[0] = { radius.x,  radius.y,  radius.z };		// ‰Eã‘O
	Vertex[1] = { -radius.x,  radius.y,  radius.z };	// ¶ã‘O
	Vertex[2] = { 0,  radius.y, -radius.z };			// ’†‰›ãŒã

	// ‰º‚ÌŽOŠp
	Vertex[3] = { radius.x, -radius.y,  radius.z };		// ‰E‰º‘O
	Vertex[4] = { -radius.x, -radius.y,  radius.z };	// ¶‰º‘O
	Vertex[5] = { 0, -radius.y, -radius.z };			// ’†‰›‰ºŒã
}

void C_TriPrism::Update()
{
	C_Camera* camera = m_owner->GetCamera();

	if (GetAsyncKeyState('X') & 0x8000) angle.x += 1;
	if (GetAsyncKeyState('Y') & 0x8000) angle.y += 1;
	if (GetAsyncKeyState('Z') & 0x8000) angle.z += 1;

	if (GetAsyncKeyState('1') & 0x8000) pos.x -= 1;
	if (GetAsyncKeyState('2') & 0x8000) pos.x += 1;
	if (GetAsyncKeyState('3') & 0x8000) pos.y -= 1;
	if (GetAsyncKeyState('4') & 0x8000) pos.y += 1;
	if (GetAsyncKeyState('5') & 0x8000) pos.z -= 1;
	if (GetAsyncKeyState('6') & 0x8000) pos.z += 1;

	// ’¸“_•ÏŠ·
	for (int i = 0; i < Vertex_MAX; i++)
	{
		float x = Vertex[i].x;
		float y = Vertex[i].y;
		float z = Vertex[i].z;

		// ‰ñ“]
		float y1 = y * cos(ToRadians(angle.x)) - z * sin(ToRadians(angle.x));
		float z1 = y * sin(ToRadians(angle.x)) + z * cos(ToRadians(angle.x));
		y = y1; z = z1;

		float x2 = x * cos(ToRadians(angle.y)) + z * sin(ToRadians(angle.y));
		float z2 = -x * sin(ToRadians(angle.y)) + z * cos(ToRadians(angle.y));
		x = x2; z = z2;

		float x3 = x * cos(ToRadians(angle.z)) - y * sin(ToRadians(angle.z));
		float y3 = x * sin(ToRadians(angle.z)) + y * cos(ToRadians(angle.z));
		x = x3; y = y3;

		rot[i] = { x,y,z };
		world[i] = rot[i] + pos;
	}

	float fov = 30.0f;
	float focalLength = 1.0f / tan(ToRadians(fov / 2.0f)) * 100;

	// ƒJƒƒ‰ˆ—{“Š‰e
	for (int i = 0; i < Vertex_MAX; i++)
	{
		float x = world[i].x - camera->GetPos().x;
		float y = world[i].y - camera->GetPos().y;
		float z = world[i].z - camera->GetPos().z;

		float y1 = y * cos(ToRadians(-camera->GetAngle().x)) - z * sin(ToRadians(-camera->GetAngle().x));
		float z1 = y * sin(ToRadians(-camera->GetAngle().x)) + z * cos(ToRadians(-camera->GetAngle().x));
		y = y1; z = z1;

		float x2 = x * cos(ToRadians(-camera->GetAngle().y)) + z * sin(ToRadians(-camera->GetAngle().y));
		float z2 = -x * sin(ToRadians(-camera->GetAngle().y)) + z * cos(ToRadians(-camera->GetAngle().y));
		x = x2; z = z2;

		if (z < 1.0f) z = 1.0f;
		screen[i].x = (x * focalLength) / z;
		screen[i].y = (y * focalLength) / z;
	}
}

void C_TriPrism::Draw()
{
	Sort();

	for (int k = 0; k < Face_MAX; k++)
	{
		int f = faceDepths[k].idx;

		int v0 = faces[f][0];
		int v1 = faces[f][1];
		int v2 = faces[f][2];
		int v3 = faces[f][3];

		if (v3 == -1)
		{
			// ŽOŠp–Ê
			SHADER.m_spriteShader.DrawTriangle(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &colors[f], true);
			Math::Color edgeColor = { 0, 0, 0, 1.0f };
			SHADER.m_spriteShader.DrawLine(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, &edgeColor);
			SHADER.m_spriteShader.DrawLine(screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &edgeColor);
			SHADER.m_spriteShader.DrawLine(screen[v2].x, screen[v2].y, screen[v0].x, screen[v0].y, &edgeColor);
		}
		else
		{
			// ŽlŠp–Ê
			SHADER.m_spriteShader.DrawTriangle(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &colors[f], true);
			SHADER.m_spriteShader.DrawTriangle(screen[v0].x, screen[v0].y, screen[v2].x, screen[v2].y, screen[v3].x, screen[v3].y, &colors[f], true);
			Math::Color edgeColor = { 0, 0, 0, 1.0f };
			SHADER.m_spriteShader.DrawLine(screen[v0].x, screen[v0].y, screen[v1].x, screen[v1].y, &edgeColor);
			SHADER.m_spriteShader.DrawLine(screen[v1].x, screen[v1].y, screen[v2].x, screen[v2].y, &edgeColor);
			SHADER.m_spriteShader.DrawLine(screen[v2].x, screen[v2].y, screen[v3].x, screen[v3].y, &edgeColor);
			SHADER.m_spriteShader.DrawLine(screen[v3].x, screen[v3].y, screen[v0].x, screen[v0].y, &edgeColor);
		}
	}
}

void C_TriPrism::Sort()
{
	C_Camera* camera = m_owner->GetCamera();

	for (int f = 0; f < Face_MAX; f++)
	{
		float avgX = 0, avgY = 0, avgZ = 0;
		int count = 0;

		for (int v = 0; v < FaceVer_MAX; v++)
		{
			if (faces[f][v] == -1) break;
			int fv = faces[f][v];
			avgX += world[fv].x;
			avgY += world[fv].y;
			avgZ += world[fv].z;
			count++;
		}

		avgX /= count;
		avgY /= count;
		avgZ /= count;

		float x = avgX - camera->GetPos().x;
		float y = avgY - camera->GetPos().y;
		float z = avgZ - camera->GetPos().z;

		float y1 = y * cos(ToRadians(-camera->GetAngle().x)) - z * sin(ToRadians(-camera->GetAngle().x));
		float z1 = y * sin(ToRadians(-camera->GetAngle().x)) + z * cos(ToRadians(-camera->GetAngle().x));
		y = y1; z = z1;

		float x2 = x * cos(ToRadians(-camera->GetAngle().y)) + z * sin(ToRadians(-camera->GetAngle().y));
		float z2 = -x * sin(ToRadians(-camera->GetAngle().y)) + z * cos(ToRadians(-camera->GetAngle().y));
		x = x2; z = z2;

		float dist = sqrtf(x * x + y * y + z * z);
		faceDepths[f] = { f, dist };
	}

	for (int i = 0; i < Face_MAX - 1; i++)
	{
		for (int j = i + 1; j < Face_MAX; j++)
		{
			if (faceDepths[i].depth < faceDepths[j].depth)
			{
				FaceDepthTriPrism tmp = faceDepths[i];
				faceDepths[i] = faceDepths[j];
				faceDepths[j] = tmp;
			}
		}
	}
}

void C_TriPrism::SetRadius(Math::Vector3 Radius)
{
	radius = Radius;
	InitVertex();
}
