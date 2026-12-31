#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILLS_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILLS_H

#include "skill.h"

class CHammerSkill : public CBaseSkill
{
public:
	CHammerSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);
	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;
};

class CGunSkill : public CBaseSkill
{
public:
	CGunSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;

	void Update() override;

private:
	static constexpr int PROJECTILE_LIFE_TICKS = 999;
	static constexpr int DURATION_SECONDS = 3;
	int m_Shots = 0;
	const class CCharacter *m_pClosest = nullptr;

	EActivation SeekerActivate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos);
	EActivation HiderActivate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos);
};

class CGrenadeSkill : public CBaseSkill
{
public:
	CGrenadeSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;

private:
};

#endif
