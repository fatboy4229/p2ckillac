#pragma once


namespace DebugCamera
{
	extern bool isDebugCameraEnabled;

	bool CameraManActive();
	void DebugCam();

	void DoDebugCameraFix(uintptr_t old, uintptr_t current);
}