#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_HIDE_AND_SEEK_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_HIDE_AND_SEEK_H

#include <game/server/gamemodes/ddrace/ddrace/ddrace.h>

#include <random>

class CGameControllerHideAndSeek : public CGameControllerDDRace
{
public:
	enum EGameState : int
	{
		WAITING,
		STARTING,
		COUNTING,
		RUNNING,
		ENDING,
		NUM_STATES
	} m_HideAndSeekGameState;

	CGameControllerHideAndSeek(CGameContext *pGameServer);
	~CGameControllerHideAndSeek() override;

	int SnapGameInfoExFlags(int SnappingClient, int DDRaceFlags) override;
	int SnapGameInfoExFlags2(int SnappingClient, int DDRaceFlags) override;

	void OnInit(bool ServerStart) override;
	void Tick() override;

	void OnCharacterSpawn(class CCharacter *pChr) override;
	int OnCharacterDeath(CCharacter *pVictim, CPlayer *pKiller, int Weapon) override;

	void OnPlayerDisconnect(class CPlayer *pPlayer, const char *pReason) override;
	bool SkipDamage(int Dmg, int From, int Weapon, const CCharacter *pCharacter, bool &ApplyForce) override;

	bool OnCharacterTakeDamage(vec2 &Force, int &Dmg, int &From, int &Weapon, CCharacter &Character) override;
	bool OnLaserHit(int Bounces, int From, int Weapon, CCharacter *pVictim) override;

	void OnPauseChatCmd(IConsole::IResult *pResult, void *pUserData) override;
	void OnSpecChatCmd(IConsole::IResult *pResult, void *pUserData) override;
	void OnKillChatCmd(IConsole::IResult *pResult, void *pUserData) override;
	bool OnKillNetMessage(int ClientId) override;

	bool OnFireWeapon(CCharacter &Character, int &Weapon, vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void HandleCharacterTiles(class CCharacter *pChr, int MapIndex) override;
	bool ForceNetworkClipping(const CEntity *pEntity, int SnappingClient, vec2 CheckPos) override;
	void ModifyCharacterTuning(class CCharacter *pChr, class CTuningParams &Tuning) override;
	void SnapDDNetCharacter(int SnappingClient, CCharacter *pChr, CNetObj_DDNetCharacter *pDDNetCharacter) override;

private:
	int m_CurTime;

	std::array<std::unique_ptr<class CServerSkill>, NUM_WEAPONS> m_apServerSkills;

	std::vector<int> m_vSeekerIds; //TODO: In future we need one more seekers
	std::vector<int> m_vLastSeekersIds;

	int m_StartStartingTick;
	int m_StartingTime; // TODO: Move in to Config();

	int m_StartCountingTick;

	int m_StartRoundTick;
	void StartRound() override;
	void EndRound() override;
	bool DoEndRound();

	void KillAllPlayers();

	void HidePlayers();
	bool IsHookedByOther(class CPlayer *pPlayer);
	void MakeRandomSeeker(int Count);

	void SetSkin(class CPlayer *pPlayer);

	void SeekerAbility(class CPlayer *pPlayer);

	void DisplayBroadcast();
	bool IsTimeInterval(const int Seconds) const { return Server()->Tick() % (Server()->TickSpeed() * Seconds) == 0; }
	static std::mt19937 M_S_RANDOM_ENGINE;
};
#endif
