#include "pch.h"

ImVector< std::string > activebinders;

bool Binder( std::string label, KeyButton* v )
{
    std::string buf_display = activebinders.find( label ) == activebinders.end( ) ? GetKeyString( v->buttonData.key ) : _( "..." );

    char temp[ 128 ];
    ImFormatString( temp, sizeof( temp ), _( "##%s" ), label );

    if ( ImGui::Button( temp, { ImGui::CalcTextSize( buf_display.c_str( ) ).x + GImGui->Style.FramePadding.x * 2, ImGui::GetFrameHeight( ) } ) ) {
        if ( activebinders.find( label ) == activebinders.end( ) ) {
            activebinders.push_back( label );
        }
    }

    ImRect bb = GImGui->LastItemData.Rect;

    if ( activebinders.find( label ) != activebinders.end( ) )
    {
        for ( int i = 0; i < 3; ++i ) {
            if ( ImGui::GetIO( ).MouseDown[ i ] ) {
                switch ( i ) {
                case 0:  v->buttonData.key = KeyCode::mouse0; break;
                case 1:  v->buttonData.key = KeyCode::mouse1; break;
                case 2:  v->buttonData.key = KeyCode::mouse2; break;
                }
                if ( auto it = activebinders.find( label ) )
                {
                    activebinders.erase( it );
                }
                return true;
            }
        }

        for ( int iu = ( int )KeyCode::backspace; iu < ( int )KeyCode::mouse6; iu++ ) {
            if ( Input::GetKeyDown( iu ) ) {
                v->buttonData.key = ( KeyCode )iu;
                v->buttonData.isToggled = false;
                v->buttonData.type = TriggerType::HOLD;

                if ( iu == KeyCode::escape ) {
                    buf_display = _( "none" );

                    v->buttonData.key = ( KeyCode )0;
                    v->buttonData.isToggled = false;
                    v->buttonData.type = TriggerType::HOLD;
                }

                if ( auto it = activebinders.find( label ) )
                {
                    activebinders.erase( it );
                }
                return true;
            }
        }
    }

    ImGui::GetWindowDrawList( )->AddText( bb.Min + GImGui->Style.FramePadding, ImGui::GetColorU32( ImGuiCol_Text ), buf_display.c_str( ) );

    if ( ImGui::CalcTextSize( label.c_str( ), 0, 1 ).x > 0 ) {
        ImGui::SameLine( );
        ImGui::Text( label.c_str( ) );
    }

    return false;
}

