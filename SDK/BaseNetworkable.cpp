#include "pch.h"

long long BaseNetworkable::prefabID()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("BaseNetworkable"), _("prefabID"));
	}

	return MemcpyRef<long long>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(long long, ("BaseNetworkable"), ("prefabID"), (""));
}

PlayerItem* BaseNetworkable::worldItem()
{
	if (!Memory::IsValidCheck(this))
		return 0;

	return MemcpyRef<PlayerItem*>{reinterpret_cast<UINT_PTR>(this) + Offsets::WorldItem::Item};
}