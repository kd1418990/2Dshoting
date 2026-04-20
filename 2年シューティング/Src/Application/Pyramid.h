#pragma once
#include "Camera.h"

class Scene;

// 面の奥行き計算用
struct FaceDepthPyramid
{
	int idx;
	float depth;
};

class C_Pyramid
{
public:

	C_Pyramid() {}
	~C_Pyramid() {}

	void Init();
	void InitVertex();
	void Update();
	void Draw();
	void Sort();

	//セッター
	void SetPos(Math::Vector3 Pos) { pos = Pos; }
	void SetRadius(Math::Vector3 Radius);
	void SetAngle(Math::Vector3 Angle) { angle = Angle; }
	void SetOwner(Scene* owner) { m_owner = owner; }

private:

	Scene* m_owner;

	const int Vertex_MAX = 5;	// 頂点数（底4 + 頂点1）
	const int Face_MAX = 5;		// 面数（底1 + 側4）
	const int FaceVer_MAX = 4;	// 各面の最大頂点数

	Math::Vector3 radius; // 半径（幅・高さ・奥行）

	Math::Vector3 Vertex[5]; // 頂点リスト
	int faces[5][4] = {
						{0,1,2,3},  // 底面
						{0,1,4,-1}, // 側面1
						{1,2,4,-1}, // 側面2
						{2,3,4,-1}, // 側面3
						{3,0,4,-1}  // 側面4
	};

	Math::Color colors[5] = {
							  {0,0,1,1},  // 青
							  {1,0,0,1},  // 赤
							  {0,1,0,1},  // 緑
							  {1,1,0,1},  // 黄
							  {1,0,1,1}   // 紫
	};
	//Math::Color colors[5] = { {0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1} };

	FaceDepthPyramid faceDepths[5];

	Math::Vector3 angle;	// 回転角度
	Math::Vector3 rot[5];	// 回転後の座標
	Math::Vector3 pos;		// 位置
	Math::Vector3 world[5];	// ワールド座標
	Math::Vector2 screen[5];// 投影後の座標
};
