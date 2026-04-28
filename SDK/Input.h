#pragma once

class Input {
public:
	static bool GetMouseButton(int key);
	static bool GetKey(int key);
	static bool GetKeyDown(int key);

	static bool GetAnyKey();
	static UnityString* GetInputString();

	static float GetAxis(UnityString* str);
	static Vector3 GetMousePosition();
};

