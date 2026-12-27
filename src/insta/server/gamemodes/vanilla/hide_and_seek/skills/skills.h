#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILLS_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILLS_H

#include "skill.h"

#include <engine/shared/protocol.h>

class CHammerSkill : public CBaseSkill
{
public:
	CHammerSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, class CCharacter &Character) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;
};

class CGunSkill : public CBaseSkill
{
public:
	CGunSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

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

class CShotgunSkill : public CBaseSkill
{
public:
	CShotgunSkill(const CPlayer &Player, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From, CCharacter &Character) override;

	void OnAnyCharacterSpawn(CCharacter &Character) override;
	void OnAnyCharacterTick(CCharacter &Character) override;
	int OverrideTuneZone(CCharacter &Character, int MapZone) override;
	void SnapDDNetCharacter(CCharacter &Character, CNetObj_DDNetCharacter &Obj) override;
	void OnRemove() override;

protected:
	EActivation Activate(CCharacter &Character, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;

private:
	static constexpr int SLOW_DURATION_SECONDS = 10;
	static constexpr float SLOW_FACTOR = 0.5f;
	static constexpr int SLOW_TUNE_ZONE = 255;

	class CGameContext *m_pGameServer = nullptr;
	int m_aSlowUntilTick[MAX_CLIENTS] = {};

	bool IsSlowed(CCharacter &Character) const;
	void SendSlowTuning(int ClientId);
};
#endif
