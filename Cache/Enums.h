#pragma once
#pragma once
class Transform;

enum SignType : int
{
	HugeWoodenSign,
	LargeWoodenSign,
	MediumWoodenSign,
	SmallWoodenSign,
	UnknownSign
};

enum ItemCategory : int
{
	Weapon,
	_Construction,
	Items,
	Resources,
	Attire,
	Tool,
	Medical,
	Food,
	Ammunition,
	Traps,
	Misc,
	All,
	Common,
	_Component,
	Search
};

enum BaseCombatEntityLifeState // TypeDefIndex: 2354
{
	// Fields
	Alive = 0,
	Dead = 1,
};
enum PlayerFlags
{
	// Token: 0x040023EB RID: 9195
	Unused1 = 1,
	// Token: 0x040023EC RID: 9196
	Unused2 = 2,
	// Token: 0x040023ED RID: 9197
	IsAdmin = 4,
	// Token: 0x040023EE RID: 9198
	ReceivingSnapshot = 8,
	// Token: 0x040023EF RID: 9199
	Sleeping = 16,
	// Token: 0x040023F0 RID: 9200
	Spectating = 32,
	// Token: 0x040023F1 RID: 9201
	Wounded = 64,
	// Token: 0x040023F2 RID: 9202
	IsDeveloper = 128,
	// Token: 0x040023F3 RID: 9203
	Connected = 256,
	// Token: 0x040023F4 RID: 9204
	VoiceMuted = 512,
	// Token: 0x040023F5 RID: 9205
	ThirdPersonViewmode = 1024,
	// Token: 0x040023F6 RID: 9206
	EyesViewmode = 2048,
	// Token: 0x040023F7 RID: 9207
	ChatMute = 4096,
	// Token: 0x040023F8 RID: 9208
	NoSprint = 8192,
	// Token: 0x040023F9 RID: 9209
	Aiming = 16384,
	// Token: 0x040023FA RID: 9210
	DisplaySash = 32768,
	// Token: 0x040023FB RID: 9211
	Relaxed = 65536,
	// Token: 0x040023FC RID: 9212
	SafeZone = 131072,
	// Token: 0x040023FD RID: 9213
	ServerFall = 262144,
	// Token: 0x040023FE RID: 9214
	Workbench1 = 1048576,
	// Token: 0x040023FF RID: 9215
	Workbench2 = 2097152,
	// Token: 0x04002400 RID: 9216
	Workbench3 = 4194304
};


enum BoneList {
	pelvis = 0,
	l_hip = 1,
	l_knee = 2,
	l_foot = 3,
	l_toe = 4,
	l_ankle_scale = 5,
	penis = 6,
	GenitalCensor = 7,
	GenitalCensor_LOD0 = 8,
	Inner_LOD0 = 9,
	GenitalCensor_LOD1 = 11,
	GenitalCensor_LOD2 = 12,
	r_hip = 13,
	r_knee = 14,
	r_foot = 15,
	r_toe = 16,
	r_ankle_scale = 17,
	spine1 = 18,
	spine1_scale = 19,
	spine2 = 20,
	spine3 = 21,
	spine4 = 22,
	l_clavicle = 23,
	l_upperarm = 24,
	l_forearm = 25,
	l_hand = 26,
	l_index1 = 27,
	l_index2 = 28,
	l_index3 = 29,
	l_little1 = 30,
	l_little2 = 31,
	l_little3 = 32,
	l_middle1 = 33,
	l_middle2 = 34,
	l_middle3 = 35,
	l_prop = 36,
	l_ring1 = 37,
	l_ring2 = 38,
	l_ring3 = 39,
	l_thumb1 = 40,
	l_thumb2 = 41,
	l_thumb3 = 42,
	IKtarget_righthand_min = 43,
	IKtarget_righthand_max = 44,
	l_ulna = 45,
	neck = 46,
	head = 47,
	jaw = 48,
	eyeTranform = 49,
	l_eye = 50,
	l_Eyelid = 51,
	r_eye = 52,
	r_Eyelid = 53,
	r_clavicle = 54,
	r_upperarm = 55,
	r_forearm = 56,
	r_hand = 57,
	r_index1 = 58,
	r_index2 = 59,
	r_index3 = 60,
	r_little1 = 61,
	r_little2 = 62,
	r_little3 = 63,
	r_middle2 = 65,
	r_middle3 = 66,
	r_prop = 67,
	r_ring1 = 68,
	r_ring2 = 69,
	r_ring3 = 70,
	r_thumb1 = 71,
	r_thumb2 = 72,
	r_thumb3 = 73,
	IKtarget_lefthand_min = 74,
	IKtarget_lefthand_max = 75,
	r_ulna = 76,
	l_breast = 77,
	r_breast = 78,
	BoobCensor = 79,
	BreastCensor_LOD0 = 80,
	BreastCensor_LOD1 = 83,
	BreastCensor_LOD2 = 84
};

struct Ray {
	Vector3 origin;
	Vector3 dir;

	Ray(Vector3 origin_, Vector3 direction) {
		origin = origin_;
		dir = direction;
	}

	Ray()
	{
		origin = Vector3();
		dir = Vector3();
	}
};
enum QueryTriggerInteraction : int
{
	UseGlobal,
	Ignore,
	Collide
};


struct RayCastHit
{
	Vector3 m_Point;
	Vector3 m_Normal;

	UINT m_FaceID;
	float m_Distance;
	Vector2 m_UV;
	int m_Collider;

	RayCastHit() {
		m_Point = Vector3();
		m_Normal = Vector3();
		m_FaceID = 0;
		m_Distance = 0.0f;
		m_UV = Vector2();
		m_Collider = 0;
	};


};


enum BaseEntitySignal // TypeDefIndex: 1810
{
	// Fields
	Attack = 0,
	Alt_Attack = 1,
	DryFire = 2,
	Reload = 3,
	Deploy = 4,
	Flinch_Head = 5,
	Flinch_Chest = 6,
	Flinch_Stomach = 7,
	Flinch_RearHead = 8,
	Flinch_RearTorso = 9,
	Throw = 10,
	Relax = 11,
	Gesture = 12,
	PhysImpact = 13,
	Eat = 14,
	Startled = 15,
	Admire = 16,
};

enum class BaseEntityFlags : int32_t
{
	Placeholder = 1,
	On = 2,
	OnFire = 4,
	Open = 8,
	Locked = 16,
	Debugging = 32,
	Disabled = 64,
	Reserved1 = 128,
	Reserved2 = 256,
	Reserved3 = 512,
	Reserved4 = 1024,
	Reserved5 = 2048,
	Broken = 4096,
	Busy = 8192,
	Reserved6 = 16384,
	Reserved7 = 32768,
	Reserved8 = 65536,
	Reserved9 = 131072,
	Reserved10 = 262144,
	Reserved11 = 524288,
	InUse = 1048576,
	Unused21 = 2097152,
	Unused22 = 4194304,
	Unused23 = 8388608,
	Protected = 16777216,
	Transferring = 33554432
};

enum class ModelStateFlag
{
	Ducked = 1,
	Jumped = 2,
	OnGroundd = 4,
	Sleeping = 8,
	Sprinting = 16,
	OnLadder = 32,
	Flying = 64,
	Aiming = 128,
	Prone = 256,
	Mounted = 512,
	Relaxed = 1024,
	Crawling = 4096,
	HasParachute = 32768,
	OnPhone = 2048,
	Loading = 8192,
	Blocking = 65536,
	Ragdolling = 131072
};