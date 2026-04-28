#include "pch.h"

BasePlayer* LocalPlayer::GetLocalPlayer()
{
    ILCallOffset(BasePlayer*, BasePlayer * (*)(), Offsets::LocalPlayer::GetEntity );
}

void LocalPlayer::ItemCommand(int uid, const char* msg)
{
    ILCallOffset(void, void (*)(int, UnityString*), Offsets::LocalPlayer::ItemCommand,uid, UnityString::New(msg) );
}