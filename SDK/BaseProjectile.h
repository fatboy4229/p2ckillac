#pragma once
class ItemDefinition;
class Sprite;

class DamageProperties {
public:

};

class RecoilProperties
{
public:
	OFFSET_FIELD2("RecoilProperties", "recoilYawMin", "", recoilYawMin, float);
	OFFSET_FIELD2("RecoilProperties", "recoilYawMax", "", recoilYawMax, float);
	OFFSET_FIELD2("RecoilProperties", "recoilPitchMin", "", recoilPitchMin, float);
	OFFSET_FIELD2("RecoilProperties", "recoilPitchMax", "", recoilPitchMax, float);

	//float& recoilYawMin();
	//float& recoilYawMax();
	//float& recoilPitchMin();
	//float& recoilPitchMax();

	RecoilProperties* newRecoilOverride();
};

class BaseMelee {
public:
	OFFSET_FIELD2("BaseMelee", "maxDistance", "", maxDistance, float);
	OFFSET_FIELD2("BaseMelee", "attackRadius", "", attackRadius, float);
	OFFSET_FIELD2("BaseMelee", "damageProperties", "", damageProperties, DamageProperties*);

	void DoThrow();
	bool canThrowAsProjectile();
	void ProcessAttack(HitTest* hit);
	void MeleeAttack(BaseEntity* owner, BaseEntity* target, Vector3 eyePos, Transform* hitTranform, Vector3 hitPos, bool player,
		bool needsRPC = false);
};
class ItemModProjectile;

class Magazine
{
public:
	OFFSET_FIELD2("BaseProjectile/Magazine", "contents", "", contents, int);
	OFFSET_FIELD2("BaseProjectile/Magazine", "capacity", "", capacity, int);

	ItemDefinition* ammoType();
	ItemModProjectile* GetItemModProjectile();
	//int& Contents();
	//int capacity();

	bool CanReload(/*PlayerInventory* ammoSource*/);
};

float randomRange(float a2, float a3);

class FlintStrikeWeapon {
public:
	OFFSET_FIELD(0x418, isStriking, bool);
	OFFSET_FIELD(0x408, successFraction, float);

};
class ItemModProjectile {
public:
	OFFSET_FIELD2("ItemModProjectile", "projectileObject", "", projectileObject, uintptr_t);
	OFFSET_FIELD2("ItemModProjectile", "projectileVelocity", "", projectileVelocity, float);
	OFFSET_FIELD2("ItemModProjectile", "projectileSpread", "", projectileSpread, float);
	OFFSET_FIELD2("ItemModProjectile", "projectileVelocitySpread", "", projectileVelocitySpread, float);

	//uintptr_t projectileObject();
	Projectile* projectile();
	//float& projectileVelocity();
	//float& projectileSpread();
	//float& projectileVelocitySpread();
	//float GetRandomVelocity();
	uintptr_t ServerProjectile();

	float GetIndexedSpreadScalar(int shotIndex, int maxShots);

	float GetSpreadScalar();
};

class PlayerItem {
public:
	OFFSET_FIELD(Offsets::Item::Amount, amount, int);
	OFFSET_FIELD(Offsets::Item::UID, uid, int);
	OFFSET_FIELD(Offsets::Item::definition, definition, ItemDefinition*);

	Sprite* GetIconSprite();
};

class BaseProjectile : public AttackEntity {
public:
	//Magazine* primaryMagazine();
	OFFSET_FIELD2("BaseProjectile", "projectileVelocityScale", "", projectileVelocityScale, float);
	OFFSET_FIELD2("BaseProjectile", "manualCycle", "", manualCycle, float);
	OFFSET_FIELD2("BaseProjectile", "recoil", "", recoil, RecoilProperties*);
	OFFSET_FIELD2("BaseProjectile", "fractionalReload", "", fractionalReload, bool);
	OFFSET_FIELD2("BaseProjectile", "automatic", "", automatic, bool);

	//float& GetProjectileVelocityScale();
	uintptr_t aimconeCurve();
	float GetAimCone();
	uintptr_t test();
	float GetAttachmentBulletVelocity();
	bool HasReloadCooldown();
	//shit
	void ShootMultiple();
	void SetAmmoCount(int count);
	void LaunchProjectile();
	void UpdateAmmoDisplay();
	void ShotFired();
	void DidAttackClientside();
	RecoilProperties* GetRecoil();
	float reloadTime();
	void DoAttack();
	void Shoot();
	Magazine* primaryMagazine();
	void SilentReload();
	bool IsFiring();
	Vector3 GetMuzzlePosition();
};

class CAttack
{
public:

	OFFSET_FIELD(Offsets::Attack::hitPartID, hitPartID, uint32_t);
	OFFSET_FIELD(Offsets::Attack::hitBone, hitBone, uint32_t);
	OFFSET_FIELD(Offsets::Attack::hitPositionLocal, hitPositionLocal, Vector3);
	OFFSET_FIELD(Offsets::Attack::hitNormalLocal, hitNormalLocal, Vector3);
	OFFSET_FIELD(Offsets::Attack::hitPositionWorld, hitPositionWorld, Vector3);


};

class PlayerAttack
{
public:
	OFFSET_FIELD(0x18, attack, CAttack*);
	OFFSET_FIELD(0x10, projectileID, int);

};
class PlayerProjectileAttack
{
public:
	OFFSET_FIELD(0x18, playerAttack, PlayerAttack*); //dnspy -> baseplayer -> OnProjectileAttack
	OFFSET_FIELD(0x20, hitVelocity, Vector3); //dnspy -> baseplayer -> OnProjectileAttack
};