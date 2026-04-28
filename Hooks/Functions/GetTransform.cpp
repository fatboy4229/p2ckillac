#include "pch.h"

#define CALLED_BY(func,off) (reinterpret_cast<std::uint64_t>(_ReturnAddress()) > func && reinterpret_cast<std::uint64_t>(_ReturnAddress()) < func + off)

int NewProjectileID( BasePlayer* instance )
{
	//0x1302770
	using FunctionPointer = int( * )( BasePlayer* );
	static auto functionPointer = reinterpret_cast< FunctionPointer >( m_game_assembly + Offsets::BasePlayer::NewProjectileID );
	static auto func_info = detail::g_uwd_caller->generate( functionPointer );

	return detail::g_uwd_caller->call<int>( &func_info, instance );
}

int NewProjID( BasePlayer* player )
{
	if ( !Memory::IsValidCheck( player ) )
		return 0;

	int current = player->get_maxProjectileID( );

	// write back incremented value for the next call
	player->set_maxProjectileID( current );

	return current; // or return current if you want the exact sequence
}

void ProcessRaidEffectee( bool opt, EffectType type, const Vector3& worldPos ) {
	if ( !opt )
		return;

	ProcessedEffect key{ worldPos, type };

	if ( processedEffects.find( key ) != processedEffects.end( ) )
		return;

	processedEffects.insert( key );

	for ( auto& raid : Cache::raids ) {
		if ( raid.position.Distance( worldPos ) < static_cast< float >( Settings::Raid::GroupByDistance ) ) {
			raid.AddNewEffect( type, worldPos, Time::GetRealtimeSinceStartup( ) );
			return;
		}
	}

	Cache::raids.emplace_back( type, worldPos, Time::GetRealtimeSinceStartup( ) );
}

int Hooks::Internal_RaycastNonAlloc_Injected( void* physics_scene, Ray* ray, void* raycastHits, float maxDistance, int layerMask, int ineratcion )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

	if ( Settings::Combat::Pierce && Core::IsConnected && Memory::IsValidCheck( Core::LocalPlayer ) && Memory::IsValidCheck( Core::Target.TargetPlayer ) )
	{
		auto heldWeapon = Core::LocalPlayer->GetHeldEntity( );
		if ( Memory::IsValidCheck( heldWeapon ) )
		{
			int num15 = 1075904512;
			num15 |= 8388608;
			num15 |= 134217728;
			num15 |= 16384;
			layerMask &= num15;
		}

	}

	static auto addr = ( reinterpret_cast< void( * )( void*, uintptr_t* ) >( detail::resolve_icall( _( "UnityEngine.PhysicsScene::Internal_RaycastNonAlloc_Injected" ) ) ) );
	//if (!Memory::IsValidCheck(addr))
		//return {};
	static auto func_info = detail::g_uwd_caller->generate( addr );

	auto ret = detail::g_uwd_caller->call<int>( &func_info, physics_scene, ray, raycastHits, maxDistance, layerMask, ineratcion );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	return ret;
}

