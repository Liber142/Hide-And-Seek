#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
#undef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
// hack for headerguard linter
#endif

#ifndef IN_CLASS_CHARACTER

#include <generated/protocol.h>

#include <game/server/entity.h>
#include <game/server/save.h>

namespace protocol7
{
	struct CNetObj_Character;
}

class CCharacter : public CEntity
{
#endif // IN_CLASS_CHARACTER

	friend class CGameControllerHideAndSeek;

public:
	enum class ERole
	{
		HIDER,
		SEEKER,
	};

	ERole GetRole() const { return m_Role; }
	void SetRole(ERole Role) { m_Role = Role; }
	bool IsSeeker() const { return m_Role == ERole::SEEKER; }
	bool IsHider() const { return m_Role == ERole::HIDER; }

	void GiveSkill(int Weapon, class ISkill *pSkill);
	class ISkill *GetSkill(int Weapon) const;
	void InitSkills();
	void ClearSkills();

	void AddDebuff(std::unique_ptr<class CBaseDebuff> pDebuff);
	void TickDebuffs();
	void ClearDebuffs();
	void ModifyTuning(class CTuningParams &Tuning) const;
	void ModifySnap(int SnappingClient, struct CNetObj_DDNetCharacter &Snap) const;
	void ModifySnap(int SnappingClient, struct CNetObj_Character &Snap) const;
	void ModifySnap(int SnappingClient, struct protocol7::CNetObj_Character &Snap) const;

	int m_HideTime = 0;
	bool m_Hidden = false;

private:
	ERole m_Role = ERole::HIDER;
	class ISkill *m_apSkills[NUM_WEAPONS] = {nullptr};
	std::vector<std::unique_ptr<class CBaseDebuff>> m_vpDebuffs;

	void SendDebuffTuning();
#ifndef IN_CLASS_CHARACTER
};
#endif
