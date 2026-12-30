#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_LASER_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_LASER_H

#include "skill.h"

class CGrenadeSkill : public CBaseSkill
{
public:
	CGrenadeSkill(const CPlayer &Player, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From, CCharacter &Character) override;

protected:
	EActivation Activate(CCharacter &Character, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update(CCharacter &Character) override;

private:
};
#endif
