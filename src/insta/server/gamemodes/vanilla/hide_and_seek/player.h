#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_PLAYER_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_PLAYER_H
#undef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_PLAYER_H
// hack for headerguard linter
#endif

#ifndef IN_CLASS_PLAYER

class CPlayer
{
#endif // IN_CLASS_PLAYER
public:
	//hide and seek
	int m_HideTime = 0;
	bool m_Hidden = false;
	bool m_Seeker = false;

	int m_LastUseAbilityTick = 0;
	int m_AbilityCoolDown = 30;

#ifndef IN_CLASS_PLAYER
};
#endif
