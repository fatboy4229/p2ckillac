#include "pch.h"
Array< Transform* >* Model::boneTransforms()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("Model"), _("boneTransforms"));
	}

	return MemcpyRef<Array< Transform* >*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Array< Transform* >*, ("Model"), ("boneTransforms"), (""));
}

Transform* Model::rootBone()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("Model"), _("rootBone"));
	}

	return MemcpyRef<Transform*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Transform*, ("Model"), ("rootBone"), (""));
}

void BaseEntity::SetNetworkPosition(Vector3 pos) {
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, Vector3);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BaseEntity"), _("SetNetworkPosition"), _(""), 1)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, &pos);
}


Bounds BaseEntity::GetBounds()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("BaseEntity"), _("bounds"));
	}

	return MemcpyRef<Bounds>{reinterpret_cast<UINT_PTR>(this) + var};
}


Model* BaseEntity::model()
{
	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("BaseEntity"), _("model"));
	}

	return MemcpyRef<Model*>{reinterpret_cast<UINT_PTR>(this) + var};
	//ILField(Model*, ("BaseEntity"), ("model"), (""));
}

Vector3 BaseEntity::GetWorldVelocity() {

	if (!Memory::IsValidCheck(this))
		return Vector3();

	//"E8 ?? ?? ?? ?? 0F 57 C0 F2 0F 10 08"

	using LocalP = Vector3(*)(void*);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + Offsets::BaseEntity::GetWorldVelocity);
	if (!Memory::IsValidCheck(localPlayerFunc))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	Vector3 out;
	detail::g_uwd_caller->call<void>(&func_info, &out, this, nullptr);
	return out;
}

Vector3 BaseEntity::ClosestPoint(Vector3 point)
{
	if (!Memory::IsValidCheck(this))
		return Vector3();

	// "48 89 5C 24 08 57 48 81 EC E0 00 00 00 49 8B D8"
	//static const auto ActiveSelf = *reinterpret_cast<Vector3(**)(CBaseEntity*)>(il2cpp::method(_("BaseEntity"), _("%820265eaf9f05779513dae643004c37d77703ae1"), _("")));
	//return safe.call<Vector3>(ActiveSelf, this, point);
	 //ESPCanvas$$Update -> ShouldShow() : bool
	//Up	p	HostileNote$$Update+6CE	call    _213af5be611a81b65ecb7aabc99ae4f6067fc3da$$_71456f2407e1584af2693e33175ae2f48be1fea7
	//E8 ?? ?? ?? ?? F2 0F 10 00 F2 0F 11 44 24 70 8B 40 08 89 44 24 78 45 33 C0 48 8D 54 24 70 49 8B CF E8 ?? ?? ?? ?? 0F 2F F0
	//E8 ?? ?? ?? ?? 48 83 7B 10 00 0F 84 47 FF FF FF 80 7B 5D 00
	using LocalP = Vector3(*)(void*, Vector3);
	static auto functionPointer = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("BaseEntity"), CLOSESTPOINT_NAME, 1, _(""), _(""))));

	///LocalP localPlayerFunc = reinterpret_cast<LocalP>(m_game_assembly + 0x51850B0);
	//if (!Memory::IsValidCheck(localPlayerFunc))
		//return {};

	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, this, &point);
	return data;
}

float BaseEntity::Distance(Vector3 pos)
{
	if (!Memory::IsValidCheck(this))
		return 0.f;

	return (ClosestPoint(pos) - pos).UnityMagnitude();
	//"E8 ?? ?? ?? ?? 84 C0 75 2E 48 8B 4E 30"
	//ESPCanvas$$Update -> ShouldShow() : bool
}

void BaseEntity::ServerRPC(const char* name, Vector3 arg)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, UnityString* ,Vector3);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod2(_("BaseEntity"), _("ServerRPC"), 2, _("String"), _("UnityEngine.Vector3"), nullptr, _(""), 1)));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, UnityString::New(name), &arg);
}

void BaseEntity::ServerRPC(const char* str)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void (*)(void*, UnityString*);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod2(_("BaseEntity"), _("ServerRPC"), 1, _("String"), nullptr, nullptr, _(""), 1)));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, UnityString::New(str));
}

uintptr_t BaseEntity::FindTrigger(uint64_t TriggrClassHash)
{
	if (!Memory::IsValidCheck(this))
		return 0;

	uintptr_t triggers = this->get_triggers();
	if (!Memory::IsValidCheck(triggers))
		return 0;

	UnityList triggerList = UnityList(triggers);
	if (triggerList.GetAddress())
		return 0;

	for (int i = 0; i < triggerList.GetCount(); i++)
	{
		auto trigger = triggerList.Get(i);
		if (!Memory::IsValidCheck(trigger))
			continue;

		auto classname = reinterpret_cast<Component*>(trigger)->GetClassName_();
		auto hash = HASH_RUNTIME(classname);


		if (hash == TriggrClassHash)
			return (uintptr_t)trigger;
	}

	return 0;
}

void BaseEntity::SendSignalBroadcast(BaseEntitySignal signal, const char* str)
{
	if (!Memory::IsValidCheck(this))
		return;
	using LocalP = void (*)(void*, int, UnityString*);
	static LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BaseEntity"), _("SendSignalBroadcast"), _(""), 2)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
	return detail::g_uwd_caller->call<void>(&func_info, this, static_cast<int>(signal), UnityString::New(str));
}