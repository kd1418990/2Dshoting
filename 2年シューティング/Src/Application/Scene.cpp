#include "main.h"
#include "Scene.h"

void Scene::Draw2D()
{
	cube.Draw();
	//pyramid.Draw();
	//triprism.Draw();
}


void Scene::Update()
{
	camera.Update();
	cube.Update();
	//pyramid.Update();
	//triprism.Update();
}

void Scene::Init()
{
	cube.SetOwner(this);
	pyramid.SetOwner(this);
	triprism.SetOwner(this);

	camera.Init();
	cube.Init();
	pyramid.Init();
	triprism.Init();

	cube.SetRadius({ 200,20,200 });
	pyramid.SetRadius({ 20,20,20 });
}

void Scene::Release()
{
	
}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	// デバッグウィンドウ
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}
