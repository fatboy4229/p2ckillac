#include "pch.h"

bool Input::GetAnyKey() {

	static auto addr = detail::resolve_icall(_("UnityEngine.Input::get_anyKey"));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(((bool(__thiscall*)())(addr)));

	return detail::g_uwd_caller->call<bool>(&func_info);
}

UnityString* Input::GetInputString() {

	static auto addr = detail::resolve_icall(_("UnityEngine.Input::get_inputString"));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(((UnityString * (__thiscall*)())(addr)));

	return detail::g_uwd_caller->call<UnityString*>(&func_info);
}

bool Input::GetMouseButton(int key)
{
	using FunctionPointer = int(*)(int);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Input"), _("GetMouseButton"), _("UnityEngine"))));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, key);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);
	return result;
}

bool Input::GetKey(int key)
{
	using FunctionPointer = int(*)(int);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Input"), _("GetKey"), _("UnityEngine"))));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, key);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);
	return result;
}

bool Input::GetKeyDown(int key)
{
	using FunctionPointer = int(*)(int);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Input"), _("GetKeyDown"), _("UnityEngine"))));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, key);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);
	return result;
}

float Input::GetAxis(UnityString* str)
{
	using FunctionPointer = float(*)(UnityString*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Input"), _("GetAxis"), _("UnityEngine"), 1)));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	return detail::g_uwd_caller->call<float>(&func_info, str);
}

Vector3 Input::GetMousePosition()
{
	using FunctionPointer = int(*)(int);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Input"), _("get_mousePosition"), _("UnityEngine"))));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	Vector3 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, nullptr);
	return data;
}