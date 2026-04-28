#include "pch.h"
namespace DebugCamera
{
	bool isDebugCameraEnabled = false;
}

bool DebugCamera::CameraManActive()
{
	uint64_t SingletonComponent = Memory::read<uint64_t>(m_game_assembly + Offsets::SingletonComponent::CameraMan);
	if (!Memory::IsValidCheck((void*)SingletonComponent))
		return false;

	uint64_t ComponentStatic = Memory::read<uint64_t>(SingletonComponent + 0xB8);

	if (!Memory::IsValidCheck((void*)ComponentStatic))
		return false;

	uint64_t Instance = Memory::read<uint64_t>(ComponentStatic + Offsets::SingletonComponent::SingletonInstance);

	if (!Memory::IsValidCheck((void*)Instance))
		return false;

	using FunctionPointer = int(*)(uint64_t);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Behaviour"), _("get_enabled"), _("UnityEngine"), 0)));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, Instance);
	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return result;
}


inline void TestOffse2(std::string name, uint64_t ptr, std::vector<uintptr_t> offset)
{
	for (auto realvec : offset)
	{
		auto value = *(uintptr_t*)((uintptr_t)ptr + realvec);
		if (!Memory::IsValidCheck(value))
			continue;


		Log(_("\n found %s offset at 0x%X"), name.c_str(), realvec);
		break;
	}
}

void DebugCamera::DebugCam()
{
	if (!Core::IsConnected)
		return;

	if (!Settings::Local::DebugCamera)
		return;

	if (Input::GetKeyDown(Settings::Local::DebugCameraKey.value.key.buttonData.key) && !Cursor::get_visible())
	{
		uint64_t GameManager = Memory::read<uint64_t>(m_game_assembly + Offsets::GameManager::GameManager_C);

		if (Memory::IsValidCheck((void*)GameManager))
		{
			uint64_t ConsoleSystemIndex = Memory::read<uint64_t>(GameManager + 0xB8);

			if (Memory::IsValidCheck((void*)ConsoleSystemIndex))
			{
				uint64_t Client = Memory::read<uint64_t>(ConsoleSystemIndex + Offsets::GameManager::GameManagerInstance);

				if (Memory::IsValidCheck((void*)Client))
				{
					bool CameraActive = CameraManActive();

					if (!CameraActive)
					{
						isDebugCameraEnabled = true;
						typedef void(__stdcall* A)(uint64_t, UnityString*, Vector3, quat_t, bool);

						using FunctionPointer = void(*)(uint64_t, UnityString*, Vector3, quat_t, bool);

						static auto functionPointer = reinterpret_cast<FunctionPointer>(m_game_assembly + Offsets::GameManager::CreatePrefab);
						static auto func_info = detail::g_uwd_caller->generate(functionPointer);

						detail::g_uwd_caller->call<void>(&func_info, Client, UnityString::New(_("assets/bundled/prefabs/system/debug/debug_camera.prefab")), &Vector3(), &quat_t(), true);
					}
					else if (CameraActive)
					{
						uint64_t SingletonComponent = Memory::read<uint64_t>(m_game_assembly + Offsets::SingletonComponent::CameraMan);

						if (Memory::IsValidCheck((void*)SingletonComponent))
						{
							uint64_t ComponentStatic = Memory::read<uint64_t>(SingletonComponent + 0xB8);

							if (Memory::IsValidCheck((void*)ComponentStatic))
							{
								uint64_t Instance = Memory::read<uint64_t>(ComponentStatic + Offsets::SingletonComponent::SingletonInstance);

								if (Memory::IsValidCheck((void*)Instance))
								{
									isDebugCameraEnabled = false;

									using FunctionPointer = void(*)(uint64_t, bool);
									static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Behaviour"), _("set_enabled"), _("UnityEngine"), 1)));
									static auto func_info = detail::g_uwd_caller->generate(functionPointer);

									detail::g_uwd_caller->call<void>(&func_info, Instance, false);
								}
							}
						}
					}

					using FunctionPointer = void(*)(BasePlayer*);
					static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("BasePlayer"), _("OnViewModeChanged"), _(""))));
					static auto func_info = detail::g_uwd_caller->generate(functionPointer);

					detail::g_uwd_caller->call<void>(&func_info, Core::LocalPlayer);
				}
			}
		}
	}
}

void DebugCamera::DoDebugCameraFix(uintptr_t old, uintptr_t current)
{
	Memory::write<Vector3>(current + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes()->GetPosition());
	if (Memory::IsValidCheck(old))
	{
		Memory::write<Vector3>((uintptr_t)old + Offsets::PlayerTick::eyePos, Core::LocalPlayer->GetEyes()->GetPosition());
	}
}