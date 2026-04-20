#pragma once

class C_Camera
{
public:

	C_Camera(){}
	~C_Camera(){}

	void Init();
	void Update();

	//ÉQÉbÉ^Å[
	Math::Vector3 GetPos() { return pos; }
	Math::Vector3 GetAngle() { return angle; }

private:

	Math::Vector3 pos;
	Math::Vector3 movepos;
	Math::Vector3 angle;

	bool jumpflg;
};