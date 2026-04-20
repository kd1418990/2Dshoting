#pragma once
#include "Camera.h"

class Scene;

// 面の奥行き計算用
struct FaceDepthTriPrism
{
	int idx;
	float depth;
};

class C_TriPrism
{
public:

	C_TriPrism() {}
	~C_TriPrism() {}

	void Init();
	void InitVertex();
	void Update();
	void Draw();
	void Sort();

	// セッター
	void SetPos(Math::Vector3 Pos) { pos = Pos; }
	void SetRadius(Math::Vector3 Radius);
	void SetAngle(Math::Vector3 Angle) { angle = Angle; }
	void SetOwner(Scene* owner) { m_owner = owner; }


private:

	Scene* m_owner;

	const int Vertex_MAX = 6;   // 頂点6つ（三角形×2）
	const int Face_MAX = 5;     // 5面（三角×2 + 四角×3）
	const int FaceVer_MAX = 4;  // 最大4頂点

	Math::Vector3 radius;

	Math::Vector3 Vertex[6];
	int faces[5][4] = {
						{0,1,2,-1}, // 上面（三角）
						{3,4,5,-1}, // 下面（三角）
						{0,3,4,1},  // 側面1
						{1,4,5,2},  // 側面2
						{2,5,3,0}   // 側面3（背面）
	};

	Math::Color colors[5] = {
							  {1,0,0,1}, // 赤
							  {0,1,0,1}, // 緑
							  {0,0,1,1}, // 青
							  {1,1,0,1}, // 黄
							  {0,1,1,1}  // 水色
	};
	//Math::Color colors[5] = { {0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1},{0,0,1,1} };

	struct FaceDepthTriPrism faceDepths[5];

	Math::Vector3 angle;
	Math::Vector3 rot[6];
	Math::Vector3 pos;
	Math::Vector3 world[6];
	Math::Vector2 screen[6];

};
