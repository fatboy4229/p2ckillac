#include "pch.h"


Texture2D* Sprite::GetTexture()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = Texture2D * (*)(void*);
	static 	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Sprite"), _("get_texture"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<Texture2D*>(&func_info, this);
}

Rect Sprite::GetRect()
{
	if (!Memory::IsValidCheck(this))
		return {};

	using LocalP = void (*)(void*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Sprite"), _("get_rect"), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	Rect data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this);
	return data;
}


Sprite* ItemDefinition::GetIconSprite(int lol)
{
	if (!Memory::IsValidCheck(this))
		return {};

	ILCallOffset(Sprite*, Sprite * (*)(void*, int), Offsets::ItemDefinition::GetIconSprite, this, lol);
}

unsigned int ItemDefinition::itemid()
{
	if (!Memory::IsValidCheck(this))
		return {};
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("ItemDefinition"), _("itemid"));
	}

	return MemcpyRef<unsigned int>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(unsigned int, ("ItemDefinition"), ("itemid"), (""));
}

int ItemDefinition::category()
{
	if (!Memory::IsValidCheck(this))
		return {};
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("ItemDefinition"), _("category"));
	}

	return Memory::read<int>(this + var);
	//ILField(int, ("ItemDefinition"), ("category"), (""));
}

UnityString* Phrase::Translated()
{
	if (!Memory::IsValidCheck(this))
		return {};

	//public virtual string %
	ILCallOffset(UnityString*, UnityString * (*)(void*), Offsets::ItemDefinition::GetTranslated, this);
}

UnityString* ItemDefinition::GetDisplayName()
{
	if (!Memory::IsValidCheck(this))
		return {};

	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("ItemDefinition"), _("displayName"));
	}

	auto translatePhrase = Memory::read<Phrase*>(reinterpret_cast<uintptr_t>(this) + var);


	return translatePhrase->Translated();
}

ItemDefinition* HeldEntity::GetOwnerItemDefinition()
{
	if (!Memory::IsValidCheck(this))
		return {};

	ILCallOffset(ItemDefinition*, ItemDefinition * (*)(void*), Offsets::BasePlayer::OwnerItemDefinition, this);
}

BasePlayer* HeldEntity::GetOwnerPlayer()
{
	if (!Memory::IsValidCheck(this))
		return {};

	ILCallOffset(BasePlayer*, BasePlayer * (*)(void*), Offsets::HeldEntity::GetOwnerPlayer, this);
}