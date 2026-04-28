#define PROCESSATTACK_FUNCTIONNAME _("%80141414e03ad7ea2de5c3fa3f25d1e0c5f970fc")
#define CLOSESTPOINT_NAME _("%405cd89a992bf1a46837b197a6f683b24292c622")
#define ISFULLYDEPLOYED _("%e719a8b7fbd18ae345a629f682fc788b0e22ba81")
#define ENTITYREF_CLASSNAME _("%87a3e9f009d1b1d7f30e4ab8e7d7d4c58493d141")
#define PLAYERTICK_CLASSNAME _("%647922cafa3141b78ea6d1d282c1e52b5921e3ba")
#define WRITE_TO_STREAM_DELTA _("%8846c5ca15f454af10eb42639d85ffd0babe9330")
#define FACEPUNCH_RAKNET_CLIENT _("%bff8ee9058b66de8a1d9c290523ac9df14c00783")
#define STEAMPLATFORM_CLASSNAME _("%6af5d781bff96690d47219a0b914d39ac4441527")
#define ITEM_CLASSNAME _("%07f6de2e9a1ae645b9d722d2b34d92ed2078f7e1")
#define PROJECTILESHOOT_CLASSNAME _("%e2cabf2ad64b706768b3fdf2dd0629102e12755a")
#define MAX_PROJECTILE_ID _("%8ca7b0974617bac69e4cd2b935fff37b62d6cf3f")
#define MODELSTATE_CLASSNAME _("%452b6dfcfe2a9d9e0aaa71dba9105ad6919844c5")
#define CLIENTINPUT_NAME _("%b82a23817908f9f94ddcc55d348847d9e100b8c5")
#define GETAIMCONE_NAME _("%a393d25ce091fa2dde56d5fc37c68784a1c13d55")
#define PLAYERPROJECTILEUPDATE_CLASSNAME _("%7db9c4adbe4f4f406dfaeeeee0f781e574441d78")
#define HITTEST_CLASSNAME _("%27d8de8325d6d9eb8d474913dba7dd25584cdff9")

#define IS_CONNECTED0 _("%e930fd3de3b29b74667f35d09f777337d2157754")
#define IS_CONNECTED1 _("%70e0d4504eb8be39086990b8f1daf86462407c8c")
#define IS_CONNECTED2 _("%d59d5b8090c046c2a2ac87733974684ce41d79a7")
#define IS_CONNECTED3 _("%76593fcce3ae6e651911d895f76bc1ae28ae018d")
#define IS_CONNECTED4 _("%9c360805a9bdedecedb305210e9339806e63a118")
#define IS_CONNECTED5 _("%dc22ebbe8b97ca61783bd69cd2196e5d96290d88")
#define IS_CONNECTED6 _("%31bbd00679e0b491dcc929296f67f9e4a4451549")

namespace Offsets
{
    namespace Attack
    {
        constexpr size_t hitBone = 0x10;
        constexpr size_t hitNormalLocal = 0x60;
        constexpr size_t hitPartID = 0x84;
        constexpr size_t hitPositionLocal = 0x78;
        constexpr size_t hitPositionWorld = 0x38;
    }

    namespace AttackEntity
    {
        constexpr size_t HasAttackCooldown = 0x33f3a30;
        constexpr size_t StartAttackCooldown = 0x33f5450;
    }

    namespace BaseCombatEntity
    {
        constexpr size_t _health = 0x248;
        constexpr size_t _maxHealth = 0x24c;
    }

    namespace BaseEntity
    {
        constexpr size_t GetWorldVelocity = 0x2600330;
        constexpr size_t triggers = 0xa0;
    }

    namespace BaseMelee
    {
        constexpr size_t DoThrow = 0x1883740;
    }

    namespace BaseNetworkable
    {
        constexpr size_t BaseNetworkable_C = 0xd19f4c8;
        constexpr size_t DecryptClientEntities = 0xcdaf90;
        constexpr size_t DecryptClientEntitiesMethod = 0xd19f4b0;
        constexpr size_t DecryptEntityList = 0x7cd0420;
        constexpr size_t DecryptEntityListMethod = 0xd2030d8;
        constexpr size_t children = 0x50;
        constexpr size_t clientEntities = 0x28;
        constexpr size_t entity = 0x20;
        constexpr size_t entityList = 0x10;
        constexpr size_t parentEntity = 0x68;
        constexpr size_t staticFields = 0xb8;
    }

