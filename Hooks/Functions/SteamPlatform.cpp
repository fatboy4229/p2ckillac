#include "pch.h"

class SteamClient {
public:
    static UnityString* GetName( )
    {
        ILCall( UnityString*, UnityString * ( * )( ), "SteamClient", "get_Name", 0, "Steamworks" );
    }
};

UnityString* GetCachedSteamUsername( ) {
    static UnityString* cachedName = nullptr;

    if ( !cachedName )
        cachedName = SteamClient::GetName( );

    return cachedName;
}

uint64_t GetNameOffset( uintptr_t classInstance )
{
    static uint64_t cachedOffset = 0;
    if ( cachedOffset != 0 )
        return cachedOffset;

    auto wName = GetCachedSteamUsername( );
    if ( !Memory::IsValidCheck( wName ) )
        return 0x0;

    wchar_t buffer[ 256 ] = { 0 };
    safe_memcpy( buffer, wName->m_buffer, std::min( static_cast< size_t >( wcslen( wName->m_buffer ) + 1 ) * sizeof( wchar_t ), sizeof( buffer ) ) );

    auto steamUsername = to_ansi( buffer );

    if ( steamUsername == nullptr )
        return 0x0;


    auto iterator = uintptr_t( );
    auto _kl = il2cpp::FindClass( STEAMPLATFORM_CLASSNAME, _( "" ) );

    while ( auto field = detail::class_get_fields( ( uintptr_t )_kl, &iterator ) )
    {
        auto field_name = detail::field_get_name( field );
        if ( !field_name )
            break;

        auto field_type = detail::field_get_type( field );
        auto class_type = detail::class_from_type( field_type );

        auto argname1 = detail::class_get_name( ( uintptr_t )class_type );
        //Log("\n found method %s", name);

        char argname[ 255 ] = { 0 };
        safe_memcpy( argname, argname1, std::min( strlen( argname1 ) + 1, sizeof( argname ) ) );

        if ( !m_strcmp( argname, _( "String" ) ) )
            continue;

        auto offsets = detail::field_get_offset( field );

        auto read_value = Memory::read<UnityString*>( classInstance + offsets );

        wchar_t bufferr[ 256 ] = { 0 };
        safe_memcpy( bufferr, read_value->m_buffer, std::min( static_cast< size_t >( wcslen( read_value->m_buffer ) + 1 ) * sizeof( wchar_t ), sizeof( bufferr ) ) );

        auto strr = to_ansi( bufferr );

        if ( !m_strcmp( strr, steamUsername ) )
            continue;

        cachedOffset = ( uint64_t )offsets;
        return cachedOffset;
    }

    return 0;
}
char toupperR( char character )
{
    if ( character >= 'a' && character <= 'z' )
        return ( character - ( 'a' - 'A' ) );

    return character;
}
std::string capitalize( const std::string& str ) {
    if ( str.empty( ) ) return str;
    std::string result = str;
    result[ 0 ] = toupperR( result[ 0 ] );
    return result;
}

std::string generate_username( ) {
    std::vector<std::string> names = {
     _( "Liam" ), _( "Emma" ), _( "Noah" ), _( "Olivia" ), _( "Ava" ), _( "Sophia" ), _( "Jackson" ), _( "Isabella" ),
     _( "Lucas" ), _( "Mia" ), _( "Elijah" ), _( "Amelia" ), _( "James" ), _( "Charlotte" ), _( "Benjamin" ),
     _( "Harper" ), _( "Ethan" ), _( "Evelyn" ), _( "Alex" ), _( "Markus" ), _( "Zoe" ), _( "Leo" ), _( "Nora" ), _( "Ella" ),
     _( "Daniel" ), _( "Mason" ), _( "Logan" ), _( "Chloe" ), _( "Luna" ), _( "Aria" ), _( "Jayden" ), _( "Grace" )
    };

    std::vector<std::string> adjectives = {
        _( "cool" ), _( "real" ), _( "tech" ), _( "fast" ), _( "true" ), _( "neo" ), _( "dark" ), _( "ghost" ), _( "elite" ),
        _( "pro" ), _( "shadow" ), _( "urban" ), _( "alpha" ), _( "silent" ), _( "steel" ), _( "clever" ), _( "lucky" )
    };

    std::vector<std::string> nouns = {
        _( "wolf" ), _( "gamer" ), _( "dev" ), _( "hacker" ), _( "fox" ), _( "ninja" ), _( "king" ), _( "queen" ), _( "coder" ),
        _( "sniper" ), _( "hunter" ), _( "agent" ), _( "ghost" ), _( "tiger" ), _( "blade" ), _( "storm" )
    };

    std::vector<std::string> suffixes = {
        _( "X" ), _( "99" ), _( "007" ), _( "TV" ), _( "YT" ), _( "VX" ), _( "Xx" ), _( "HD" ), _( "Pro" )
    };
    std::vector<std::string> separators = { "", "_", ".", "-" };

    //std::srand(static_cast<unsigned int>(std::time(nullptr)) + rand());

    std::string adjective = adjectives[ rand( ) % adjectives.size( ) ];
    std::string noun = nouns[ rand( ) % nouns.size( ) ];
    std::string name = names[ rand( ) % names.size( ) ];
    std::string sep = separators[ rand( ) % separators.size( ) ];

    int pattern = rand( ) % 7;
    std::string username;

    switch ( pattern ) {
    case 0:
        username = capitalize( name ) + sep + noun;
        break;
    case 1:
        username = adjective + sep + name;
        break;
    case 2:
        username = _( "xX" ) + name + _( "Xx" );
        break;
    case 3:
        username = name + sep + _( "the" ) + sep + noun;
        break;
    case 4:
        username = adjective + sep + noun;
        break;
    case 5:
        username = capitalize( name ) + sep + std::to_string( rand( ) % 1000 );
        break;
    case 6:
        username = capitalize( name ) + sep + suffixes[ rand( ) % suffixes.size( ) ];
        break;
    }

    return username;
}

void Hooks::SteamPlatform( void* _This )
{
#ifndef DEBUG
    auto CurrentThreadId = GetCurrentThreadIdRemake( );
    TidMap_Enter( &GTidMap, CurrentThreadId );
#endif
    CallOriginalSafeCached<void>( Hooks::SteamPlatformhk.get_original( ), _This );

    if ( Settings::Local::NameSpoofer )
    {
        /*uint64_t name_offset = 0x0;
        if (name_offset == 0x0)
            name_offset = GetNameOffset((uintptr_t)_This);*/



            //UnityString* a1 = Memory::read<UnityString*>((uintptr_t)_This + 0x10);
            //Log("\n a1 - %ls", a1->m_buffer);


            //UnityString* a2 = Memory::read<UnityString*>((uintptr_t)_This + 0x28);
            //Log("\n a2 - %ls", a2->m_buffer);


            //UnityString* a3 = Memory::read<UnityString*>((uintptr_t)_This + 0x30);
            //Log("\n a3 - %ls", a3->m_buffer);


            //UnityString* a4 = Memory::read<UnityString*>((uintptr_t)_This + 0x38);
            //Log("\n a4 - %ls", a4->m_buffer);

            //UnityString* a5 = Memory::read<UnityString*>((uintptr_t)_This + 0x40);
            //Log("\n a5 - %ls", a5->m_buffer);
            //Log("\n name_offset - 0x%X", name_offset);
        std::string random_name = generate_username( );
        Memory::write<UnityString*>( ( uintptr_t )_This + 0x10, UnityString::New( random_name.c_str( ) ) );
    }
#ifndef DEBUG
    TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
    // Log("\n xd");
}