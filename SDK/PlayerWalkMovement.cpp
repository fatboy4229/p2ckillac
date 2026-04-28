#include "pch.h"

void PlayerWalkMovement::TeleportTo(Vector3 pos, BasePlayer* player)
{
	if (!Memory::IsValidCheck(this))
		return;

	using FunctionPointer = void(*)(void*, Vector3, BasePlayer*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("PlayerWalkMovement"), _("TeleportTo"), _(""))));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	return detail::g_uwd_caller->call<void>(&func_info, this, &pos, player);
}