    namespace BasePlayer
    {
        constexpr size_t GetEyes = 0x12577d0;
        constexpr size_t GetHeldEntity = 0x13286f0;
        constexpr size_t GetInventory = 0x11af450;
        constexpr size_t LastSentTick = 0x3c0;
        constexpr size_t NewProjectileID = 0x5109420;
        constexpr size_t OwnerItemDefinition = 0x44b7dd0;
        constexpr size_t SendClientTick = 0x133eb00;
        constexpr size_t SendProjectileUpdate = 0x1326e20;
        constexpr size_t belt = 0x3e0;
        constexpr size_t collision = 0x578;
        constexpr size_t displayName = 0x570;
        constexpr size_t input = 0x5d8;
        constexpr size_t lastHitCollider = 0x4b8;
        constexpr size_t maxProjectileID = 0x544;
        constexpr size_t modelState = 0x320;
        constexpr size_t mounted = 0x4e0;
        constexpr size_t movement = 0x5e0;
        constexpr size_t playerModel = 0x600;
        constexpr size_t userID = 0x5f0;
        constexpr size_t userIDString = 0x428;
    }

    namespace BaseProjectile
    {
        constexpr size_t GetRecoil = 0xc3e3f0;
        constexpr size_t HasReloadCooldown = 0xc24740;
        constexpr size_t LaunchProjectileClientside = 0xc4b890;
    }

    namespace BaseViewModel
    {
        constexpr size_t GetActiveModel = 0x39bb1c0;
    }

    namespace BowWeapon
    {
        constexpr size_t TryReload = 0x4b041a0;
    }

    namespace CompoundBowWeapon
    {
        constexpr size_t GetStringBonusScale = 0x2203790;
    }

    namespace ConsoleSystem
    {
        constexpr size_t All = 0xffffffffffffffff;
        constexpr size_t AllowRunFromServer = 0x28;
        constexpr size_t ConsoleSystem_C = 0x0;
        constexpr size_t FullName = 0x70;
        constexpr size_t Run = 0x6375990;
    }

    namespace DDraw
    {
        constexpr size_t Arrow = 0x6034c0;
        constexpr size_t Line = 0x63fab0;
        constexpr size_t Sphere = 0xaf3ece0;
        constexpr size_t Text = 0x4bf0470;
    }

    namespace EnvironmentManager
    {
        constexpr size_t Get = 0x1a647e0;
    }

    namespace FacepunchRaknet
    {
        constexpr size_t Client_C = 0xd1be710;
    }

    namespace GameManager
    {
        constexpr size_t CreatePrefab = 0x3cca9c0;
        constexpr size_t GameManagerInstance = 0x18;
        constexpr size_t GameManager_C = 0xd1ed5c0;
        constexpr size_t Pool = 0x10;
    }

    namespace GameManifest
    {
        constexpr size_t GUIDToObject = 0x4cbfae0;
    }

    namespace GamePhysics
    {
        constexpr size_t LineOfSightInternal = 0x4407fd0;
        constexpr size_t Trace = 0x43f7210;
        constexpr size_t Verify = 0x43ed1b0;
    }

    namespace GameTrace
    {
        constexpr size_t Trace = 0x1cac0a0;
    }

    namespace Graphics
    {
        constexpr size_t _fov = 0x2cc;
        constexpr size_t get_fov = 0x5228a30;
        constexpr size_t graphics_c = 220180360;
    }

    namespace HeldEntity
    {
        constexpr size_t GetOwnerPlayer = 0x60cdb0;
    }

    namespace HitInfo
    {
        constexpr size_t LoadFromAttack = 0x22ac040;
    }

    namespace HitTest
    {
        constexpr size_t AttackRay = 0x44;
        constexpr size_t BestHit = 0x5c;
        constexpr size_t DamageProperties = 0xa0;
        constexpr size_t DidHit = 0x28;
        constexpr size_t Forgivness = 0x98;
        constexpr size_t HitDistance = 0xd0;
        constexpr size_t HitEntity = 0x38;
        constexpr size_t HitMaterial = 0xa8;
        constexpr size_t HitNormal = 0xd4;
        constexpr size_t HitPart = 0x10;
        constexpr size_t HitPoint = 0x8c;
        constexpr size_t HitTransform = 0x18;
        constexpr size_t IgnoreEntity = 0x30;
        constexpr size_t MaxDistance = 0xe0;
        constexpr size_t MultiHit = 0xc0;
        constexpr size_t Radius = 0x14;
        constexpr size_t RayHit = 0x60;
        constexpr size_t Type = 0x40;
    }

    namespace HookStuff
    {
        constexpr size_t InitializeVelocityQWORD = 0xd5300e0;
        constexpr size_t Internal_RaycastNonAllocQWORD = 0xd532bf0;
        constexpr size_t IsConnectedVTable = 0x2f8;
        constexpr size_t MoveGameObjectToSceneQWORD = 0xd530ee0;
        constexpr size_t ProcessAttackVTable = 0x3b58;
        constexpr size_t WriteToStreamDeltaVTable = 0x1b8;
    }

