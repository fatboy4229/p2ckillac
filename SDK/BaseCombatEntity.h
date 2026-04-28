#pragma once

class BaseCombatEntity : public BaseEntity {
public:
	OFFSET_FIELD2("BaseCombatEntity", "lifestate", "", lifestate, BaseCombatEntityLifeState);

};