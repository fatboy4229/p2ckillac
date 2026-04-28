#pragma once
class DamageProperties;

enum HitTestType // TypeDefIndex: 2245
{
	// Fields
	Generic = 0,
	ProjectileEffect = 1,
	Projectilee = 2,
	MeleeAttack = 3,
	Use = 4,
};
class HitTest {
public:
	OFFSET_FIELD(Offsets::HitTest::AttackRay, attackRay, Ray);
	OFFSET_FIELD(Offsets::HitTest::MaxDistance, maxDistance, float);
	OFFSET_FIELD(Offsets::HitTest::DamageProperties, damageProperties, DamageProperties*);
	OFFSET_FIELD(Offsets::HitTest::IgnoreEntity, ignoreEntity, BasePlayer*);
	OFFSET_FIELD(Offsets::HitTest::HitEntity, hitEntity, BasePlayer*);
	OFFSET_FIELD(Offsets::HitTest::HitPoint, hitPoint, Vector3);
	OFFSET_FIELD(Offsets::HitTest::HitNormal, hitNormal, Vector3);
	OFFSET_FIELD(Offsets::HitTest::HitTransform, hitTransform, Transform*);
	OFFSET_FIELD(Offsets::HitTest::HitPart, hitPart, unsigned int);
	OFFSET_FIELD(Offsets::HitTest::HitMaterial, hitMaterial, UnityString*);
	OFFSET_FIELD(Offsets::HitTest::MultiHit, multiHit, bool);

	OFFSET_FIELD(Offsets::HitTest::BestHit, bestHit, bool);
	OFFSET_FIELD(Offsets::HitTest::DidHit, didHit, bool);
	OFFSET_FIELD(Offsets::HitTest::HitDistance, hitDistance, float);
	OFFSET_FIELD(Offsets::HitTest::Radius, Radius, float);
	OFFSET_FIELD(Offsets::HitTest::Forgivness, Forgivness, float);
	OFFSET_FIELD(Offsets::HitTest::Type, Type, HitTestType);
	OFFSET_FIELD(0x30, collider, uintptr_t);
	OFFSET_FIELD(0x38, gameObject, GameObject*);

	static HitTest* New();
};

class Projectile : public Component {
public:
	OFFSET_FIELD2("Projectile", "drag", "", drag, float);
	OFFSET_FIELD2("Projectile", "gravityModifier", "", gravityModifier, float);
	OFFSET_FIELD2("Projectile", "thickness", "", thickness, float);
	OFFSET_FIELD2("Projectile", "initialDistance", "", initialDistance, float);
	OFFSET_FIELD2("Projectile", "initialVelocity", "", initialVelocity, Vector3);
	OFFSET_FIELD2("Projectile", "penetrationPower", "", penetrationPower, float);

public:
	OFFSET_FIELD( 0x128, projectileID, int );
	OFFSET_FIELD( Offsets::Projectile::currentVelocity, currentVelocity, Vector3 );
	OFFSET_FIELD( Offsets::Projectile::currentPosition, currentPosition, Vector3 );
	OFFSET_FIELD( Offsets::Projectile::sentPosition, sentPosition, Vector3 );
	OFFSET_FIELD( 0x184, previousPosition, Vector3 );
	OFFSET_FIELD( Offsets::Projectile::previousVelocity, previousVelocity, Vector3 ); // 1
	OFFSET_FIELD( Offsets::Projectile::traveledTime, traveledTime, float );
	OFFSET_FIELD( 0x174, launchTime, float ); // 1
	OFFSET_FIELD( Offsets::Projectile::maxDistance, maxDistance, float );
	OFFSET_FIELD( Offsets::Projectile::traveledDistance, traveledDistance, float );
	OFFSET_FIELD( Offsets::Projectile::integrity, integrity, float ); // 1
	OFFSET_FIELD( 0x110, owner, BasePlayer* ); // 1
	OFFSET_FIELD( 0x1d0, hitTest, HitTest* ); // 1
	OFFSET_FIELD( 0x78, damageProperties, uintptr_t ); // 1

public:
	bool DoHit(HitTest* test, Vector3 point, Vector3 normal);
	void DoVelocityUpdate(float deltaTime);
	void Retire();
	void DoMovement(float pos);
	bool isAuthoritative();
	void UpdateVelocity(Projectile*, float updateTime);

	bool isAlive();
};