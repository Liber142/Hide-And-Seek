#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_LASER_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_LASER_H

#include "skill.h"

class CLaserSkill : public CBaseSkill
{
public:
	CLaserSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnLaserHit(int Bounces, int From, CCharacter *pVictim) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;

private:
};

#endif
