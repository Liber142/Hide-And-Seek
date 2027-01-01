#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILL_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SKILL_H

#include <base/vmath.h>

#include <generated/protocol.h>

class CCharacter;

class ISkill
{
public:
	virtual ~ISkill() = default;

	virtual void Reload(int Ammo) = 0;

	virtual bool OnFireWeapon(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) = 0;
	virtual void OnTick() = 0;
	virtual bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, class CCharacter &Character) = 0;
	virtual bool OnLaserHit(int Bounces, int From, CCharacter *pVictim) = 0;

	// hooks for every character, not only the owner of the skill
	virtual void OnAnyCharacterSpawn(CCharacter &Character) {}
	virtual void OnAnyCharacterTick(CCharacter &Character) {}
	virtual int OverrideTuneZone(CCharacter &Character, int MapZone) { return MapZone; }
	virtual void SnapDDNetCharacter(CCharacter &Character, CNetObj_DDNetCharacter &Obj) {}
	// called before the skill is destroyed
	virtual void OnRemove() {}

	virtual float CooldownProgress(int Tick) const = 0;
	virtual bool IsExpired() const = 0;

	virtual bool OnActivate() = 0;
};

class CBaseSkill : public ISkill
{
public:
	static constexpr int UNLIMITED_AMMO = -1;

	void Reload(int Ammo = UNLIMITED_AMMO) final;

	bool OnFireWeapon(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) final;
	void OnTick() final;
	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, class CCharacter &Character) override;
	bool OnLaserHit(int Bounces, int From, CCharacter *pVictim) override;

	float CooldownProgress(int Tick) const final;
	bool IsExpired() const final;

	bool OnActivate() override { return false; }

protected:
	enum class EActivation
	{
		IGNORED,
		KEEP_SHOT,
		REPLACE_SHOT,
	};

	CBaseSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	virtual EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) = 0;
	virtual void Update() {}

	CCharacter *m_pCharacter;

	class CGameContext *GameServer();
	int m_Weapon;

private:
	int m_CooldownSeconds;
	int m_Ammo;
	int m_CooldownTicks = 0;
	int m_CooldownEndTick = 0;
};

#endif
