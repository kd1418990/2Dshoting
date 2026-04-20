#pragma once
#include "Camera.h"
#include "Cube.h"
#include "Pyramid.h"
#include "TriPrism.h"

class Scene
{
private:
	C_Cube cube;
	C_Pyramid pyramid;
	C_TriPrism triprism;
	C_Camera camera;

	int test = 0;

public:

	// ‰Šúİ’è
	void Init();

	// ‰ğ•ú
	void Release();

	// XVˆ—
	void Update();

	// •`‰æˆ—
	void Draw2D();

	// GUIˆ—
	void ImGuiUpdate();

	C_Camera* GetCamera() { return &camera; }

private:

	Scene() {}

public:
	static Scene& GetInstance()
	{
		static Scene instance;
		return instance;
	}
};

#define SCENE Scene::GetInstance()