    namespace Item
    {
        constexpr size_t Amount = 0xd8;
        constexpr size_t GetIconSprite = 0x3433e40;
        constexpr size_t UID = 0x40;
        constexpr size_t definition = 0x30;
    }

    namespace ItemContainer
    {
        constexpr size_t ItemList = 0x20;
    }

    namespace ItemDefinition
    {
        constexpr size_t GetIconSprite = 0x11605d0;
        constexpr size_t GetTranslated = 0x9bf8100;
    }

    namespace ItemIcon
    {
        constexpr size_t Item = 0x198;
    }

    namespace LocalPlayer
    {
        constexpr size_t DropItem = 0x280ab70;
        constexpr size_t GetEntity = 0x27f68c0;
        constexpr size_t ItemCommand = 0x280bb90;
    }

    namespace MainCamera
    {
        constexpr size_t Chain1 = 0xb8;
        constexpr size_t Chain2 = 0x70;
        constexpr size_t Chain3 = 0x10;
        constexpr size_t MainCamera_c = 0xd2099b0;
    }

    namespace ModelState
    {
        constexpr size_t flags = 0x24;
        constexpr size_t waterLevel = 0x1c;
    }

    namespace PlayerBelt
    {
        constexpr size_t GetActiveItem = 0x173f710;
    }

    namespace PlayerEyes
    {
        constexpr size_t BodyForward = 0x21f8e90;
        constexpr size_t GetPosition = 0x21edd10;
    }

    namespace PlayerInput
    {
        constexpr size_t CurrentState = 0x10;
        constexpr size_t CurrentStateButtons = 0x2c;
        constexpr size_t State = 0x28;
    }

    namespace PlayerInventory
    {
        constexpr size_t ContainerBelt = 0x28;
        constexpr size_t ContainerMain = 0x58;
        constexpr size_t ContainerWear = 0x78;
    }

    namespace PlayerModel
    {
        constexpr size_t _multiMesh = 0x3e8;
    }

    namespace PlayerProjectileUpdate
    {
        constexpr size_t curPosition = 0x10;
        constexpr size_t curVelocity = 0x28;
        constexpr size_t projectileID = 0x20;
        constexpr size_t travelTime = 0x24;
    }

    namespace PlayerTick
    {
        constexpr size_t eyePos = 0x28;
        constexpr size_t position = 0x10;
    }

    namespace Projectile
    {
        constexpr size_t DoHit = 0x4bba880;
        constexpr size_t DoMovement = 0x4bc8700;
        constexpr size_t DoVelocityUpdate = 0x4bcfec0;
        constexpr size_t IsAuthorative = 0x4be7710;
        constexpr size_t IsWaterHit = 0x4bf0380;
        constexpr size_t Retire = 0x4bc5c40;
        constexpr size_t SetEffectScale = 0x4bdd270;
        constexpr size_t UpdateVelocity = 0x4bde400;
        constexpr size_t currentPosition = 0x160;
        constexpr size_t currentVelocity = 0x154;
        constexpr size_t integrity = 0x134;
        constexpr size_t maxDistance = 0x138;
        constexpr size_t previousTraveledTime = 0x19c;
        constexpr size_t previousVelocity = 0x190;
        constexpr size_t sentPosition = 0x178;
        constexpr size_t traveledDistance = 0x16c;
        constexpr size_t traveledTime = 0x170;
    }

    namespace ProjectileShoot
    {
        constexpr size_t projectiles = 0x20;
    }

    namespace ProjectileShoot_Projectile
    {
        constexpr size_t StartPos = 0x28;
        constexpr size_t StartVel = 0x10;
        constexpr size_t projectileID = 0x24;
    }

    namespace SingletonComponent
    {
        constexpr size_t CameraMan = 0xd1f03d8;
        constexpr size_t SingletonInstance = 0x8;
    }

    namespace SkinnedMultiMesh
    {
        constexpr size_t _renderers = 0x40;
    }

    namespace UtilShit
    {
        constexpr size_t caller_addr = 0x12c63fd;
    }

    namespace WaterLevel
    {
        constexpr size_t Test = 0x4127800;
    }

    namespace WaterSystem
    {
        constexpr size_t WaterSystem_c = 0xd1c4298;
    }

    namespace World
    {
        constexpr size_t World_C = 0xd209218;
        constexpr size_t seed = 0xe8;
        constexpr size_t size = 0x5c;
    }

    namespace WorldItem
    {
        constexpr size_t Item = 0x1b0;
    }
}