void Hooks::MoveObjectToScene( uintptr_t _This, uintptr_t scene )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif



	GameObject* obj = reinterpret_cast< GameObject* >( _This );
	if ( Memory::IsValidCheck( obj ) && obj->IsNativeObjectAlive( obj ) && Memory::IsValidCheck( Core::MainCamera ) && Core::IsConnected )
	{
		//if (Settings::Players::DrawFootSteps)
		//{
		//	//Log("\n %ls", obj->get_name()->m_buffer);
		//	if (obj->get_name()->Contains(_(L"human_")) && obj->get_name()->Contains(_(L"footstep")))
		//	{
		//		auto comp = (Component*)obj->GetGameObjectComponent2((uintptr_t)obj, _("Component"), _("UnityEngine"));

		//		if (Memory::IsValidCheck(comp))
		//		{
		//			auto raidPosition = comp->GetTransform()->GetPosition();
		//			if (raidPosition.IsValid())
		//			{
		//				FootstepInfo info;
		//				info.position = raidPosition;
		//				info.timeAdded = Time::GetTime(); // Or your preferred time function
		//				Core::CachedInvisiblePlayers.emplace_back(info);
		//			}
		//		}
		//	}
		//}


		//auto hash = il2cpp_khash(obj->get_name()->read_string().c_str());

		////Log("\n %ls [%d]", obj->get_name()->m_buffer, hash);
		//switch (hash)
		//{
		//case 4010287:
		//{
		//	auto comp = (Component*)obj->GetGameObjectComponent2((uintptr_t)obj, _("Component"), _("UnityEngine"));

		//	if (Memory::IsValidCheck(comp))
		//	{
		//		auto raidPosition = comp->GetTransform()->GetPosition();

		//		Core::EndPos = raidPosition;
		//	}
		//	break;
		//}
		//case 7142448:
		//{
		//	auto comp = (Component*)obj->GetGameObjectComponent2((uintptr_t)obj, _("Component"), _("UnityEngine"));

		//	if (Memory::IsValidCheck(comp))
		//	{
		//		auto raidPosition = comp->GetTransform()->GetPosition();

		//		Core::EndPos = raidPosition;
		//	}
		//	break;
		//}
		//}
		//auto name = obj->get_name()->m_buffer;

		//Log("\n %ls", name);
		EffectType type = EffectType::Invalid;
		bool isValidEffect = false;
		Vector3 currentLocalPosition = Core::MainCamera->GetTransform( )->GetPosition( );

		//if (Settings::DroppedItems::Enabled)
		//{
		//	std::string m_szItemName = obj->get_name()->read_string();

		//	auto comp = (Component*)obj->GetGameObjectComponent2((uintptr_t)obj, _("DroppedItem"), _(""));

		//	if (Memory::IsValidCheck(comp))
		//	{
		//		uintptr_t item_ = Memory::read<uintptr_t>(comp + Offsets::WorldItem::Item);
		//		if (Memory::IsValidCheck(item_))
		//		{
		//			ItemDefinition* def = Memory::read<ItemDefinition*>(item_ + 0x80);
		//			if (Memory::IsValidCheck(def))
		//			{
		//				Item item{};
		//				item.amount = Memory::read<int>(item_ + Offsets::Item::Amount);
		//				item.namePool = def->GetDisplayName();
		//				item.category = (ItemCategory)def->category();
		//				item.entity = (BaseEntity*)comp;
		//				//item.prefabId = networkable->prefabID();
		//				item.position = item.entity->GetTransform()->GetPosition();
		//				item.distance = currentLocalPosition.Distance(item.position);

		//				Cache::items.emplace_back(item);
		//			}

		//		}
		//	}

		//}

		if ( Settings::Raid::Enabled )
		{
			//auto name = obj->get_name()->m_buffer;
			auto hash = il2cpp_khash( obj->get_name( )->read_string( ).c_str( ) );
			switch ( hash )
			{
				/*		case prefabIDs::player::player:
						case prefabIDs::player::scientistnpc_arena:
						case prefabIDs::player::scientistnpc_cargo:
						case prefabIDs::player::scientistnpc_cargo_turret_any:
						case prefabIDs::player::scientistnpc_cargo_turret_lr300:
						case prefabIDs::player::scientistnpc_ch47_gunner:
						case prefabIDs::player::scientistnpc_excavator:
						case prefabIDs::player::scientistnpc_full_any:
						case prefabIDs::player::scientistnpc_full_lr300:
						case prefabIDs::player::scientistnpc_full_mp5:
						case prefabIDs::player::scientistnpc_full_pistol:
						case prefabIDs::player::scientistnpc_full_shotgun:
						case prefabIDs::player::scientistnpc_heavy:
						case prefabIDs::player::scientistnpc_heavy2:
						case prefabIDs::player::scientistnpc_junkpile_pistol:
						case prefabIDs::player::scientistnpc_oilrig:
						case prefabIDs::player::scientistnpc_bradley:
						case prefabIDs::player::scientistnpc_bradley_heavy:
						case prefabIDs::player::scientistnpc_outbreak:
						case prefabIDs::player::scientistnpc_patrol_arctic:
						case prefabIDs::player::scientistnpc_patrol:
						case prefabIDs::player::scientistnpc_peacekeeper:
						case prefabIDs::player::scientistnpc_roam:
						case prefabIDs::player::scientistnpc_roam_nvg_variant:
						case prefabIDs::player::scientistnpc_roamtethered:
						case prefabIDs::player::npc_tunneldweller:
						case prefabIDs::player::npc_bandit_guard:
						case prefabIDs::player::npc_underwaterdweller:
						case prefabIDs::player::bottest:
						case prefabIDs::player::scarecrow:
						{
							auto comp = (Component*)obj->GetGameObjectComponent2((uintptr_t)obj, _("Component"), _("UnityEngine"));

							if (Memory::IsValidCheck(comp))
							{
								Cache::players.push_back((BaseEntity*)obj);
							}
							break;
						}*/
			case prefabIDs::effects::c4Explosion:
			{
				type = EffectType::C4;
				isValidEffect = true;

				auto comp = ( Component* )obj->GetGameObjectComponent2( ( uintptr_t )obj, _( "Component" ), _( "UnityEngine" ) );

				if ( Memory::IsValidCheck( comp ) )
				{
					auto raidPosition = comp->GetTransform( )->GetPosition( );
					if ( isValidEffect )
					{
						ProcessRaidEffectee( true, type, raidPosition );
					}
				}
				break;
			}
			case prefabIDs::effects::RifleBulletExplosion:
			{
				type = EffectType::ExplosiveAmmo;
				isValidEffect = true;

				auto comp = ( Component* )obj->GetGameObjectComponent2( ( uintptr_t )obj, _( "Component" ), _( "UnityEngine" ) );

				if ( Memory::IsValidCheck( comp ) )
				{
					auto raidPosition = comp->GetTransform( )->GetPosition( );
					if ( isValidEffect )
					{
						ProcessRaidEffectee( true, type, raidPosition );
					}
				}
				break;
			}
			case prefabIDs::effects::Satchel_Explosion:
			{
				type = EffectType::Satchel;
				isValidEffect = true;

				auto comp = ( Component* )obj->GetGameObjectComponent2( ( uintptr_t )obj, _( "Component" ), _( "UnityEngine" ) );

				if ( Memory::IsValidCheck( comp ) )
				{
					auto raidPosition = comp->GetTransform( )->GetPosition( );
					if ( isValidEffect )
					{
						ProcessRaidEffectee( true, type, raidPosition );
					}
				}
				break;
			}
			case prefabIDs::effects::rocketIncendiaryExplosion:
			{
				type = EffectType::RocketIncen;
				isValidEffect = true;

				auto comp = ( Component* )obj->GetGameObjectComponent2( ( uintptr_t )obj, _( "Component" ), _( "UnityEngine" ) );

				if ( Memory::IsValidCheck( comp ) )
				{
					auto raidPosition = comp->GetTransform( )->GetPosition( );
					if ( isValidEffect )
					{
						ProcessRaidEffectee( true, type, raidPosition );
					}
				}
				break;
			}
			case prefabIDs::effects::rocketExplosion:
			{
				type = EffectType::Rocket;
				isValidEffect = true;

				auto comp = ( Component* )obj->GetGameObjectComponent2( ( uintptr_t )obj, _( "Component" ), _( "UnityEngine" ) );

				if ( Memory::IsValidCheck( comp ) )
				{
					auto raidPosition = comp->GetTransform( )->GetPosition( );
					if ( isValidEffect )
					{
						ProcessRaidEffectee( true, type, raidPosition );
					}
				}
				break;
			}
			default:
			{
				break;
			}
			}

		}
	}


	auto ret = CallOriginalSafeCached<uintptr_t>( Hooks::MoveObjectToScenehk.get_original( ), _This, scene );