void GUI::Render( )
{
    if ( Input::GetKeyDown( KeyCode::insert ) )
    {
        menu_open = !menu_open;
    }

    if ( menu_open )
    {
        ImGui::SetNextWindowSize( { 562, 472 } );
        ImGui::Begin( _( "gui" ), 0, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize );
        {
            static int tab{ };

            ImGui::BeginChild( _( "tabs" ), { 120, 0 }, true );
            {
                ImVector< std::string > tabs{ };

                tabs.push_back( _( "aimbot" ) );
                tabs.push_back( _( "visuals" ) );
                tabs.push_back( _( "world" ) );
                tabs.push_back( _( "misc" ) );
                tabs.push_back( _( "config" ) );

                for ( int i = 0; i < tabs.size( ); ++i )
                    if ( ImGui::Button( tabs[ i ].c_str( ), { -1, 40 } ) ) {
                        tab = i;
                    }
            }
            ImGui::EndChild( );
            ImGui::SameLine( 0, 8 );
            ImGui::BeginChild( _( "##main" ), { 0, 0 }, true );
            {
                switch ( tab ) {
                case 0:
                {
                    ImGui::Text( _( "main" ) );
                    ImGui::Separator( );

                    static int subtab = 0;
                    ImVector< std::string > subtabs{ };

                    subtabs.push_back( _( "aimbot" ) );
                    subtabs.push_back( _( "other" ) );
                    subtabs.push_back( _( "exploits" ) );

                    ImGui::BeginGroup( );

                    for ( int i = 0; i < subtabs.size( ); ++i ) {
                        if ( ImGui::Button( subtabs[ i ].c_str( ), { 80, 29 } ) ) {
                            subtab = i;
                        }
                        ImGui::SameLine( 0, 8 );
                    }

                    ImGui::EndGroup( );

                    if ( subtab == 0 ) {
                        ImGui::Checkbox( _( "silent aimbot" ), &Settings::Combat::Aimbot.value );

                        if ( Settings::Combat::Aimbot )
                        {
                            ImGui::SameLine( ); Binder( _( "##aimbot_key" ), &Settings::Combat::AimbotKey.value.key );

                            Settings::Combat::MemoryAimbot.value = false;
                        }

                        ImGui::Combo( _( "bones" ), &Settings::Combat::AimBone.value, _( "head\0neck\0spine\0pelvis\0" ) );

                        ImGui::Checkbox( _( "simulate projectiles" ), &Settings::Combat::SimulateProjectile.value );
                        ImGui::Checkbox( _( "draw fov" ), &Settings::Combat::FOVCircle.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##fov_color" ), Settings::Combat::FOVCircleColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                        if ( Settings::Combat::FOVCircle )
                            ImGui::SliderFloat( _( "fov" ), &Settings::Combat::AimbotFOV.value, 0.f, 1000.f, _( "%.0f%%" ) );

                        ImGui::Checkbox( _( "show bullet teleport radius" ), &Settings::Combat::ShowBulletTeleportRadius.value );
                        ImGui::Checkbox( _( "double tap" ), &Settings::Combat::DoubleTap.value ); { ImGui::SameLine( ); Binder( _( "##doubletap_key" ), &Settings::Combat::DoubleTapKey.value.key ); }
                        ImGui::Checkbox( _( "auto shot" ), &Settings::Combat::AutoShoot.value ); { ImGui::SameLine( ); Binder( _( "##autoshot_key" ), &Settings::Combat::AutoShootKey.value.key ); }
                        ImGui::Checkbox( _( "desync" ), &Settings::Combat::Desync.value ); { ImGui::SameLine( ); Binder( _( "##desync_key" ), &Settings::Combat::DesyncKey.value.key ); }

                        ImGui::SliderFloat( _( "hitchance" ), &Settings::Combat::AimbotAccuracy.value, 0.f, 100.f, _( "%.0f%%" ) );
                        ImGui::Checkbox( _( "visible check" ), &Settings::Combat::VisibleCheck.value );
                    }

                    if ( subtab == 1 ) {
                        ImGui::Checkbox( _( "ignore npc" ), &Settings::Combat::IgnoreNPC.value );
                        ImGui::Checkbox( _( "ignore sleeper" ), &Settings::Combat::IgnoreSleepers.value );
                        ImGui::Checkbox( _( "ignore team" ), &Settings::Combat::IgnoreTeam.value );
                        ImGui::Checkbox( _( "ignore wounded" ), &Settings::Combat::IgnoreWounded.value );
                        ImGui::Checkbox( _( "360 degree targeting" ), &Settings::Combat::Target360.value );
                        ImGui::Checkbox( _( "target patrol helicopter" ), &Settings::Combat::TargetPatrol.value );
                    }

                    if ( subtab == 2 ) {
                        ImGui::Checkbox( _( "bullet teleport" ), &Settings::Combat::BulletTeleport.value );

                        if ( Settings::Combat::BulletTeleport )
                        {
                            ImGui::Combo( _( "bullet teleport hitbox" ), &Settings::Combat::BulletTPHixBox.value, _( "head\0neck\0chest\0spine\0random\0" ) );
                            ImGui::Checkbox( _( "custom hit material" ), &Settings::Combat::GlassHitBox.value );
                        }

                        ImGui::Checkbox( _( "fast bullets" ), &Settings::Combat::IncreaseVelocity.value );

                        if ( Settings::Combat::IncreaseVelocity )
                            ImGui::SliderFloat( _( "bullets speed" ), &Settings::Combat::projectilespeed.value, 0.f, 1.495f, _( " % .3f" ) );

                        ImGui::Checkbox( _( "patrol magic" ), &Settings::Combat::PatrolMagic.value );
                        ImGui::Checkbox( _( "mounted magic" ), &Settings::Combat::MountedMagic.value );
                        ImGui::Checkbox( _( "instant hit" ), &Settings::Combat::InstantHit.value );
                        ImGui::Checkbox( _( "pierce" ), &Settings::Combat::Pierce.value );
                        ImGui::Checkbox( _( "silent melee" ), &Settings::Combat::SilentMelee.value ); { ImGui::SameLine( ); Binder( "##silent_melee_key", &Settings::Combat::SilentMeleeKey.value.key ); }
                        ImGui::Checkbox( _( "anti-aim" ), &Settings::Local::SpinBot.value );

                        if ( Settings::Local::SpinBot )
                        {
                            ImGui::Combo( _( "spin type" ), &Settings::Local::AAType.value, _( "none\0backwards\0backwards-down\0backwards-up\0left\0left-down\0left-up\0right\0right-down\0right-up\0hitter\0jitter-down\0jitter-Up\0spin\0spin-down\0spin-up\0random\0" ) );
                            ImGui::SliderFloat( _( "speed" ), &Settings::Local::SpinSpeed.value, 0.f, 100.f, _( "%.2f" ) );
                        }
                    }
                }
                break;
                case 1:
                {
                    ImGui::Text( _( "main" ) );
                    ImGui::Separator( );

                    static int subtab = 0;
                    ImVector< std::string > subtabs{ };

                    subtabs.push_back( _( "main" ) );
                    subtabs.push_back( _( "other" ) );

                    ImGui::BeginGroup( );

                    for ( int i = 0; i < subtabs.size( ); ++i ) {
                        if ( ImGui::Button( subtabs[ i ].c_str( ), { 80, 29 } ) ) {
                            subtab = i;
                        }
                        ImGui::SameLine( 0, 8 );
                    }

                    ImGui::EndGroup( );

                    if ( subtab == 0 ) {
                        ImGui::Checkbox( _( "box" ), &Settings::Players::BoxEsp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##box_color" ), Settings::Players::BoxColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "name" ), &Settings::Players::NameEsp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##name_color" ), Settings::Players::NameColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "weapon" ), &Settings::Players::HeldEsp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##name_color" ), Settings::Players::WeaponColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "skeleton" ), &Settings::Players::SkeletonEsp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##skeleton_color" ), Settings::Players::SkeletonColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "distance" ), &Settings::Players::DistanceEsp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##distance_color" ), Settings::Players::DistanceColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "steam id" ), &Settings::Players::SteamID.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##steam_id_color" ), Settings::Players::SteamIDColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                        ImGui::Checkbox( _( "team id" ), &Settings::Players::TeamID.value );
                        ImGui::Checkbox( _( "limit player distance" ), &Settings::Players::LimitPlayerDistance.value );

                        if ( Settings::Players::LimitPlayerDistance )
                            ImGui::SliderInt( _( "player distance" ), &Settings::Players::PlayerDistance.value, 0, 1000, _( "%dm" ) );

                        ImGui::Checkbox( _( "out of fov indicator" ), &Settings::Players::OOFIndicators.value );

                        if ( Settings::Players::OOFIndicators )
                            ImGui::SliderInt( _( "out of fov distance" ), &Settings::Players::OOFDist.value, 50, 300, _( "%d px" ) );

                        ImGui::Checkbox( _( "hotbar" ), &Settings::Players::PlayerInventory.value );
                        ImGui::ColorEdit4( _( "visible color" ), Settings::Players::ColorVisible.value.to_array( ), ImGuiColorEditFlags_NoInputs );
                    }

                    if ( subtab == 1 ) {
                        ImGui::Checkbox( _( "draw wounded" ), &Settings::Players::DrawWounded.value );
                        ImGui::Checkbox( _( "draw safe zone" ), &Settings::Players::DrawSafeZone.value );
                        ImGui::Checkbox( _( "draw npc" ), &Settings::Players::DrawScientist.value );
                        ImGui::Checkbox( _( "draw sleeper" ), &Settings::Players::DrawSleepers.value );
                        ImGui::Checkbox( _( "draw team" ), &Settings::Players::DrawTeam.value );
                        ImGui::Checkbox( _( "player chams" ), &Settings::Chams::ChamsEnabled.value );

                        if ( Settings::Chams::ChamsEnabled )
                            ImGui::Combo( _( "player chams type" ), &Settings::Chams::ChamsType.value, _( "visible\0visible2\0force\0diffuse" ) );

                        ImGui::Checkbox( _( "hand Chams" ), &Settings::Chams::HandChams.value );

                        if ( Settings::Chams::HandChams )
                            ImGui::Combo( _( "hand chams type" ), &Settings::Chams::HandChamsType.value, _( "diffuse\0wire\0force\0" ) );
                    }
                }
                break;
                case 2:
                {
                    ImGui::Text( _( "main" ) );
                    ImGui::Separator( );

                    static int subtab = 0;
                    ImVector< std::string > subtabs{ };

                    subtabs.push_back( _( "world" ) );
                    subtabs.push_back( _( "ore" ) );
                    subtabs.push_back( _( "collectable" ) );
                    subtabs.push_back( _( "raid" ) );

                    ImGui::BeginGroup( );

                    for ( int i = 0; i < subtabs.size( ); ++i ) {
                        if ( ImGui::Button( subtabs[ i ].c_str( ), { 80, 29 } ) ) {
                            subtab = i;
                        }
                        ImGui::SameLine( 0, 8 );
                    }

                    ImGui::EndGroup( );

                    if ( subtab == 0 ) {
                        ImGui::Checkbox( _( "corpses" ), &Settings::Corpse::Enabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##corpses_color" ), Settings::Corpse::CorpseColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                        if ( Settings::Corpse::Enabled )
                        {
                            ImGui::Checkbox( _( "corpses name" ), &Settings::Corpse::Name.value );
                            ImGui::SliderInt( _( "corpses distance" ), &Settings::Corpse::Distance.value, 0, 1000, _( "%dm" ) );
                        }

                        ImGui::Checkbox( _( "backpacks" ), &Settings::Backpacks::Enabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##backpacks_color" ), Settings::Backpacks::BackpackColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                        if ( Settings::Backpacks::Enabled )
                            ImGui::SliderInt( _( "backpacks distance" ), &Settings::Backpacks::Distance.value, 0, 1000, _( "%dm" ) );

                        ImGui::Checkbox( _( "dropped items" ), &Settings::DroppedItems::Enabled.value );

                        if ( Settings::DroppedItems::Enabled ) {
                            ImGui::Checkbox( _( "show weapons" ), &Settings::DroppedItems::ShowWeapons.value );
                            ImGui::Checkbox( _( "show ammo" ), &Settings::DroppedItems::ShowAmmo.value );
                            ImGui::Checkbox( _( "show attire" ), &Settings::DroppedItems::ShowAttire.value );
                            ImGui::Checkbox( _( "show common" ), &Settings::DroppedItems::ShowCommon.value );
                            ImGui::Checkbox( _( "show food" ), &Settings::DroppedItems::ShowFood.value );
                            ImGui::Checkbox( _( "show items" ), &Settings::DroppedItems::ShowItems.value );
                            ImGui::Checkbox( _( "show medical" ), &Settings::DroppedItems::ShowMedical.value );
                            ImGui::Checkbox( _( "show misc" ), &Settings::DroppedItems::ShowMisc.value );
                            ImGui::Checkbox( _( "show resource" ), &Settings::DroppedItems::ShowResource.value );
                            ImGui::Checkbox( _( "show tool" ), &Settings::DroppedItems::ShowTool.value );
                            ImGui::Checkbox( _( "show traps" ), &Settings::DroppedItems::ShowTraps.value );
                            ImGui::Checkbox( _( "show comps" ), &Settings::DroppedItems::ShowComps.value );

                            ImGui::SliderInt( _( "dropped items max distance" ), &Settings::DroppedItems::Distance.value, 0, 1000, _( "%dm" ) );
                        }
                    }

                    if ( subtab == 1 ) {
                        ImGui::Checkbox( _( "enabled" ), &Settings::Ores::Enabled.value );

                        if ( Settings::Ores::Enabled ) {
                            ImGui::Checkbox( _( "stone ore" ), &Settings::Ores::StoneEnabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##stone_color" ), Settings::Ores::StoneColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "metal ore" ), &Settings::Ores::MetalEnabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##metal_color" ), Settings::Ores::MetalColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "sulfur ore" ), &Settings::Ores::SulfurEnabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##sulfur_color" ), Settings::Ores::SulfurColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                            ImGui::SliderInt( _( "ore max distance" ), &Settings::Ores::Distance.value, 0, 1000, _( "%dm" ) );
                        }
                    }

                    if ( subtab == 2 ) {
                        ImGui::Checkbox( _( "enabled" ), &Settings::Collectibles::Enabled.value );

                        if ( Settings::Collectibles::Enabled )
                        {
                            ImGui::Checkbox( _( "basic blueprint fragment" ), &Settings::Collectibles::BasicBlueprint.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##basic_blue_print_color" ), Settings::Collectibles::BasicBlueprintColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "advanced blueprint fragment" ), &Settings::Collectibles::AdvancedBlueprint.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##advanced_blue_print_color" ), Settings::Collectibles::AdvancedBlueprintColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                            ImGui::Checkbox( _( "hemp" ), &Settings::Collectibles::Hemp.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##hemp_color" ), Settings::Collectibles::HempColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "mushroom" ), &Settings::Collectibles::Mushroom.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##mushroom_color" ), Settings::Collectibles::MushroomColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "corn" ), &Settings::Collectibles::Corn.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##corn_color" ), Settings::Collectibles::CornColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "potato" ), &Settings::Collectibles::Potato.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##potato_color" ), Settings::Collectibles::PotatoColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "pumpkin" ), &Settings::Collectibles::Pumpkin.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##pumpkin_color" ), Settings::Collectibles::PumpkinColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "red berry" ), &Settings::Collectibles::RedBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##red_berry_color" ), Settings::Collectibles::RedBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "white berry" ), &Settings::Collectibles::WhiteBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##white_berry_color" ), Settings::Collectibles::WhiteBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "blue berry" ), &Settings::Collectibles::BlueBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##blue_berry_color" ), Settings::Collectibles::BlueBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "yellow berry" ), &Settings::Collectibles::YellowBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##yellow_berry_color" ), Settings::Collectibles::YellowBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "green berry" ), &Settings::Collectibles::GreenBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##green_berry_color" ), Settings::Collectibles::GreenBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }
                            ImGui::Checkbox( _( "black berry" ), &Settings::Collectibles::BlackBerry.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##black_berry_color" ), Settings::Collectibles::BlackBerryColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                            ImGui::SliderInt( _( "collectable max distance" ), &Settings::Collectibles::Distance.value, 0, 1000, _( "%dm" ) );
                        }
                    }

                    if ( subtab == 3 ) {
                        ImGui::Checkbox( _( "enabled" ), &Settings::Raid::Enabled.value ); { ImGui::SameLine( ); ImGui::ColorEdit3( _( "##raid_color" ), Settings::Raid::RaidColor.value.to_array( ), ImGuiColorEditFlags_NoInputs ); }

                        if ( Settings::Raid::Enabled ) {
                            ImGui::Checkbox( _( "c4" ), &Settings::Raid::C4.value );
                            ImGui::Checkbox( _( "rocket" ), &Settings::Raid::Rocket.value );
                            ImGui::Checkbox( _( "explosive ammo" ), &Settings::Raid::ExplosiveAmmo.value );
                            ImGui::Checkbox( _( "incendiary rocket" ), &Settings::Raid::RocketIncendiary.value );
                            ImGui::Checkbox( _( "mlrs rocket" ), &Settings::Raid::MLRS.value );
                            ImGui::Checkbox( _( "satchel" ), &Settings::Raid::Satchel.value );

                            ImGui::Checkbox( _( "show when started" ), &Settings::Raid::ShowWhenStarted.value );
                            ImGui::Checkbox( _( "show last explosion" ), &Settings::Raid::ShowLastExplosion.value );
                            ImGui::Checkbox( _( "show grid" ), &Settings::Raid::ShowGrid.value );

                            ImGui::SliderInt( _( "group by distance" ), &Settings::Raid::GroupByDistance.value, 2, 20, _( "%d meters" ) );
                            ImGui::SliderInt( _( "max distance" ), &Settings::Raid::Distance.value, 50, 5000, _( "%d meters" ) );
                            ImGui::SliderInt( _( "max time" ), &Settings::Raid::MaxShowTime.value, 2, 60, _( "%d minutes" ) );
                        }
                    }
                }
                break;
                case 3:
                {
                    ImGui::Text( "main" );
                    ImGui::Separator( );

                    static int subtab = 0;
                    ImVector< std::string > subtabs{ };

                    subtabs.push_back( _( "main" ) );
                    subtabs.push_back( _( "other" ) );
                    subtabs.push_back( _( "weapon" ) );
                    subtabs.push_back( _( "world" ) );

                    ImGui::BeginGroup( );

                    for ( int i = 0; i < subtabs.size( ); ++i ) {
                        if ( ImGui::Button( subtabs[ i ].c_str( ), { 80, 29 } ) ) {
                            subtab = i;
                        }
                        ImGui::SameLine( 0, 8 );
                    }

                    ImGui::EndGroup( );

                    if ( subtab == 0 ) {
                        ImGui::Checkbox( _( "debug camera" ), &Settings::Local::DebugCamera.value ); { ImGui::SameLine( ); Binder( _( "##debug_camera_key" ), &Settings::Local::DebugCameraKey.value.key ); }

                        if ( Settings::Local::DebugCamera )
                            ImGui::Checkbox( _( "crouch while debugging" ), &Settings::Local::DebugCamCrouch.value );

                        ImGui::Checkbox( _( "name spoofer" ), &Settings::Local::NameSpoofer.value );
                        ImGui::Checkbox( _( "instant loot" ), &Settings::Local::InstantLoot.value );
                        ImGui::Checkbox( _( "admin flags" ), &Settings::Local::AdminFlags.value );

                        if ( Settings::Local::AdminFlags )
                        {
                            ImGui::Checkbox( _( "flyhack" ), &Settings::Local::FlyHack.value ); { ImGui::SameLine( ); Binder( _( "##flyhack_key" ), &Settings::Local::FlyHackKey.value.key ); }
                            ImGui::Checkbox( _( "interactive debug" ), &Settings::Local::InteractiveDebug.value ); { ImGui::SameLine( ); Binder( _( "##interactive_debug_key" ), &Settings::Local::InteractiveDebugKey.value.key ); }
                        }

                        ImGui::Checkbox( _( "zoom" ), &Settings::Local::Zoom.value ); { ImGui::SameLine( ); Binder( _( "##zoom_key" ), &Settings::Local::ZoomKey.value.key ); }

                        if ( Settings::Local::Zoom )
                            ImGui::SliderFloat( _( "zoom amount" ), &Settings::Local::ZoomPercent.value, 0.f, 100.f, _( "%.2f" ) );

                        ImGui::Checkbox( _( "fov" ), &Settings::Local::Fov.value );

                        if ( Settings::Local::Fov.value )
                            ImGui::SliderFloat( _( "fov amount" ), &Settings::Local::FovAmount.value, 90.f, 140.f, _( "%.2f" ) );

                        ImGui::Checkbox( _( "aspect ratio changer" ), &Settings::Local::AspectRatioChanger.value );

                        if ( Settings::Local::AspectRatioChanger )
                            ImGui::SliderFloat( _( "aspect ratio amount" ), &Settings::Local::AspectRatio.value, 1.f, 3.f, _( "%.2f %%" ) );

                        ImGui::Checkbox( _( "anti fly kick" ), &Settings::Local::AntiFlyKick.value );
                    }

                    if ( subtab == 1 ) {
                        ImGui::Checkbox( _( "omni sprint" ), &Settings::Movement::OmniSprint.value );
                        ImGui::Checkbox( _( "speedhack" ), &Settings::Movement::Speedhack.value ); { ImGui::SameLine( ); Binder( _( "##speedhack_key" ), &Settings::Movement::SpeedhackKey.value.key ); }

                        if ( Settings::Movement::Speedhack )
                            ImGui::SliderFloat( _( "speed" ), &Settings::Movement::timescaleScale.value, 0.f, 6.5f, _( "%.2f" ) );

                        ImGui::Checkbox( _( "silent walk" ), &Settings::Movement::SilentWalk.value ); { ImGui::SameLine( ); Binder( _( "##silent_walk_key" ), &Settings::Movement::SilentWalkKey.value.key ); }

                        if ( Settings::Movement::SilentWalk )
                            ImGui::Combo( _( "ladder animation type" ), &Settings::Movement::CustomWalkStyle.value, _( "normal\0rope\0" ) );

                        ImGui::Checkbox( _( "no fall damage" ), &Settings::Local::NoFall.value );
                        ImGui::Checkbox( _( "walk on water" ), &Settings::Local::WalkOnWater.value );
                        ImGui::Checkbox( _( "ignore player collisions" ), &Settings::Local::NoPlayerCollisions.value );
                        ImGui::Checkbox( _( "spiderman" ), &Settings::Movement::SpiderMan.value );
                        ImGui::Checkbox( _( "teleport" ), &Settings::Local::Teleport.value ); { ImGui::SameLine( ); Binder( _( "##teleport_key" ), &Settings::Local::TeleportKey.value.key ); }
                    }

                    if ( subtab == 2 ) {
                        ImGui::SliderFloat( _( "recoil" ), &Settings::Weapon::RecoilAmount.value, 0.f, 100.f, _( "%.0f%%" ) );
                        ImGui::Checkbox( _( "spread changer" ), &Settings::Weapon::NoSpread.value );

                        if ( Settings::Weapon::NoSpread )
                            ImGui::SliderFloat( _( "spread amount" ), &Settings::Weapon::SpreadAmount.value, 0.f, 100.f, _( "%.0f%%" ) );

                        ImGui::Checkbox( _( "instant eoka" ), &Settings::Weapon::InstantEoka.value );
                        ImGui::Checkbox( _( "silent reload" ), &Settings::Combat::SilentReload.value );

                        if ( Settings::Combat::SilentReload )
                            ImGui::Checkbox( _( "silent reload icon" ), &Settings::Combat::SilentReloadIcon.value );

                        ImGui::Checkbox( _( "automatic" ), &Settings::Weapon::Automatic.value );
                        ImGui::Checkbox( _( "always shoot" ), &Settings::Weapon::AlwaysShoot.value );
                    }

                    if ( subtab == 3 ) {
                        ImGui::Checkbox( _( "custom time" ), &Settings::Sky::CustomTime.value );

                        if ( Settings::Sky::CustomTime )
                            ImGui::SliderFloat( _( "custom time value" ), &Settings::Sky::CustomTimeValue.value, 0, 24, _( "%.f hours" ) );

                        ImGui::Checkbox( _( "bright night" ), &Settings::Sky::BrightNight.value );
                        ImGui::Checkbox( _( "stars" ), &Settings::Sky::Stars.value );
                    }
                }
                break;
                case 4:
                    ImGui::Text( _( "main" ) );
                    ImGui::Separator( );

                    if ( ImGui::Button( _( "load config" ), { 70, 70 } ) )
                        Settings::manager::load( );

                    if ( ImGui::Button( _( "save config" ), { 70, 70 } ) )
                        Settings::manager::save( );

                    break;
                }
            }

            ImGui::EndChild( );
        }

        ImGui::End( );
    }
}