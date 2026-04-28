#pragma once


class LocalPlayer {
public:
	static BasePlayer* GetLocalPlayer();
	static void ItemCommand(int uid, const char* msg);
};