#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	//g_projectiles.clear();
	return ( void )ret;

}

uintptr_t Hooks::GetTransform( uintptr_t _This )
{
	static uintptr_t init_vel = 0x1337;

	if ( init_vel == 0x1337 )
		init_vel = il2cpp::FindMethod_2( _( "Projectile" ), _( "InitializeVelocity" ), _( "" ), 1 );

	if ( CALLED_BY( Memory::read< uintptr_t >( init_vel ), 0x100 ) )
	{
		Projectile* projectile = reinterpret_cast< Projectile* >( _This );

		if ( Memory::IsValidCheck( projectile ) && Memory::IsValidCheck( Core::LocalPlayer ) )
		{
			bool IsShotgun = false;
			auto LocalWeapon = Core::LocalPlayer->GetHeldEntity( );

			if ( Memory::IsValidCheck( LocalWeapon ) )
			{
				auto def = LocalWeapon->GetOwnerItemDefinition( );

				if ( Memory::IsValidCheck( def ) )
				{
					int itemid = def->itemid( );

					IsShotgun = ( itemid == -880412831 ) || ( itemid == -765183617 )
						|| ( itemid == 678698219 ) || ( itemid == 795371088 )
						|| ( itemid == -41440462 ) || ( itemid == -1367281941 )
						|| ( itemid == -75944661 );
				}
			}

			if ( IsShotgun )
			{
				if ( Settings::Combat::Aimbot && Settings::Combat::AimbotKey.value.Active( ) && Settings::Combat::AimbotType == 1 )
				{
					if ( Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
					{
						auto projecitleID = NewProjID( Core::LocalPlayer );

						projectile->set_projectileID( projecitleID );
						g_projectiles[ projecitleID ] = projectile;
					}
					else if ( Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
					{
						auto projecitleID = NewProjID( Core::LocalPlayer );

						projectile->set_projectileID( projecitleID );
						g_projectiles[ projecitleID ] = projectile;
					}
				}
			}
			else
			{
				if ( Core::Target.IsValid( ) && Core::Target.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
				{
					if ( Settings::Combat::WaterReflect )
					{
						auto projecitleID = NewProjID( Core::LocalPlayer );

						Core::CachedProjectile = projectile;
						Core::CachedProjectile->set_projectileID( projecitleID );
					}

					if ( Settings::Combat::Aimbot && Settings::Combat::AimbotKey.value.Active( ) )
					{
						auto projecitleID = NewProjID( Core::LocalPlayer );

						Core::CachedProjectile = projectile;
						Core::CachedProjectile->set_projectileID( projecitleID );
					}
				}
				else if ( Core::TargetPatrol.IsValid( ) && Core::TargetPatrol.IsVisible( Core::LocalPlayer->GetEyes( )->GetPosition( ) ) )
				{
					if ( Settings::Combat::Aimbot && Settings::Combat::AimbotKey.value.Active( ) )
					{
						auto projecitleID = NewProjID( Core::LocalPlayer );

						Core::CachedProjectile = projectile;
						Core::CachedProjectile->set_projectileID( projecitleID );
					}
				}
			}
		}
	}

	auto ret = CallOriginalSafeCached<uintptr_t>( Hooks::GetTransformhk.get_original( ), _This );

	return ret;
}