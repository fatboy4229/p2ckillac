#include "pch.h"

bool Hooks::IsConnected( uintptr_t _This )
{
    using FunctionPointer = bool ( * )( uintptr_t );
    static auto functionPointer = reinterpret_cast< FunctionPointer >( Hooks::IsConnectedhk.get_original( ) );

    static auto func_info = detail::g_uwd_caller->generate( functionPointer );
    static bool first_time{ };

    auto aaaaa = detail::g_uwd_caller->call<int>( &func_info, _This );

    unsigned char result = ( unsigned char )( aaaaa & 0xFF );

    if ( !Core::IsConnected )
    {
        return result;
    }

    if ( reinterpret_cast< uintptr_t >( _ReturnAddress( ) ) != caller_addr )
    {
        return result;
    }

    float time = Time::GetRealtimeSinceStartup( );
    float delta = time - Core::LastSentTickTime;

    if ( delta > 0.74f )
    {
        Core::LastSentTickTime = time - 0.74f;
        delta = 0.74f;
    }

    Core::MagicBulletTimer = delta;

    BasePlayer* local = Core::LocalPlayer;

    if ( local && !local->IsSleeping( ) && !local->IsWounded( ) )
    {
        Vector3 currentPos = local->GetTransform( )->GetPosition( );

        if ( first_time ) {
            Core::lastSentTickPosition = currentPos;
            first_time = false;
        }

        float movedDistance =
            ( currentPos - Core::lastSentTickPosition ).length( );

        constexpr float kMaxTickDist = 1.1f;
        constexpr float kSafety = 0.92f;

        if ( movedDistance >= ( kMaxTickDist * kSafety ) )
        {
            Core::lastSentTickPosition = currentPos;
            Core::LastSentTickTime = Time::GetRealtimeSinceStartup( );
            return result;
        }
    }

    if ( Settings::Combat::Desync )
    {
        if ( Settings::Combat::DesyncKey.value.Active( ) )
        {
            if ( delta < 0.74f )
            {
                return false;
            }
        }
    }

    return true;
}