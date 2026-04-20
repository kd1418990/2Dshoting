#pragma once
#include "Camera.h"

class Scene;

// 面の奥行き計算用
struct FaceDepthCube
{
	int idx;      // 面番号
	float depth;  // zの平均値
};

class C_Cube
{
public:
	KdTexture tex;

	C_Cube() :m_owner(nullptr) {}
	~C_Cube(){}

	void Init();
	void InitVertex();
	void Update();
	void Draw();
	void DrawT();
	void Sort();

	//セッター
	void SetPos(Math::Vector3 Pos) { pos = Pos; }
	void SetRadius(Math::Vector3 Radius);
	void SetAngle(Math::Vector3 Angle) { angle = Angle; }
	void SetOwner(Scene* owner) { m_owner = owner; }

	//ゲッター

private:

	Scene* m_owner;

	const int Vertex_MAX = 8.0f;
	const int Face_MAX = 6.0f;
	const int FaceVer_MAX = 4.0f;

	// 半径
	Math::Vector3 radius;

	// 立方体の8頂点（中心を(0,0,0)、サイズ↑radius）
	Math::Vector3 Vertex[8];

	int faces[6][4] = {
						{4,7,6,5}, // 前面
						{0,1,2,3}, // 背面
						{0,4,5,1}, // 底面
						{3,2,6,7}, // 上面
						{1,5,6,2}, // 右面
						{0,3,7,4}  // 左面
	};
	
	// 6面の色
	//Math::Color colors[6] = {
	//						  {0,0,1,1}, // 青
	//						  {1,0,0,1}, // 赤
	//						  {0,1,0,1}, // 緑
	//						  {1,1,0,1}, // 黄
	//						  {1,0,1,1}, // 紫
	//						  {0,1,1,1}  // 水色
	//};
	Math::Color colors[6] = { {0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1 } };

	// 面の奥行き計算用構造体変数宣言
	struct FaceDepthCube faceDepths[6];

	// 回転角度
	Math::Vector3 angle;

	// 回転後の3D座標 (x, y, z)
	Math::Vector3 rot[8];

	// 中心点
	Math::Vector3 pos;

	// ワールド座標(rot + pos)
	Math::Vector3 world[8];

	// 投影後の2D座標 (x, y)
	Math::Vector2 screen[8];

};