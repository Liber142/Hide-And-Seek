#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
#undef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_CHARACTER_H
// hack for headerguard linter
#endif

#include <array>
#include <memory>

#ifndef IN_CLASS_CHARACTER

#include <generated/protocol.h>

#include <game/server/entity.h>
#include <game/server/save.h>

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

	int m_HideTime = 0;
	bool m_Hidden = false;

private:
	ERole m_Role = ERole::HIDER;
	class ISkill *m_apSkills[NUM_WEAPONS] = {nullptr};
#ifndef IN_CLASS_CHARACTER
};
#endif
