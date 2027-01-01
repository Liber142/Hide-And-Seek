#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_GRENADE_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_GRENADE_H

#include "skill.h"

class CGrenadeSkill : public CBaseSkill
{
public:
	CGrenadeSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, class CCharacter &Character) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;

private:
};

#endif
